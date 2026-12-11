#include "engine/Game.h"
#include "base/Map.h"
#include "engine/Physics.h"
#include "engine/Logic.h"
#include <stdio.h>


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

	if(fs_init(NULL, &global_fs) != FS_SUCCESS) {
		return false;
	}

	fs_mount(global_fs, "./res", NULL, FS_READ);

	Collision_Init();

	Map_Init(&game->scene.map, &game->resources);

	game->renderer.projection3d = glms_perspective(glm_rad(60.0f), 1.33f, 0.1f, 100.0f);
	game->renderer.view3d = glms_mat4_identity();
	game->running = true;

	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);

	if(!Scene_LoadMap(game, "test.bnf")) {
		return false;
	}

	Scene_AddEntity(game, ENTITY_PLAYER);

	Entity *other = &Arena_Get(game->scene.entities, Scene_AddEntity(game, ENTITY_WORLDSPAWN).index);

	other->hitbox.layer = 1;
	other->hitbox.mask = 1;

	return true;
}

void Game_Loop(Game *game) {
	game->running = ContextSDL_PollEvents(&game->ctx);

	float dt = 0.006f;

	Logic_UpdateEntities(game, dt);
	Physics_MoveEntities(&game->scene, dt);

	Renderer_RenderClear();

	Renderer_BeginMapRendering(&game->renderer, &game->scene.map);

	Renderer_RenderMapModel(&game->renderer, &game->scene.map, 0, glms_mat4_identity());

	Renderer_RenderPresent(&game->ctx);
}

void Game_Run(Game *game) {
	while(game->running) {
		Game_Loop(game);
	}
}

void Game_Destroy(Game *game) {
	ContextSDL_Destroy(&game->ctx);
}
