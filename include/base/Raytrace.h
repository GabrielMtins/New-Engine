#ifndef RAYTRACE_H
#define RAYTRACE_H

#include "base/Map.h"
#include "base/Collision.h"

bool Raytrace_Polyhedron(const Polyhedron *polyhedron, vec3s pos, vec3s origin, vec3s dir, float *u);

bool Raytrace_AABB(const AABB *aabb, vec3s pos, vec3s origin, vec3s dir, float *u);

bool Raytrace_MapModel(const Map *map, MapModelId id, vec3s origin, vec3s dir, float *u, size_t *triangle_index_start);

vec3s Raytrace_GetMapModelLight(const Map *map, MapModelId id, vec3s origin, vec3s dir);

#endif
