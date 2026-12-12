#ifndef PHYSICS_H
#define PHYSICS_H

#include "base/Map.h"
#include "engine/Entity.h"
#include "engine/Scene.h"

typedef struct ColInfo {
	bool collision;
	vec3s separate;
} ColInfo;

// TODO: add mask

void Physics_MoveEntities(Scene *scene, float dt);

ColInfo Physics_QueryCollisionEntity(const Scene *scene, const Entity *entity);

ColInfo Physics_QueryCollisionAABB(const Scene *scene, const AABB *aabb, uint32_t mask);

ColInfo Physics_QueryCollisionAABBEx(const Scene *scene, const AABB *aabb, uint32_t mask, const EntityId *ignore, size_t len);

#endif
