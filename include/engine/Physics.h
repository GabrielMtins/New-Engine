#ifndef PHYSICS_H
#define PHYSICS_H

#include "base/Map.h"
#include "engine/Entity.h"
#include "engine/Scene.h"

typedef struct ColInfo {
	bool collision;
	vec3s separate;
} ColInfo;

void Physics_MoveEntities(Scene *scene, float dt);

bool Physics_TestCollisionEntity(const Scene *scene, const Entity *entity);

bool Physics_TestCollisionAABB(const Scene *scene, const AABB *aabb, uint32_t mask);

bool Physics_TestCollisionAABBEx(const Scene *scene, const AABB *aabb, uint32_t mask, const EntityId *ignore, size_t len);

bool Physics_TestCollisionMapModel(const Scene *scene, MapModelId id, uint32_t mask, vec3s offset);

bool Physics_TestCollisionMapModelEx(const Scene *scene, MapModelId id, uint32_t mask, vec3s offset, const EntityId *ignore, size_t len);

ColInfo Physics_QueryCollisionEntity(const Scene *scene, const Entity *entity);

ColInfo Physics_QueryCollisionAABB(const Scene *scene, const AABB *aabb, uint32_t mask);

ColInfo Physics_QueryCollisionAABBEx(const Scene *scene, const AABB *aabb, uint32_t mask, const EntityId *ignore, size_t len);

vec3s Physics_Accelerate(vec3s velocity, vec3s wish_dir, float acceleration, float max_speed, float dt);

vec3s Physics_ApplyFriction(vec3s velocity, float friction, float dt);

#endif
