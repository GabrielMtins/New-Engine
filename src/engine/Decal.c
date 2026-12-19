#include "engine/Decal.h"
#include "engine/Scene.h"

static mat4s Decal_GetBaseMatrix(vec3s position, vec2s size, vec3s normal);

Decal Decal_Create(Entity *parent, vec3s position, vec2s size, vec3s normal, SpriteBatchId id, uint32_t cell) {
	Decal decal = {
		.parent = parent->id,
	};

	decal.render_obj.type = RENDEROBJECT_SPRITE3D;
	decal.render_obj.old_model_matrix = glms_mat4_identity();
	decal.render_obj.sprite3d.id = id;
	decal.render_obj.sprite3d.cell = cell;

	vec3s base_pos = glms_vec3_sub(position, parent->position);

	decal.base_matrix = Decal_GetBaseMatrix(base_pos, size, glms_vec3_normalize(normal));

	return decal;
}

bool Decal_UpdatePosition(Scene *scene, Decal *decal) {
	Entity *parent = Scene_GetEntity(scene, decal->parent);

	if(parent == NULL) return false;

	decal->render_obj.old_model_matrix = decal->render_obj.model_matrix;

	decal->render_obj.model_matrix = glms_mat4_mul(
			glms_translate_make(parent->position),
			decal->base_matrix
			);

	return true;
}

static mat4s Decal_GetBaseMatrix(vec3s position, vec2s size, vec3s normal) {
	mat4s transform = glms_mat4_identity();

	float plane_angle = atan2f(normal.x, normal.z);
	float y_angle = asinf(normal.y);

	transform = glms_translate(transform, position);
	transform = glms_rotate_x(transform, -y_angle);
	transform = glms_rotate_y(transform, plane_angle);
	transform = glms_scale(transform, (vec3s) {{size.x, size.y, 1.0f}});
	transform = glms_translate_y(transform, -0.5f);

	return transform;
}
