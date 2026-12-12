#include "engine/RenderSystem.h"
#include "engine/Game.h"

static mat4s Camera_GetView(const Camera *camera);
static void RenderSystem_SetUpCameraView(const RenderSystem *system, Renderer *renderer);
static void RenderSystem_SetUpView(RenderObjectType type, Game *game, float lerp);
static void RenderSystem_RenderObject(const RenderObject *obj, Game *game);

int RenderObject_Compare(const void *a, const void *b) {
	const RenderObject *o1 = a;
	const RenderObject *o2 = b;

	return (int) o1->type - (int) o2->type;
}

void RenderSystem_AddObject(RenderSystem *system, const RenderObject *obj) {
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

void RenderSystem_Render(RenderSystem *system, struct Game *game, float lerp) {
	RenderSystem_SetUpCameraView(system, &game->renderer);

	const RenderObject *obj, *past = NULL;

	Arena_ForEach(obj, system->objects) {
		if(past == NULL || obj->type != past->type) {
			RenderSystem_SetUpView(obj->type, game, lerp);
		}

		RenderSystem_RenderObject(obj, game);
	}

	Arena_Clear(system->objects);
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

static void RenderSystem_SetUpView(RenderObjectType type, Game *game, float lerp) {
	switch(type) {
		case RENDEROBJECT_MODEL:
			Renderer_BeginModelRendering(&game->renderer);
			break;

		case RENDEROBJECT_MAP:
			Renderer_BeginMapRendering(&game->renderer, &game->scene.map, lerp);
			break;

		default:
			break;
	}
}

static void RenderSystem_RenderObject(const RenderObject *obj, Game *game) {
	Renderer *renderer = &game->renderer;
	const Map *map = &game->scene.map;

	switch(obj->type) {
		case RENDEROBJECT_MODEL:
			break;

		case RENDEROBJECT_MAP:
			Renderer_RenderMapModel(renderer, map, obj->map_model_id, obj->model_matrix);
			break;

		default:
			break;
	}
}
