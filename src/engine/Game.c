#include "engine/Game.h"
#include "base/Map.h"
#include <stdio.h>

static Model model = {0};
static Map map = {0};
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

	game->renderer.projection3d = glms_perspective(glm_rad(60.0f), 1.33f, 0.1f, 100.0f);
	game->renderer.view3d = glms_mat4_identity();

	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);

	game->renderer.view3d = glms_rotate_x(game->renderer.view3d, 0.3f);
	game->renderer.view3d = glms_rotate_y(game->renderer.view3d, -0.3f);

	//game->renderer.view3d = glms_translate(game->renderer.view3d, (vec3s){{0.0f, 0.0f, -2.0f}});

	Map_Init(&map, &game->resources);
	Model_Load(&model, &game->resources, "cube.mdl");
	Map_Load(&map, "test.bin");

	floor_texture = ResourcesGL_GetAvailTexture(&game->resources);

	ResourcesGL_LoadTextureFromFile(floor_texture, "./floor.png");

	/*
	printf("%u\n", map.model_data.data[0].index_start);
	printf("%u\n", map.model_data.data[0].num_indices);
	*/

	return true;
}

void Game_Loop(Game *game) {
	Game_PollEvents(game);

	Renderer_RenderClear();

	Renderer_BeginModelRendering(&game->renderer);

	float time = SDL_GetTicks() * 0.001f * 0.25f; 

	mat4s model_matrix = glms_mat4_identity();
	/*
	model_matrix = glms_translate(model_matrix, (vec3s){{-32.0f, -32.0f, 96.0f}});
	*/
	//model_matrix = glms_rotate(model_matrix, 2.0f * time, (vec3s){{1.0f, 0.0f, 0.0f}});
	//model_matrix = glms_rotate(model_matrix, time, (vec3s){{0.0f, 1.0f, 0.0f}});
	//model_matrix = glms_translate(model_matrix, (vec3s){{-0.5f, -0.5f, -0.5f}});

	//Renderer_RenderModel(&game->renderer, &model, 0, model_matrix);

	model_matrix = glms_mat4_identity();
	/*
	model_matrix = glms_translate(model_matrix, (vec3s){{-0.5f, -0.5f, -64.0f}});
	model_matrix = glms_rotate(model_matrix, 2.0f * time, (vec3s){{1.0f, 0.0f, 0.0f}});
	model_matrix = glms_rotate(model_matrix, time, (vec3s){{0.0f, 1.0f, 0.0f}});
	*/
	//model_matrix = glms_translate(model_matrix, (vec3s){{0.0f, -time * 10.0f, time * 20.0f}});
	model_matrix = glms_translate(model_matrix, (vec3s){{-2.5f, -2.0f, -6.0f}});

	model_matrix = glms_rotate_y(model_matrix, glm_rad(180.0f));

	Renderer_BeginMapRendering(&game->renderer, &map);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, floor_texture);

	Renderer_RenderMapModel(&game->renderer, &map, 0, model_matrix);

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
