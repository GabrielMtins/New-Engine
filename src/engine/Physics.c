#include "engine/Physics.h"

static void Physics_SolveEntityCollision(Scene *scene, Entity *entity);
static void Physics_RemoveEntityVelocityComponent(Entity *entity, vec3s separate);
static bool Physics_IsEntityOnIgnoreList(const Entity *entity, const EntityId *ignore, size_t len);
static bool Physics_TestCollisionAABBEntity(const Scene *scene, const AABB *aabb, const Entity *entity);
static bool Physics_TestCollisionAABBMapModel(const Scene *scene, const AABB *aabb, MapModelId id);
static ColInfo Physics_QueryCollisionAABBEntity(const Scene *scene, const AABB *aabb, const Entity *entity);
static ColInfo Physics_QueryCollisionAABBMapModel(const Scene *scene, const AABB *aabb, MapModelId id);

void Physics_MoveEntities(Scene *scene, float dt) {
	if(Arena_IsEmpty(scene->entities)) return;

	Entity *entity;

	Arena_ForEach(entity, scene->entities) {
		if(!Entity_IsValid(entity)) continue;

		vec3s delta = glms_vec3_scale(entity->velocity, dt);
		entity->position = glms_vec3_add(entity->position, delta);

		if(entity->hitbox.type != HITBOX_AABB) continue;

		Entity_UpdateAABB(entity);

		Physics_SolveEntityCollision(scene, entity);
	}
}

bool Physics_TestCollisionEntity(const Scene *scene, const Entity *entity) {
	switch(entity->hitbox.type) {
		case HITBOX_AABB:
			return Physics_TestCollisionAABBEx(
					scene,
					&entity->hitbox.aabb,
					entity->hitbox.mask,
					&entity->id,
					1
					);
			break;

		case HITBOX_MAP:
			return Physics_TestCollisionMapModelEx(
					scene,
					entity->hitbox.map_model_id,
					entity->hitbox.mask,
					entity->position,
					&entity->id,
					1
					);
			break;

		default:
			break;
	}

	return false;
}

bool Physics_TestCollisionAABB(const Scene *scene, const AABB *aabb, uint32_t mask) {
	return Physics_TestCollisionAABBEx(scene, aabb, mask, NULL, 0);
}

bool Physics_TestCollisionAABBEx(const Scene *scene, const AABB *aabb, uint32_t mask, const EntityId *ignore, size_t len) {
	const Entity *entity;

	Arena_ForEach(entity, scene->entities) {
		if(!Entity_IsValid(entity)) continue;
		if(Physics_IsEntityOnIgnoreList(entity, ignore, len)) continue;
		if(!(mask & entity->hitbox.layer)) continue;

		if(Physics_TestCollisionAABBEntity(scene, aabb, entity)) {
			return true;
		}
	}

	return false;
}

bool Physics_TestCollisionMapModel(const Scene *scene, MapModelId id, uint32_t mask, vec3s offset) {
	return Physics_TestCollisionMapModelEx(
			scene,
			id,
			mask,
			offset,
			NULL,
			0
			);
}

bool Physics_TestCollisionMapModelEx(const Scene *scene, MapModelId id, uint32_t mask, vec3s offset, const EntityId *ignore, size_t len) {
	const Entity *entity;

	Arena_ForEach(entity, scene->entities) {
		if(!Entity_IsValid(entity)) continue;
		if(Physics_IsEntityOnIgnoreList(entity, ignore, len)) continue;
		if(!(mask & entity->hitbox.layer)) continue;

		if(entity->hitbox.type != HITBOX_AABB) continue;

		bool test = Physics_TestCollisionAABBMapModel(
				scene,
				&(AABB) {
					.position = glms_vec3_sub(entity->hitbox.aabb.position, offset),
					.size = entity->hitbox.aabb.size
				},
				id
				);


		if(test) {
			return true;
		}
	}

	return false;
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
		if(!Entity_IsValid(entity)) continue;

		if(Physics_IsEntityOnIgnoreList(entity, ignore, len)) continue;

		if(!(mask & entity->hitbox.layer)) continue;

		ColInfo new_info = Physics_QueryCollisionAABBEntity(scene, aabb, entity);

		if(!new_info.collision) continue;

		if(glms_vec3_norm2(new_info.separate) > glms_vec3_norm2(info.separate)) {
			info = new_info;
		}
	}

	if(glms_vec3_norm2(info.separate) < 1e-6f) {
		info.collision = false;
	}

	return info;
}

vec3s Physics_Accelerate(vec3s velocity, vec3s wish_dir, float acceleration, float max_speed, float dt) {
	vec3s velocity_xz = {{velocity.x, 0.0f, velocity.z}};

	float speed = glms_dot(velocity_xz, wish_dir);

	float max_add_speed = max_speed - speed;
	float add_speed = acceleration * dt;

	if(max_add_speed < 0.0f) max_add_speed = 0.0f;

	if(add_speed > max_add_speed) add_speed = max_add_speed;

	return glms_vec3_add(
			velocity,
			glms_vec3_scale(wish_dir, add_speed)
			);
}

vec3s Physics_ApplyFriction(vec3s velocity, float friction, float dt) {
	float speed = glms_vec3_norm(velocity);
	float sub_speed = speed * friction * dt;

	if(speed < 1e-3f || sub_speed > speed) {
		return GLMS_VEC3_ZERO;
	}

	return glms_vec3_scale(velocity, (speed - sub_speed) / speed);
}

static void Physics_SolveEntityCollision(Scene *scene, Entity *entity) {
	for(int i = 0; i < 4; i++) {
		ColInfo info = Physics_QueryCollisionEntity(scene, entity);

		if(!info.collision) {
			break;
		}

		entity->position = glms_vec3_add(entity->position, info.separate);
		Entity_UpdateAABB(entity);

		Physics_RemoveEntityVelocityComponent(entity, info.separate);

	}
}

static void Physics_RemoveEntityVelocityComponent(Entity *entity, vec3s separate) {
	separate = glms_vec3_normalize(separate);

	vec3s component = glms_vec3_scale(separate, glms_vec3_dot(separate, entity->velocity));

	entity->velocity = glms_vec3_sub(entity->velocity, component);
}

static bool Physics_IsEntityOnIgnoreList(const Entity *entity, const EntityId *ignore, size_t len) {
	for(size_t i = 0; i < len; i++) {
		if(Entity_IdEquals(entity->id, ignore[i])) return true;
	}

	return false;
}

static bool Physics_TestCollisionAABBEntity(const Scene *scene, const AABB *aabb, const Entity *entity) {
	switch(entity->hitbox.type) {
		case HITBOX_NONE:
			break;

		case HITBOX_AABB:
			return Collision_Test2AABB(aabb, &entity->hitbox.aabb);
			break;

		case HITBOX_MAP:
			return Physics_TestCollisionAABBMapModel(
					scene,
					&(AABB) {
						.position = glms_vec3_sub(aabb->position, entity->position),
						.size = aabb->size
					},
					entity->hitbox.map_model_id
					);
			break;
	}

	return false;
}

static bool Physics_TestCollisionAABBMapModel(const Scene *scene, const AABB *aabb, MapModelId id) {
	const MapModelData *data = &Arena_Get(scene->map.model_data, id);

	for(size_t i = 0; i < data->num_brushes; i++) {
		Polyhedron polyhedron = Map_GetBrushPolyhedron(&scene->map, data->brush_start + i);

		if(Collision_TestAABBPolyhedron(aabb, &polyhedron)) {
			return true;
		}
	}

	return false;
}

static ColInfo Physics_QueryCollisionAABBEntity(const Scene *scene, const AABB *aabb, const Entity *entity) {
	ColInfo info = {.collision = false};

	switch(entity->hitbox.type) {
		case HITBOX_NONE:
			break;

		case HITBOX_AABB:
			info.collision = Collision_Separate2AABB(
					aabb,
					&entity->hitbox.aabb,
					&info.separate
					);
			break;

		case HITBOX_MAP:
			info = Physics_QueryCollisionAABBMapModel(
					scene,
					&(AABB) {
						.position = glms_vec3_sub(aabb->position, entity->position),
						.size = aabb->size
					},
					entity->hitbox.map_model_id
					);
			break;
	}

	return info;
}

static ColInfo Physics_QueryCollisionAABBMapModel(const Scene *scene, const AABB *aabb, MapModelId id) {
	ColInfo info = {0};
	const MapModelData *data = &Arena_Get(scene->map.model_data, id);

	for(size_t i = 0; i < data->num_brushes; i++) {
		Polyhedron polyhedron = Map_GetBrushPolyhedron(&scene->map, data->brush_start + i);

		if(!Collision_Test2AABB(aabb, &polyhedron.aabb)) {
			continue;
		}

		ColInfo new_info;

		new_info.collision = Collision_SeparateAABBPolyhedron(aabb, &polyhedron, &new_info.separate);

		if(!new_info.collision) continue;

		if(glms_vec3_norm2(new_info.separate) > glms_vec3_norm2(info.separate)) {
			info = new_info;
		}
	}

	return info;
}
