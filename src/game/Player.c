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

void Player_Update(Game *game, Entity *entity, float dt) {
	const bool *keys = SDL_GetKeyboardState(NULL);

	entity->velocity = GLMS_VEC3_ZERO;

	if(keys[SDL_SCANCODE_W]) {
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

	entity->player.view_rotations.x -= game->ctx.mouse_motion.y;
	entity->player.view_rotations.y -= game->ctx.mouse_motion.x;

	mat4s view = glms_mat4_identity();

	view = glms_rotate_x(view, -entity->player.view_rotations.x);
	view = glms_rotate_y(view, -entity->player.view_rotations.y);
	view = glms_translate(view, glms_vec3_negate(Hitbox_GetCenter(&entity->hitbox.aabb)));

	game->renderer.view3d = view;
}
