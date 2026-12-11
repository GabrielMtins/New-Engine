#ifndef SCENE_H
#define SCENE_H

#include "config/EngineConfig.h"
#include "base/Arena.h"
#include "engine/Entity.h"
#include "engine/RenderSystem.h"

#include "base/Map.h"

typedef uint64_t Tick;

typedef struct Scene {
	EntityArena entities;

	EntityID worldspawn_id;
	EntityID player_id;

	RenderSystem render_system;

	Map map;
} Scene;

bool Scene_LoadMap(struct Game *game, const char *filename);

void Scene_Update(struct Game *game, float dt);

void Scene_Render(struct Game *game);

/**
 * Adds an entity with a specified type (but it doesn't call its constructor).
 */
Entity * Scene_AddEntity(Scene *scene, EntityType type);

/**
 * Adds an entity with a specified type and call its constructor
 */
Entity * Scene_CreateEntity(struct Game *game, EntityType type);

Entity * Scene_GetEntity(Scene *scene, EntityID id);

const char * Scene_GetString(const Scene *scene, StringArenaIndex id);

bool Scene_ParseEntities(struct Game *game);

#endif
