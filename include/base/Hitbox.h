#ifndef HITBOX_H
#define HITBOX_H

#include "base/Global.h"

// TODO

typedef struct Hitbox {
	vec3s pos;
	vec3s size;
} Hitbox;

bool Collision_HitboxHitbox(const Hitbox *a, const Hitbox *b);

bool Collision_HitboxPolyhedron(const Hitbox *a, const vec4s *planes, size_t num_planes);

#endif
