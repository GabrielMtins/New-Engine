#include "engine/Physics.h"

static ColInfo Physics_QueryCollisionAABBEntity(const Scene *scene, const AABB *aabb, const Entity *entity);
static ColInfo Physics_QueryCollisionAABBMapModel(const Scene *scene, const AABB *aabb, MapModelId id);

void Physics_MoveEntities(Scene *scene, float dt) {
	if(Arena_IsEmpty(scene->entities)) return;

	Entity *entity;

	Arena_ForEach(entity, scene->entities) {
		if(!Entity_IsValid(entity)) continue;

		vec3s delta = glms_vec3_scale(entity->velocity, dt);
		entity->position = glms_vec3_add(entity->position, delta);

		Entity_UpdateAABB(entity);

		for(int i = 0; i < 4; i++) {
			ColInfo info = Physics_QueryCollisionEntity(scene, entity);

			if(!info.collision) {
				break;
			}

			entity->position = glms_vec3_add(entity->position, info.separate);
			Entity_UpdateAABB(entity);
		}
	}
}

ColInfo Physics_QueryCollisionEntity(const Scene *scene, const Entity *entity) {
	if(entity->hitbox.type != HITBOX_AABB) {
		return (ColInfo) {.collision = false};
	}

	return Physics_QueryCollisionAABBEx(
			scene,
			&entity->hitbox.aabb,
			entity->hitbox.mask,
			&entity->id,
			1
			);
}

ColInfo Physics_QueryCollisionAABB(const Scene *scene, const AABB *aabb, uint32_t mask) {
	return Physics_QueryCollisionAABBEx(scene, aabb, mask, NULL, 0);
}

ColInfo Physics_QueryCollisionAABBEx(const Scene *scene, const AABB *aabb, uint32_t mask, const EntityId *ignore, size_t len) {
	ColInfo info = {0};
	const Entity *entity;

	Arena_ForEach(entity, scene->entities) {
		bool skip = false;

		if(!Entity_IsValid(entity)) continue;

		for(size_t i = 0; i < len; i++) {
			if(Entity_IdEquals(ignore[i], entity->id)) {
				skip = true;
				break;
			}
		}

		if(skip) continue;

		if(!(mask & entity->hitbox.layer)) continue;

		ColInfo new_info = Physics_QueryCollisionAABBEntity(scene, aabb, entity);

		if(!new_info.collision) continue;

		if(glms_vec3_norm2(new_info.separate) > glms_vec3_norm2(info.separate)) {
			info = new_info;
		}
	}

	return info;
}

static ColInfo Physics_QueryCollisionAABBEntity(const Scene *scene, const AABB *aabb, const Entity *entity) {
	ColInfo info = {.collision = false};

	switch(entity->hitbox.type) {
		case HITBOX_NONE:
			break;

		case HITBOX_AABB:
			info.collision = Collision_Separate2AABB(
					aabb,
					&(AABB) {
						.position = glms_vec3_sub(aabb->position, entity->position),
						.size = aabb->size
					},
					&info.separate
					);
			break;

		case HITBOX_MAP:
			info = Physics_QueryCollisionAABBMapModel(scene, aabb, entity->hitbox.model_id);
			break;
	}

	return info;
}

static ColInfo Physics_QueryCollisionAABBMapModel(const Scene *scene, const AABB *aabb, MapModelId id) {
	ColInfo info = {0};
	const MapModelData *data = &Arena_Get(scene->map.model_data, id);

	for(size_t i = 0; i < data->num_brushes; i++) {
		Polyhedron polyhedron = Map_GetBrushPolyhedron(&scene->map, data->brush_start + i);

		ColInfo new_info;

		new_info.collision = Collision_SeparateAABBPolyhedron(aabb, &polyhedron, &new_info.separate);

		if(!new_info.collision) continue;

		if(glms_vec3_norm2(new_info.separate) > glms_vec3_norm2(info.separate)) {
			info = new_info;
		}
	}

	return info;
}
