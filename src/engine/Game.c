#include "engine/Game.h"
#include <stdio.h>

static Model model = {0};

static void Game_PollEvents(Game *game);

bool Game_Init(Game *game) {
	if(!ContextSDL_Init(&game->ctx)) {
		return false;
	}

	if(!Renderer_Init(&game->renderer, &game->ctx.resources)) {
		return false;
	}


	game->renderer.projection3d = glms_perspective(glm_rad(60.0f), 1.33f, 0.01f, 100.0f);
	game->renderer.view3d = glms_mat4_identity();

	game->renderer.view3d = glms_translate(game->renderer.view3d, (vec3s){{0.0f, 0.0f, -2.0f}});

	/*
	{
		FILE *file = fopen("cube.mdl", "rb");

		fseek(file, 0, SEEK_END);
		size_t size = ftell(file);
		fseek(file, 0, SEEK_SET);

		void *buffer = malloc(size);
		fread(buffer, 1, size, file);
		fclose(file);

		Model_LoadFromMem(&model, &game->ctx.resources, buffer, size);
	}
	*/

	Model_Load(&model, &game->ctx.resources, "cube.mdl");

	return true;
}

void Game_Loop(Game *game) {
	Game_PollEvents(game);

	Renderer_RenderClear();

	Renderer_BeginModelRendering(&game->renderer);

	float time = SDL_GetTicks() * 0.001f * 0.25f;

	mat4s model_matrix = glms_mat4_identity();
	model_matrix = glms_rotate(model_matrix, 2.0f * time, (vec3s){{1.0f, 0.0f, 0.0f}});
	model_matrix = glms_rotate(model_matrix, time, (vec3s){{0.0f, 1.0f, 0.0f}});
	model_matrix = glms_translate(model_matrix, (vec3s){{-0.5f, -0.5f, -0.5f}});

	Renderer_RenderModel(&game->renderer, &model, 0, model_matrix);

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
