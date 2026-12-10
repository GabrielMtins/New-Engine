#include "base/Collision.h"

#include <ccd/ccd.h>

typedef struct Polyhedron {
	const vec3s *points;
	size_t num_points;
} Polyhedron;

static ccd_t ccd_box_polyhedron;
static ccd_t ccd_box_box;

static void AABB_Support(const void *obj, const ccd_vec3_t *ccd_dir, ccd_vec3_t *vec);
static void Polyhedron_Support(const void *obj, const ccd_vec3_t *ccd_dir, ccd_vec3_t *vec);

vec3s Hitbox_GetCenter(const Hitbox *hitbox) {
	return glms_vec3_add(hitbox->position, glms_vec3_scale(hitbox->size, 0.5f));
}

void Collision_Init(void) {
	CCD_INIT(&ccd_box_polyhedron);
	CCD_INIT(&ccd_box_box);

	ccd_box_polyhedron.support1 = AABB_Support;
	ccd_box_polyhedron.support2 = Polyhedron_Support;
	ccd_box_polyhedron.max_iterations = 10;
	ccd_box_polyhedron.epa_tolerance = 0.01f;

	ccd_box_box.support1 = AABB_Support;
	ccd_box_box.support2 = AABB_Support;
	ccd_box_box.max_iterations = 10;
	ccd_box_polyhedron.epa_tolerance = 0.01f;
}

bool Collision_Test2AABB(const Hitbox *a, const Hitbox *b) {
	for(int i = 0; i < 3; i++) {
		if(a->position.raw[i] + a->size.raw[i] < b->position.raw[i]) return false;
		if(a->position.raw[i] > b->position.raw[i] + b->size.raw[i]) return false;
	}

	return true;
}

bool Collision_TestAABBPolyhedron(const Hitbox *aabb, const vec3s *points, size_t num_points) {
	return ccdGJKIntersect(aabb, &(Polyhedron){points, num_points}, &ccd_box_polyhedron);
}

bool Collision_Separate2AABB(const Hitbox *a, const Hitbox *b, vec3s *translate) {
	ccd_vec3_t sep;

	if(ccdGJKSeparate(a, b, &ccd_box_box, &sep) != 0) {
		return false;
	}

	for(int i = 0; i < 3; i++) {
		translate->raw[i] = -sep.v[i];
	}

	return true;
}

bool Collision_SeparateAABBPolyhedron(const Hitbox *aabb, const vec3s *points, size_t num_points, vec3s *translate) {
	ccd_vec3_t sep;

	if(ccdGJKSeparate(aabb, &(Polyhedron){points, num_points}, &ccd_box_polyhedron, &sep) != 0) {
		return false;
	}

	for(int i = 0; i < 3; i++) {
		translate->raw[i] = -sep.v[i] * 1.01f;
	}

	return true;
}

static void AABB_Support(const void *obj, const ccd_vec3_t *ccd_dir, ccd_vec3_t *vec) {
	const Hitbox *aabb = obj;

	for(int i = 0; i < 3; i++) {
		vec->v[i] = aabb->position.raw[i];

		if(ccd_dir->v[i] >= 0.0) {
			vec->v[i] += aabb->size.raw[i];
		}
	}
}

static void Polyhedron_Support(const void *obj, const ccd_vec3_t *ccd_dir, ccd_vec3_t *vec) {
	const Polyhedron *p = obj;

	vec3s dir = {{
		ccdVec3X(ccd_dir),
		ccdVec3Y(ccd_dir),
		ccdVec3Z(ccd_dir),
	}};

	float max_value = glms_dot(p->points[0], dir);
	vec3s max_point = p->points[0];

	for(size_t i = 1; i < p->num_points; i++) {
		float current_value = glms_dot(p->points[i], dir);

		if(current_value > max_value) {
			max_value = current_value;
			max_point = p->points[i];
		}
	}

	for(int i = 0; i < 3; i++) {
		vec->v[i] = max_point.raw[i];
	}
}
