#include "engine/Entity.h"
#include "engine/Game.h"
#include "engine/DefaultEntities.h"

bool Entity_IsValid(const Entity *entity) {
	if(entity == NULL) return false;

	return entity->type != ENTITY_NONE;
}

void Entity_UpdateAABB(Entity *entity) {
	if(entity->hitbox.type != HITBOX_AABB) return;

	entity->hitbox.aabb.position = entity->position;
}

void Entity_Create(Game *game, Entity *entity) {
	entity->render_obj.model_matrix = glms_mat4_identity();
	entity->render_obj.old_model_matrix = glms_mat4_identity();

	#define EXPAND_AS_CASE(id, prop, create, ...) case id: create(game, entity); break;
	switch(entity->type) {
		FOR_ENTITY_TYPE(EXPAND_AS_CASE)
		FOR_DEFAULT_ENTITY_TYPE(EXPAND_AS_CASE)

		default:
			break;
	}
	#undef EXPAND_AS_CASE
}

void Entity_Update(struct Scene *scene, Entity *entity, float dt) {
	entity->render_obj.old_model_matrix = entity->render_obj.model_matrix;

	#define EXPAND_AS_CASE(id, prop, create, update) case id: update(scene, entity, dt); break;
	switch(entity->type) {
		FOR_ENTITY_TYPE(EXPAND_AS_CASE);
		FOR_DEFAULT_ENTITY_TYPE(EXPAND_AS_CASE)

		default:
			break;
	}
	#undef EXPAND_AS_CASE
}

void Entity_Kill(Entity *entity) {
	entity->type = ENTITY_NONE;
}

bool Entity_IdEquals(EntityId id1, EntityId id2) {
	return memcmp(&id1, &id2, sizeof(id1)) == 0;
}

// DEFAULT FUNCTIONS

void Entity_NullCreate(Game *game, Entity *entity) {
	(void) game;
	(void) entity;
}

void Entity_NullUpdate(Scene *scene, Entity *entity, float dt) {
	(void) scene;
	(void) entity;
	(void) dt;
}

void Entity_NullTrigger(Scene *scene, Entity *entity) {
	(void) scene;
	(void) entity;
}
