#include "engine/Movement.h"
#include "engine/Physics.h"

void Movement_ApplyGravity(const Scene *scene, Entity *entity, float dt) {
	entity->velocity = glms_vec3_sub(
			entity->velocity,
			glms_vec3_scale(scene->scene_vars.gravity, dt)
			);
}

bool Movement_IsEntityOnFloor(const Scene *scene, const Entity *entity) {
	AABB aabb = entity->hitbox.aabb;

	aabb.position.y -= 0.1f;
	aabb.size.y = 0.1f;

	aabb.position.x += aabb.size.x * 0.1f;
	aabb.position.z += aabb.size.z * 0.1f;

	aabb.size.x *= 0.8f;
	aabb.size.z *= 0.8f;

	return Physics_TestCollisionAABBEx(scene, &aabb, entity->hitbox.mask, &entity->id, 1);
}

void Movement_ApplyMovement(const Scene *scene, Entity *entity, vec3s wish_dir, float dt) {
	bool on_floor = Movement_IsEntityOnFloor(scene, entity);

	if(on_floor) {
		entity->velocity = Physics_ApplyFriction(
				entity->velocity,
				scene->scene_vars.friction,
				dt
				);

		entity->velocity = Physics_Accelerate(
				entity->velocity,
				wish_dir,
				scene->scene_vars.acceleration,
				scene->scene_vars.max_speed,
				dt
				);
	} else {
		entity->velocity = Physics_Accelerate(
				entity->velocity,
				wish_dir,
				scene->scene_vars.air_acceleration,
				scene->scene_vars.max_speed,
				dt
				);

		Movement_ApplyGravity(scene, entity, dt);
	}
	/*
	entity->velocity = Physics_ApplyFriction(
			entity->velocity,
			scene->scene_vars.friction,
			dt
			);

	entity->velocity = Physics_Accelerate(
			entity->velocity,
			wish_dir,
			scene->scene_vars.acceleration,
			scene->scene_vars.max_speed,
			dt
			);
			*/

}
