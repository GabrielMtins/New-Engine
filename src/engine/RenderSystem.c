#include "engine/RenderSystem.h"
#include "engine/Game.h"

static void RenderSystem_SetUpCameraView(const RenderSystem *system, Renderer *renderer);
static void RenderSystem_SetUpView(RenderObjectType type, Game *game);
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

void RenderSystem_Render(RenderSystem *system, struct Game *game) {
	RenderSystem_SetUpCameraView(system, &game->renderer);

	const RenderObject *obj, *past = NULL;

	Arena_ForEach(obj, system->objects) {
		if(past == NULL || obj->type != past->type) {
			RenderSystem_SetUpView(obj->type, game);
		}

		RenderSystem_RenderObject(obj, game);
	}

	system->old_camera = system->camera;

	Arena_Clear(system->objects);
}

static void RenderSystem_SetUpCameraView(const RenderSystem *system, Renderer *renderer) {
	mat4s view = glms_mat4_identity();

	view = glms_rotate_x(view, -system->camera.rotations.x);
	view = glms_rotate_y(view, -system->camera.rotations.y);
	view = glms_rotate_z(view, -system->camera.rotations.z);

	view = glms_translate(view, glms_vec3_flipsign(system->camera.position));

	renderer->view3d = view;
}

static void RenderSystem_SetUpView(RenderObjectType type, Game *game) {
	switch(type) {
		case RENDEROBJECT_MODEL:
			Renderer_BeginModelRendering(&game->renderer);
			break;

		case RENDEROBJECT_MAP:
			Renderer_BeginMapRendering(&game->renderer, &game->scene.map);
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
