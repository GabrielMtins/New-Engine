#ifndef COLLISION_H
#define COLLISION_H

#include "base/Global.h"

typedef struct Hitbox {
	vec3s position;
	vec3s size;
} Hitbox;

typedef struct Polyhedron {
	const vec3s *points;
	size_t num_points;

	const vec4s *planes;
	size_t num_planes;

	Hitbox aabb;
} Polyhedron;

vec3s Hitbox_GetCenter(const Hitbox *hitbox);

void Collision_Init(void);

bool Collision_Test2AABB(const Hitbox *a, const Hitbox *b);

bool Collision_TestAABBPolyhedron(const Hitbox *aabb, const Polyhedron *polyhedron);

bool Collision_Separate2AABB(const Hitbox *a, const Hitbox *b, vec3s *translate);

bool Collision_SeparateAABBPolyhedron(const Hitbox *aabb, const Polyhedron *polyhedron, vec3s *translate);

#endif
