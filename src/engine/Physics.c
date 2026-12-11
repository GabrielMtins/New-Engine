#include "engine/Physics.h"

static void Physics_TestCollisionPair(const Scene *scene, Entity *entity, Entity *other);
static void Physics_TestCollisionPairBothAABB(Entity *entity, Entity *other);
static void Physics_TestCollisionPairAABBMap(const Scene *scene, Entity *entity, Entity *other);
static void Physics_TestCollisionPairAABBBrush(const Scene *scene, Entity *entity, Entity *other, size_t brush_index);

void Physics_MoveEntities(Scene *scene, float dt) {
	if(Arena_IsEmpty(scene->entities)) return;

	Entity *entity, *other;

	Arena_ForEach(entity, scene->entities) {
		if(!Entity_IsValid(entity)) continue;

		vec3s delta = glms_vec3_scale(entity->velocity, dt);
		entity->position = glms_vec3_add(entity->position, delta);

		Entity_UpdateHitbox(entity);

		Arena_ForEach(other, scene->entities) {
			if(entity == other) continue;
			if(!Entity_IsValid(other)) continue;

			Physics_TestCollisionPair(scene, entity, other);
		}
	}
}

static void Physics_TestCollisionPair(const Scene *scene, Entity *entity, Entity *other) {
	if(!(entity->hitbox.mask & other->hitbox.layer)) {
		return;
	}

	if(entity->hitbox.type != HITBOX_AABB) {
		return;
	}

	switch(other->hitbox.type) {
		case HITBOX_AABB:
			Physics_TestCollisionPairBothAABB(entity, other);
			break;

		case HITBOX_MAP:
			Physics_TestCollisionPairAABBMap(scene, entity, other);
			break;

		default:
			break;
	}
}

static void Physics_TestCollisionPairBothAABB(Entity *entity, Entity *other) {
	vec3s sep;

	if(!Collision_Separate2AABB(&entity->hitbox.aabb, &other->hitbox.aabb, &sep)) {
		return;
	}

	entity->position = glms_vec3_add(entity->position, sep);
	Entity_UpdateHitbox(entity);
}

// TODO: implement optimization to use octree if the other entity is worldspawn
static void Physics_TestCollisionPairAABBMap(const Scene *scene, Entity *entity, Entity *other) {
	const MapModelData *model = &Arena_Get(scene->map.model_data, other->hitbox.model_id);

	for(size_t i = 0; i < model->num_brushes; i++) {
		Physics_TestCollisionPairAABBBrush(scene, entity, other, model->brush_start + i);
		Entity_UpdateHitbox(entity);
	}
}

static void Physics_TestCollisionPairAABBBrush(const Scene *scene, Entity *entity, Entity *other, size_t brush_index) {
	entity->hitbox.aabb.position = glms_vec3_sub(entity->hitbox.aabb.position, other->position);
	Polyhedron polyhedron = Map_GetBrushPolyhedron(&scene->map, brush_index);

	if(!Collision_Test2AABB(&polyhedron.aabb, &entity->hitbox.aabb)) {
		return;
	}

	vec3s sep;

	if(!Collision_SeparateAABBPolyhedron(&entity->hitbox.aabb, &polyhedron, &sep)) {
		return;
	}

	entity->position = glms_vec3_add(entity->position, sep);
}
