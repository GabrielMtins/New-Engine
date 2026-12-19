#include "engine/Scene.h"
#include "engine/Game.h"
#include "engine/Physics.h"
#include "base/Raytrace.h"
#include "engine/Decal.h"

static void Scene_SetDefaultVars(Scene *scene);
static Entity * Scene_FindFreeEntity(Scene *scene);

bool Scene_LoadMap(Game *game, const char *filename) {
	Scene *scene = &game->scene;

	if(!Map_Load(&scene->map, filename)) {
		return false;
	}

	Arena_Clear(scene->entities);
	Arena_Clear(scene->new_entities);

	Scene_SetDefaultVars(scene);

	Scene_ParseEntities(scene);

	return true;
}

void Scene_ConstructNewEntities(struct Game *game) {
	EntityId *id;

	Arena_ForEach(id, game->scene.new_entities) {
		Entity *entity = Scene_GetEntity(&game->scene, *id);

		if(entity == NULL) continue;

		Entity_Create(game, entity);
	}

	Arena_Clear(game->scene.new_entities);
}

void Scene_Update(Scene *scene, float dt) {
	bool add_entities_to_render = false;

	scene->physics_time += dt;

	while(scene->physics_time >= PHYSICS_DELTA_TIME) {
		InputSystem_UpdateState(&scene->input_system);
		RenderSystem_Clear(&scene->render_system);

		scene->render_system.old_camera = scene->render_system.camera;

		Entity *entity;

		Arena_ForEach(entity, scene->entities) {
			Entity_Update(scene, entity, PHYSICS_DELTA_TIME);
		}

		Physics_MoveEntities(scene, PHYSICS_DELTA_TIME);

		Decal *decal;
	
		Arena_ForEach(decal, scene->decals) {
			Decal_UpdatePosition(scene, decal);
		}

		scene->physics_time -= PHYSICS_DELTA_TIME;
		scene->tick += 1000 / PHYSICS_TICK_RATE;

		add_entities_to_render = true;
	}

	if(add_entities_to_render) {
		Decal *decal;

		Arena_ForEach(decal, scene->decals) {
			if(!Scene_GetEntity(scene, decal->parent)) continue;
			RenderSystem_AddRenderObject(&scene->render_system, &decal->render_obj);
		}

		RenderSystem_AddEntityObjects(&scene->render_system, &scene->entities);
	}
}

void Scene_Render(struct Game *game) {
	RenderSystem_Render(&game->scene.render_system, game, game->scene.physics_time / PHYSICS_DELTA_TIME);
}

Entity * Scene_AddEntity(Scene *scene, EntityType type) {
	Entity *avail = Scene_FindFreeEntity(scene);

	avail->id.generation++;
	avail->type = type;

	Arena_Push(scene->new_entities, avail->id);

	return avail;
}

Entity * Scene_GetEntity(Scene *scene, EntityId id) {
	if(id.index >= Arena_MaxSize(scene->entities)) return NULL;

	Entity *entity = &Arena_Get(scene->entities, id.index);

	if(!Entity_IsValid(entity)) return NULL;
	if(entity->id.generation != id.generation) return NULL;

	return entity;
}

const char * Scene_GetString(const Scene *scene, StringArenaIndex id) {
	return StringArena_Get(&scene->map.string_arena, id);
}

bool Scene_Raytrace(const Scene *scene, vec3s origin, vec3s dir, uint32_t mask, SceneRaytraceInfo *info) {
	assert(info);

	bool found = false;
	float u;
	const Entity *entity;

	Arena_ForEach(entity, scene->entities) {
		if(!Entity_IsValid(entity)) continue;
		if(!(mask & entity->hitbox.layer)) continue;

		SceneRaytraceInfo new_info = {
			.entity_id = entity->id,
		};

		bool new_found = false;
		float new_u;

		switch(entity->hitbox.type) {
			case HITBOX_AABB:
				new_found = Raytrace_AABB(&entity->hitbox.aabb, origin, dir, &new_u);
				break;

			case HITBOX_MAP:
				new_found = Raytrace_MapModel(
						&scene->map,
						entity->hitbox.map_model_id,
						glms_vec3_sub(origin, entity->position),
						dir,
						&new_u,
						&new_info.triangle_index_start
						);
				break;

			default:
				break;
		}

		if(!new_found) continue;

		if(!found || new_u < u) {
			found = true;
			*info = new_info;
			u = new_u;
		} 
	}

	if(found) {
		info->intersection = glms_vec3_add(origin, glms_vec3_scale(dir, u * 0.99f));
	}

	return found;
}

void Scene_AddDecalByRaytraceInfo(Scene *scene, SceneRaytraceInfo info) {
	Entity *parent = Scene_GetEntity(scene, info.entity_id);

	if(parent == NULL) return;
	if(parent->hitbox.type != HITBOX_MAP) return;

	Decal decal = Decal_Create(
			parent,
			info.intersection,
			scene->scene_vars.bullet_decal.size,
			Map_GetMapVertexForIndex(&scene->map, info.triangle_index_start).normal,
			scene->scene_vars.bullet_decal.id,
			scene->scene_vars.bullet_decal.cell
			);

	decal.render_obj.sprite3d.color = Map_GetLightmapColorForPoint(
			&scene->map,
			glms_vec3_sub(info.intersection, parent->position),
			info.triangle_index_start
			);

	scene->decals.data[(scene->decals.next_pos++) % Arena_MaxSize(scene->decals)] = decal;

	if(scene->decals.len < Arena_MaxSize(scene->decals)) {
		scene->decals.len++;
	}
}

static void Scene_SetDefaultVars(Scene *scene) {
	scene->scene_vars = (SceneVars) {
		.max_speed = 4.0f,
		.full_max_speed = 6.0f,
		.air_acceleration = 10.0f,
		.acceleration = 200.0f,
		.friction = 20,
		.gravity = {{0.0f, -12.0f, 0.0f}},
		.bullet_decal.size = {{0.1f, 0.1f}},
	};
}

static Entity * Scene_FindFreeEntity(Scene *scene) {
	assert(!Arena_IsFull(scene->entities));

	Entity *avail = NULL;
	Entity *entity;

	Arena_ForEach(entity, scene->entities) {
		if(!Entity_IsValid(entity)) {
			avail = entity;
		}
	}

	if(!avail) {
		avail = &Arena_PushUnitialized(scene->entities);
		avail->id.index = Arena_Size(scene->entities) - 1;
	}

	EntityId old_id = avail->id;

	memset(entity, 0, sizeof(Entity));

	entity->id = old_id;

	return avail;
}
