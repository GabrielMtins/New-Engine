#include "base/Raytrace.h"

static float Plane_Distance(vec4s plane, vec3s point);
static bool Raytrace_Plane(vec4s plane, vec3s origin, vec3s dir, float *u);
static bool Raytrace_Brush(const Map *map, size_t brush_index, vec3s origin, vec3s dir, float *u, size_t *triangle_index_start);

bool Raytrace_Polyhedron(const Polyhedron *polyhedron, vec3s origin, vec3s dir, float *u) {
	bool found = false;

	for(size_t i = 0; i < polyhedron->num_planes; i++) {
		float new_u;

		if(!Raytrace_Plane(polyhedron->planes[i], origin, dir, &new_u)) {
			continue;
		}

		vec3s pos = glms_vec3_add(origin, glms_vec3_scale(dir, new_u));

		bool skip = false;

		for(size_t j = 0; j < polyhedron->num_planes; j++) {
			if(i == j) continue;

			if(Plane_Distance(polyhedron->planes[j], pos) > 0.0f) {
				skip = true;
				break;
			}
		}

		if(skip) continue;

		if(!u) return true;
		if(!found || new_u < *u) *u = new_u;

		found = true;
	}

	return found;
}

bool Raytrace_AABB(const AABB *aabb, vec3s origin, vec3s dir, float *u) {
	vec3s aabb_min = aabb->position;
	vec3s aabb_max = glms_vec3_add(aabb->position, aabb->size);

	const vec4s planes[] = {
		{{-1.0f, 0.0f, 0.0f, -aabb_min.x}},
		{{0.0f, -1.0f, 0.0f, -aabb_min.y}},
		{{0.0f, 0.0f, -1.0f, -aabb_min.z}},
		{{+1.0f, 0.0f, 0.0f, +aabb_max.x}},
		{{0.0f, +1.0f, 0.0f, +aabb_max.y}},
		{{0.0f, 0.0f, +1.0f, +aabb_max.z}},
	};

	const Polyhedron polyhedron = {
		.planes = planes,
		.num_planes = 6
	};

	return Raytrace_Polyhedron(&polyhedron, origin, dir, u);
}

bool Raytrace_MapModel(const Map *map, MapModelId id, vec3s origin, vec3s dir, float *u, size_t *triangle_index_start) {
	const MapModelData *model = &Arena_Get(map->model_data, id);
	bool found = false;

	for(size_t i = 0; i < model->num_brushes; i++) {
		float new_u;
		size_t new_triangle;

		if(!Raytrace_Brush(map, model->brush_start + i, origin, dir, &new_u, &new_triangle)) {
			continue;
		}

		if(!u) return true;

		if(!found || new_u < *u) {
			*u = new_u;
			if(triangle_index_start) *triangle_index_start = new_triangle;
		}

		found = true;
	}

	return found;
}

vec3s Raytrace_GetMapModelLight(const Map *map, MapModelId id, vec3s origin, vec3s dir) {
	float u;
	size_t triangle_index_start;

	if(!Raytrace_MapModel(map, id, origin, dir, &u, &triangle_index_start)) {
		return GLMS_VEC3_ZERO;
	}


	vec3s point = glms_vec3_add(origin, glms_vec3_scale(dir, u));

	return Map_GetLightmapColorForPoint(map, point, triangle_index_start);
}

static float Plane_Distance(vec4s plane, vec3s point) {
	return glm_vec3_dot(plane.raw, point.raw) - plane.w;
}

static bool Raytrace_Plane(vec4s plane, vec3s origin, vec3s dir, float *u) {
	float distance = Plane_Distance(plane, origin);
	float den = glm_vec3_dot(plane.raw, dir.raw);

	if(fabsf(den) < 1e-6f) {
		return false;
	}

	float new_u = -distance / den;

	if(new_u < 0.0f) return false;

	*u = new_u;

	return true;
}

static bool Raytrace_Brush(const Map *map, size_t brush_index, vec3s origin, vec3s dir, float *u, size_t *triangle_index_start) {
	const MapBrushData *brush = &Arena_Get(map->brush_data, brush_index);
	bool found = false;

	for(size_t i = 0; i < brush->num_indices; i += 3) {
		const vec3s v[] = {
			Map_GetMapVertexForIndex(map, brush->index_start + i + 0).pos,
			Map_GetMapVertexForIndex(map, brush->index_start + i + 1).pos,
			Map_GetMapVertexForIndex(map, brush->index_start + i + 2).pos,
		};

		float new_u;

		if(!glms_ray_triangle(origin, dir, v[0], v[1], v[2], &new_u)) {
			continue;
		}
		
		if(new_u < 0.0f) continue;

		if(!found || new_u < *u) {
			*triangle_index_start = brush->index_start + i;
			*u = new_u;
		}

		found = true;
	}

	return found;
}
