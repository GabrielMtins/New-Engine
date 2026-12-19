#include "engine/Game.h"
#include "base/Sprite.h"
#include "base/Map.h"
#include "engine/Physics.h"
#include <stdio.h>

bool Game_Init(Game *game) {
	if(!ContextSDL_Init(&game->ctx)) {
		return false;
	}

	if(!Renderer_Init(&game->renderer, &game->resources, &game->scene.map)) {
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
	Sprite_InitModels(&game->resources);

	Map_Init(&game->scene.map, &game->resources);

	game->renderer.projection3d = glms_perspective(glm_rad(60.0f), 1.33f, 0.1f, 100.0f);
	game->renderer.view3d = glms_mat4_identity();
	game->running = true;

	if(!Scene_LoadMap(game, "test.bnf")) {
		return false;
	}

	Model *model = &ResourcesGL_GetAvail(&game->resources, models);

	Model_Load(model, &game->resources, "cube.mdl");

	SpriteBatch_Load(&ResourcesGL_GetAvail(&game->resources, sprite_batches), &game->resources, "decal.png", 64, 64);
	ResourcesGL_SetTextureModeLinear(Arena_Back(game->resources.sprite_batches).texture);

	InputSystem_AddInputKey(&game->scene.input_system, INPUT_FORWARD, SDL_SCANCODE_W);
	InputSystem_AddInputKey(&game->scene.input_system, INPUT_FIRE, SDL_SCANCODE_J);
	//InputSystem_AddInputMouse(&game->scene.input_system, INPUT_FIRE, SDL_BUTTON_LEFT);

	return true;
}

void Game_Loop(Game *game) {
	Tick new_tick = SDL_GetTicks();
	float dt = (new_tick - game->old_tick) * 0.001f;
	game->old_tick = new_tick;

	game->running = ContextSDL_PollEvents(&game->ctx);

	InputSystem_UpdateByEvents(&game->scene.input_system, &game->ctx);
	Scene_ConstructNewEntities(game);
	Scene_Update(&game->scene, dt);

	Renderer_RenderClear(&game->renderer, game->ctx.dimensions);

	Scene_Render(game);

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
