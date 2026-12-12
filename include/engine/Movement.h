#ifndef MOVEMENT_H
#define MOVEMENT_H

#include "engine/Scene.h"

void Movement_ApplyGravity(const Scene *scene, Entity *entity, float dt);

bool Movement_IsEntityOnFloor(const Scene *scene, const Entity *entity);

void Movement_ApplyMovement(const Scene *scene, Entity *entity, vec3s wish_dir, bool jumped, float dt);

#endif
