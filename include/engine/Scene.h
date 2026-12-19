#ifndef SCENE_H
#define SCENE_H

#include "config/EngineConfig.h"
#include "base/Arena.h"
#include "engine/Entity.h"
#include "engine/RenderSystem.h"
#include "engine/InputSystem.h"
#include "engine/Decal.h"

#include "base/Map.h"

typedef struct SceneVars {
	vec3s gravity;
	float friction;
	float max_speed;
	float full_max_speed;
	float acceleration;
	float air_acceleration;

	struct {
		SpriteBatchId id;
		uint32_t cell;
		vec2s size;
	} bullet_decal;
} SceneVars;

typedef struct Scene {
	char map_filename[256]; // TODO

	EntityArena entities;

	struct {
		Decal data[SCENE_MAX_DECALS];
		size_t len;
		size_t next_pos;
	} decals;

	Arena_Declare(EntityId, new_entities, SCENE_MAX_ENTITIES);

	EntityId worldspawn_id;
	EntityId player_id;

	RenderSystem render_system;
	InputSystem input_system;

	SceneVars scene_vars;

	float physics_time;

	Tick tick;

	Map map;
} Scene;

typedef struct SceneRaytraceInfo {
	EntityId entity_id;
	vec3s intersection;
	size_t triangle_index_start;
} SceneRaytraceInfo;

bool Scene_LoadMap(struct Game *game, const char *filename);

void Scene_ConstructNewEntities(struct Game *game);

void Scene_Update(Scene *scene, float dt);

void Scene_Render(struct Game *game);

Entity * Scene_AddEntity(Scene *scene, EntityType type);

Entity * Scene_GetEntity(Scene *scene, EntityId id);

const char * Scene_GetString(const Scene *scene, StringArenaIndex id);

bool Scene_Raytrace(const Scene *scene, vec3s position, vec3s dir, uint32_t mask, SceneRaytraceInfo *info);

void Scene_AddDecalByRaytraceInfo(Scene *scene, SceneRaytraceInfo info);

bool Scene_ParseEntities(Scene *scene);

#endif
