#include "engine/Game.h"
#include "base/Map.h"
#include "engine/Physics.h"
#include "engine/Logic.h"
#include <stdio.h>


static Model model = {0};
GLuint floor_texture;

static void Game_PollEvents(Game *game);

bool Game_Init(Game *game) {
	if(!ContextSDL_Init(&game->ctx)) {
		return false;
	}

	if(!Renderer_Init(&game->renderer, &game->resources)) {
		return false;
	}

	if(!ResourcesGL_Init(&game->resources)) {
		return false;
	}

	Collision_Init();

	Map_Init(&game->scene.map, &game->resources);

	game->renderer.projection3d = glms_perspective(glm_rad(60.0f), 1.33f, 0.1f, 100.0f);
	game->renderer.view3d = glms_mat4_identity();

	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);

	Model_Load(&model, &game->resources, "cube.mdl");
	Map_Load(&game->scene.map, "test.bin");

	floor_texture = ResourcesGL_GetAvailTexture(&game->resources);

	ResourcesGL_LoadTextureFromFile(floor_texture, "./floor.png");

	Scene_AddEntity(game, ENTITY_PLAYER);

	Entity *other = &Arena_Get(game->scene.entities, Scene_AddEntity(game, 2).index);

	other->hitbox.type = HITBOX_MAP;
	other->hitbox.layer = 1;
	other->hitbox.mask = 1;

	return true;
}

void Game_Loop(Game *game) {
	Game_PollEvents(game);

	float dt = 0.006f;

	Logic_UpdateEntities(game, dt);
	Physics_MoveEntities(&game->scene, dt);

	Renderer_RenderClear();

	Renderer_BeginMapRendering(&game->renderer, &game->scene.map);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, floor_texture);

	Renderer_RenderMapModel(&game->renderer, &game->scene.map, 0, glms_mat4_identity());

	Renderer_RenderPresent(&game->ctx);
}

void Game_Run(Game *game) {
	while(!game->quit) {
		Game_Loop(game);
	}
}

void Game_Destroy(Game *game) {
	ContextSDL_Destroy(&game->ctx);
}

static void Game_PollEvents(Game *game) {
	SDL_Event event;

	while(SDL_PollEvent(&event)) {
		if(event.type == SDL_EVENT_QUIT) {
			game->quit = true;
		}
	}
}
