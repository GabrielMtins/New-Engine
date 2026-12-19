#include "engine/RenderSystem.h"
#include "engine/Game.h"

static mat4s Camera_GetView(const Camera *camera);
static void RenderSystem_SetUpCameraView(const RenderSystem *system, Renderer *renderer);

int RenderObject_Compare(const void *a, const void *b) {
	const RenderObject *o1 = a;
	const RenderObject *o2 = b;

	return ((int) o1->type) - ((int) o2->type);
}

void RenderSystem_AddRenderObject(RenderSystem *system, const RenderObject *obj) {
	if(obj->type == RENDEROBJECT_NONE) return;

	Arena_Push(system->objects, *obj);
}

void RenderSystem_AddEntityObjects(RenderSystem *system, const EntityArena *entities) {
	const Entity *entity;

	Arena_ForEach(entity, *entities) {
		if(!Entity_IsValid(entity)) continue;
		if(entity->render_obj.type == RENDEROBJECT_NONE) continue;

		Arena_Push(system->objects, entity->render_obj);
	}

	Arena_Sort(system->objects, RenderObject_Compare);
}

void RenderSystem_Clear(RenderSystem *system) {
	Arena_Clear(system->objects);
}

void RenderSystem_Render(const RenderSystem *system, struct Game *game, float lerp) {
	RenderSystem_SetUpCameraView(system, &game->renderer);

	const RenderObject *obj;

	Arena_ForEach(obj, system->objects) {
		Renderer_BeginRenderingMode(
				&game->renderer,
				obj->type,
				lerp
				);

		Renderer_RenderObject(&game->renderer, obj);
	}
}

static mat4s Camera_GetView(const Camera *camera) {
	mat4s view = glms_mat4_identity();

	view = glms_rotate_x(view, -camera->rotations.x);
	view = glms_rotate_y(view, -camera->rotations.y);
	view = glms_rotate_z(view, -camera->rotations.z);

	view = glms_translate(view, glms_vec3_flipsign(camera->position));

	return view;
}

static void RenderSystem_SetUpCameraView(const RenderSystem *system, Renderer *renderer) {
	renderer->old_view3d = Camera_GetView(&system->old_camera);
	renderer->view3d = Camera_GetView(&system->camera);
}
