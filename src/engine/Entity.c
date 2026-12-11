#include "engine/Entity.h"
#include "engine/Game.h"
#include "engine/DefaultEntities.h"

bool Entity_IsValid(const Entity *entity) {
	return entity->type != ENTITY_NONE;
}

void Entity_UpdateHitbox(Entity *entity) {
	if(entity->hitbox.type != HITBOX_AABB) return;

	entity->hitbox.aabb.position = entity->position;
}

void Entity_Create(Game *game, Entity *entity, EntityType type) {
	entity->id.generation++;
	entity->type = type;

	entity->render_obj.model_matrix = glms_mat4_identity();
	entity->render_obj.old_model_matrix = glms_mat4_identity();

	#define EXPAND_AS_CASE(id, prop, create, ...) case id: create(game, entity); break;
	switch(type) {
		FOR_ENTITY_TYPE(EXPAND_AS_CASE)
		FOR_DEFAULT_ENTITY_TYPE(EXPAND_AS_CASE)

		default:
			break;
	}
	#undef EXPAND_AS_CASE
}

void Entity_Update(Game *game, Entity *entity, float dt) {
	#define EXPAND_AS_CASE(id, prop, create, update) case id: update(game, entity, dt); break;
	switch(entity->type) {
		FOR_ENTITY_TYPE(EXPAND_AS_CASE);
		FOR_DEFAULT_ENTITY_TYPE(EXPAND_AS_CASE)

		default:
			break;
	}
	#undef EXPAND_AS_CASE
}

// DEFAULT FUNCTIONS

void Entity_NullCreate(Game *game, Entity *entity) {
	(void) game;
	(void) entity;
}

void Entity_NullUpdate(Game *game, Entity *entity, float dt) {
	(void) game;
	(void) entity;
	(void) dt;
}
