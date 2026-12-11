#ifndef COLLISION_H
#define COLLISION_H

#include "base/Global.h"

typedef struct AABB {
	vec3s position;
	vec3s size;
} AABB;

typedef struct Polyhedron {
	const vec3s *points;
	size_t num_points;

	const vec4s *planes;
	size_t num_planes;

	AABB aabb;
} Polyhedron;

vec3s AABB_GetCenter(const AABB *hitbox);

void Collision_Init(void);

bool Collision_Test2AABB(const AABB *a, const AABB *b);

bool Collision_TestAABBPolyhedron(const AABB *aabb, const Polyhedron *polyhedron);

bool Collision_Separate2AABB(const AABB *a, const AABB *b, vec3s *translate);

bool Collision_SeparateAABBPolyhedron(const AABB *aabb, const Polyhedron *polyhedron, vec3s *translate);

#endif
