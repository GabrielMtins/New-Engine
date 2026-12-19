#include "engine/Entity.h"
#include "engine/Game.h"
#include "engine/Physics.h"
#include "engine/Movement.h"
#include "base/Raytrace.h"

void Player_Create(Game *game, Entity *entity) {
	(void) game;
	(void) entity;

	entity->position = (vec3s) {{
		0.0f, 1.0f, 3.0f
	}};

	entity->hitbox.aabb = (AABB) {
		GLMS_VEC3_ZERO,
		{{0.5f, 1.0f, 0.5f}}
	};

	entity->hitbox.type = HITBOX_AABB;
	entity->hitbox.layer = 1;
	entity->hitbox.mask = 1;

	entity->render_obj.type = RENDEROBJECT_MODEL;
	entity->render_obj.res_model.id = 0;
	entity->render_obj.res_model.color = (vec3s){{1.0f, 1.0f, 1.0f}};
}

static float player_time = 0.0f;

void Player_Update(Scene *scene, Entity *entity, float dt) {
	/*
	{
		player_time += dt;
		vec3s pos = {{cosf(player_time), 0.5f, sinf(player_time)}};
		//vec3s pos = {{entity->position.x + -1.0f, entity->position.y + 0.5f, entity->position.z + -1.0f}};
		vec3s rtx_pos = {{pos.x + 0.5f, pos.y + 0.5f, pos.z + 0.5f}};
		entity->render_obj.model_matrix = glms_translate_make(pos);

		entity->render_obj.res_model.color = Raytrace_GetMapModelLight(
				&scene->map,
				0,
				rtx_pos,
				(vec3s){{0.0f, -1.0f, 0.0f}});
	}
	*/
	{
		player_time += dt;
		vec3s pos = {{cosf(player_time) * 2.0f, 1.0f, sinf(player_time)}};

		float u;

		vec3s down = {{0.0f, -1.0f, 0.0f}};

		if(Raytrace_MapModel(&scene->map, 0, pos, down, &u, NULL)) {
			vec3s point = glms_vec3_add(pos, glms_vec3_scale(down, u));
			point.x -= 0.5f;
			point.z -= 0.5f;

			entity->render_obj.model_matrix = glms_translate_make(point);
		}

		entity->render_obj.res_model.color = Raytrace_GetMapModelLight(
				&scene->map,
				0,
				(vec3s) {{
					pos.x,
					pos.y,
					pos.z,
				}},
				down
				);
	}

	const bool *keys = SDL_GetKeyboardState(NULL);
	bool jumped = false;

	vec3s wish_dir = GLMS_VEC3_ZERO;

	if(InputSystem_GetKey(&scene->input_system, INPUT_FORWARD)) {
		wish_dir.z += -1.0f;
	}

	if(keys[SDL_SCANCODE_S]) {
		wish_dir.z += +1.0f;
	}

	if(keys[SDL_SCANCODE_A]) {
		wish_dir.x += -1.0f;
	}

	if(keys[SDL_SCANCODE_D]) {
		wish_dir.x += +1.0f;
	}

	if(keys[SDL_SCANCODE_SPACE] && Movement_IsEntityOnFloor(scene, entity)) {
		entity->velocity.y = +4.0f;
		jumped = true;
	}

	if(keys[SDL_SCANCODE_LSHIFT]) {
		wish_dir.y += -1.0f;
	}

	if(glms_vec3_norm2(wish_dir) > 0.0f) {
		wish_dir = glms_vec3_rotate(wish_dir, entity->player.view_rotations.y, (vec3s){{0.0f, 1.0f, 0.0f}});
		wish_dir = glms_normalize(wish_dir);
	}

	Movement_ApplyMovement(scene, entity, wish_dir, jumped, dt);

	entity->player.view_rotations.x -= scene->input_system.mouse_motion.y * dt * 250.0f;
	entity->player.view_rotations.y -= scene->input_system.mouse_motion.x * dt * 250.0f;

	scene->render_system.camera.position = AABB_GetCenter(&entity->hitbox.aabb);
	scene->render_system.camera.position.y = entity->hitbox.aabb.position.y + 0.7185f;

	scene->render_system.camera.rotations = entity->player.view_rotations;

	for(int i = 0; i < 16; i++) {
		RenderObject obj = {
			.type = RENDEROBJECT_SPRITE2D,
			.sprite2d = (Sprite2DRenderObject) {
				.id = 0,
				.cell = i,
			},
		};

		obj.sprite2d.position = (vec2s) {{i * 16, 0.0f}};
		obj.sprite2d.old_position = obj.sprite2d.position;

		RenderSystem_AddRenderObject(&scene->render_system, &obj);
	}

	{
		const vec3s origin = glms_vec3_add(entity->position, (vec3s){{0.25f, 0.7185f, 0.25f}});
		const vec3s dir = glms_vec3_rotate(glms_vec3_rotate(
				(vec3s) {{0.0f, 0.0f, -1.0f}},
				entity->player.view_rotations.x,
				(vec3s) {{1.0f, 0.0f, 0.0f}}
				), entity->player.view_rotations.y, (vec3s) {{0.0f, 1.0f, 0.0f}});

		float u;
		size_t triangle_index;
		if(Raytrace_MapModel(&scene->map, 0, origin, dir, &u, &triangle_index)) {
			vec3s intersection = glms_vec3_add(origin, glms_vec3_scale(dir, u * 0.98f));

			static RenderObject obj = {
				.type = RENDEROBJECT_SPRITE3D,
				.sprite3d = (Sprite3DRenderObject) {
					.id = 0,
					.cell = 0,
					//.color = Map_GetLightmapColorForPoint(&scene->map, intersection, triangle_index),
					.size = {{0.1f, 0.1f}},
				},
			};

			obj.sprite3d.color = Map_GetLightmapColorForPoint(&scene->map, intersection, triangle_index);


			mat4s m = glms_mat4_identity();
			m = glms_translate(m, intersection);
			m = glms_scale_uni(m, 0.1f);
			m = glms_translate_y(m, -0.5f);

			obj.model_matrix = m;
			//obj.old_model_matrix = obj.model_matrix;

			RenderSystem_AddRenderObject(&scene->render_system, &obj);
		}
		/*
		RenderObject obj = {
			.type = RENDEROBJECT_SPRITE3D,
			.sprite3d = (Sprite3DRenderObject) {
				.id = 0,
				.cell = 0,
				.color = {{1.0f, 1.0f, 1.0f}},
				.size = {{0.1f, 0.1f}},
			},
		};

		mat4s m = glms_mat4_identity();

		obj.model_matrix = glms_mat4_identity();
		obj.old_model_matrix = obj.model_matrix;

		RenderSystem_AddRenderObject(&scene->render_system, &obj);
		*/
	}
}
