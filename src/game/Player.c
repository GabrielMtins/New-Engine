#include "engine/Entity.h"
#include "engine/Game.h"

void Player_Create(Game *game, Entity *entity) {
	(void) game;
	(void) entity;

	entity->position = (vec3s) {{
		0.0f, 1.0f, 3.0f
	}};

	entity->hitbox.aabb = (Hitbox) {
		GLMS_VEC3_ZERO,
		{{0.5f, 1.0f, 0.5f}}
	};

	entity->hitbox.type = HITBOX_AABB;
	entity->hitbox.layer = 1;
	entity->hitbox.mask = 1;
	entity->hitbox.weight = 1.0f;
}

void Player_Update(Scene *scene, Entity *entity, float dt) {
	const bool *keys = SDL_GetKeyboardState(NULL);

	entity->velocity = GLMS_VEC3_ZERO;

	if(InputSystem_GetKey(&scene->input_system, INPUT_FORWARD)) {
		entity->velocity.z += -1.0f;
	}

	if(keys[SDL_SCANCODE_S]) {
		entity->velocity.z += +1.0f;
	}

	if(keys[SDL_SCANCODE_A]) {
		entity->velocity.x += -1.0f;
	}

	if(keys[SDL_SCANCODE_D]) {
		entity->velocity.x += +1.0f;
	}

	if(keys[SDL_SCANCODE_SPACE]) {
		entity->velocity.y += +1.0f;
	}

	if(keys[SDL_SCANCODE_LSHIFT]) {
		entity->velocity.y += -1.0f;
	}

	entity->velocity = glms_normalize(entity->velocity);
	entity->velocity = glms_vec3_rotate(entity->velocity, entity->player.view_rotations.y, (vec3s){{0.0f, 1.0f, 0.0f}});
	entity->velocity = glms_vec3_scale(entity->velocity, 4.0f);

	entity->player.view_rotations.x -= scene->input_system.mouse_motion.y;
	entity->player.view_rotations.y -= scene->input_system.mouse_motion.x;

	scene->render_system.camera.position = Hitbox_GetCenter(&entity->hitbox.aabb);
	scene->render_system.camera.rotations = entity->player.view_rotations;
}
