#ifndef COLLISION_H
#define COLLISION_H

#include "base/Global.h"

typedef struct Hitbox {
	vec3s pos;
	vec3s size;
} Hitbox;

vec3s Hitbox_GetCenter(const Hitbox *hitbox);

void Collision_Init(void);

bool Collision_TestHitboxHitbox(const Hitbox *a, const Hitbox *b);

bool Collision_TestHitboxPolyhedron(const Hitbox *aabb, const vec3s *points, size_t num_points);

bool Collision_SeparateHitboxHitbox(const Hitbox *a, const Hitbox *b, vec3s *translate);

bool Collision_SeparateHitboxPolyhedron(const Hitbox *aabb, const vec3s *points, size_t num_points, vec3s *translate);

#endif
