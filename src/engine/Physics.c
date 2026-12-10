#include "engine/Physics.h"

static void Physics_TestCollisionPair(Scene *scene, Entity *entity, Entity *other);
static void Physics_TestCollisionPairBothAABB(Entity *entity, Entity *other);
static void Physics_TestCollisionPairAABBMap(Scene *scene, Entity *entity, Entity *other);
static void Physics_TestCollisionPairAABBBrush(Scene *scene, Entity *entity, size_t brush_index);

void Physics_MoveEntities(Scene *scene, float dt) {
	if(Arena_IsEmpty(scene->entities)) return;

	Entity *entity;

	Arena_ForEach(entity, scene->entities) {
		if(!Entity_IsValid(entity)) continue;

		vec3s delta = glms_vec3_scale(entity->velocity, dt);
		entity->position = glms_vec3_add(entity->position, delta);

		Entity_UpdateHitbox(entity);
	}

	for(size_t i = 0; i < scene->entities.len - 1; i++) {
		for(size_t j = i + 1; j < scene->entities.len; j++) {
			Entity *entity = &Arena_Get(scene->entities, i);
			Entity *other = &Arena_Get(scene->entities, j);

			if(!Entity_IsValid(entity) || !Entity_IsValid(other)) {
				continue;
			}

			Physics_TestCollisionPair(scene, entity, other);
		}
	}
}

static void Physics_TestCollisionPair(Scene *scene, Entity *entity, Entity *other) {
	if(!((entity->hitbox.layer & other->hitbox.mask) || (entity->hitbox.mask & other->hitbox.layer))) {
		return;
	}

	if(entity->hitbox.type == HITBOX_MAP) {
		if(other->hitbox.type != HITBOX_AABB) return;

		Entity *save = other;
		other = entity;
		entity = save;
	}

	switch(other->hitbox.type) {
		case HITBOX_AABB:
			Physics_TestCollisionPairBothAABB(entity, other);
			break;

		case HITBOX_MAP:
			Physics_TestCollisionPairAABBMap(scene, entity, other);
			break;
	}
}

static void Physics_TestCollisionPairBothAABB(Entity *entity, Entity *other) {
	vec3s sep;

	if(!Collision_Separate2AABB(&entity->hitbox.aabb, &other->hitbox.aabb, &sep)) {
		return;
	}

	float w1, w2; // weights

	w1 = 1.0f / entity->hitbox.weight;
	w2 = 1.0f / other->hitbox.weight;

	if(!(entity->hitbox.mask & other->hitbox.layer)) {
		w1 = 0.0f;
	}

	if(!(other->hitbox.mask & entity->hitbox.layer)) {
		w2 = 0.0f;
	}

	vec3s translate1 = glms_vec3_scale(sep, w1 / (w1 + w2));
	vec3s translate2 = glms_vec3_scale(sep, -w2 / (w1 + w2));

	entity->position = glms_vec3_add(entity->position, translate1);
	other->position = glms_vec3_add(other->position, translate2);

	Entity_UpdateHitbox(entity);
	Entity_UpdateHitbox(other);
}

// TODO: implement optimization to use octree if the other entity is worldspawn
static void Physics_TestCollisionPairAABBMap(Scene *scene, Entity *entity, Entity *other) {
	const MapModelData *model = &Arena_Get(scene->map.model_data, other->hitbox.model_id);

	for(size_t i = 0; i < model->num_brushes; i++) {
		Physics_TestCollisionPairAABBBrush(scene, entity, model->brush_start + i);
	}
}

// TODO: translate hitbox if necessary
static void Physics_TestCollisionPairAABBBrush(Scene *scene, Entity *entity, size_t brush_index) {
	const MapBrushData *brush_data = &Arena_Get(scene->map.brush_data, brush_index);

	if(!Collision_Test2AABB(&brush_data->hitbox, &entity->hitbox.aabb)) {
		return;
	}

	Polyhedron polyhedron = {
		.points = &Arena_Get(scene->map.points, brush_data->point_start),
		.num_points = brush_data->num_points,

		.planes = &Arena_Get(scene->map.planes, brush_data->plane_start),
		.num_planes = brush_data->num_planes,
	};

	vec3s sep;

	if(!Collision_SeparateAABBPolyhedron(&entity->hitbox.aabb, &polyhedron, &sep)) {
		return;
	}

	entity->position = glms_vec3_add(entity->position, sep);
	Entity_UpdateHitbox(entity);
}
