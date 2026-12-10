#include "engine/Game.h"
#include "base/Map.h"
#include <stdio.h>

static Model model = {0};
static Map map = {0};
GLuint floor_texture;

Hitbox hitbox = {{{0.0f, 0.0f, 4.0f}}, {{0.5f, 1.0f, 0.5f}}};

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

	vec3s move = {0};

	const bool *keys = SDL_GetKeyboardState(NULL);

	if(keys[SDL_SCANCODE_W]) {
		move.z -= 1.0f;
	}

	if(keys[SDL_SCANCODE_S]) {
		move.z += 1.0f;
	}

	if(keys[SDL_SCANCODE_A]) {
		move.x -= 1.0f;
	}

	if(keys[SDL_SCANCODE_D]) {
		move.x += 1.0f;
	}

	if(keys[SDL_SCANCODE_SPACE]) {
		move.y += 1.0f;
	}

	if(keys[SDL_SCANCODE_LSHIFT]) {
		move.y -= 1.0f;
	}

	move = glms_normalize(move);
	move = glms_vec3_scale(move, 0.05f);

	hitbox.pos = glms_vec3_add(hitbox.pos, move);

	for(size_t i = 0; i < map.brush_data.len; i++) {
		vec3s *points = map.points.data + map.brush_data.data[i].point_start;
		size_t size = map.brush_data.data[i].num_points;

		/*
		printf("%u\n", map.brush_data.data[i].point_start);
		printf("%zu\n\n", size);
		*/

		//printf("%f %f %f\n", points[3].x, points[3].y, points[3].z);

		vec3s sep;

		if(Collision_SeparateHitboxPolyhedron(&hitbox, points, size, &sep)) {
			//printf("%zu\n", i);
			hitbox.pos = glms_vec3_add(hitbox.pos, sep);
		}

		//if()
	}

	mat4s view_matrix = glms_mat4_identity();
	view_matrix = glms_translate(view_matrix, glms_vec3_scale(Hitbox_GetCenter(&hitbox), -1.0f));

	game->renderer.view3d = view_matrix;

	Renderer_RenderClear();

	Renderer_BeginModelRendering(&game->renderer);

	//float time = SDL_GetTicks() * 0.001f * 0.25f; 

	mat4s model_matrix;

	model_matrix = glms_mat4_identity();
	//model_matrix = glms_rotate_y(model_matrix, glm_rad(180.0f));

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
