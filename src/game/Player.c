#include "engine/Entity.h"
#include "engine/Game.h"
#include "engine/Physics.h"
#include "engine/Movement.h"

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
}

static float player_time = 0.0f;

void Player_Update(Scene *scene, Entity *entity, float dt) {
	player_time += dt;

	entity->render_obj.model_matrix = glms_translate_make((vec3s){{cosf(player_time), 0.0f, 0.0f}});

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
}
