#ifndef SCENE_H
#define SCENE_H

#include "config/EngineConfig.h"
#include "base/Arena.h"
#include "engine/Entity.h"
#include "engine/RenderSystem.h"
#include "engine/InputSystem.h"

#include "base/Map.h"

typedef uint64_t Tick;

typedef struct Scene {
	EntityArena entities;

	Arena_Declare(EntityId, new_entities, SCENE_MAX_ENTITIES);

	EntityId worldspawn_id;
	EntityId player_id;

	RenderSystem render_system;
	InputSystem input_system;

	Map map;
} Scene;

bool Scene_LoadMap(struct Game *game, const char *filename);

void Scene_ConstructNewEntities(struct Game *game);

void Scene_Update(Scene *scene, float dt);

void Scene_Render(struct Game *game);

/**
 * Adds an entity with a specified type (but it doesn't call its constructor).
 */
Entity * Scene_AddEntity(Scene *scene, EntityType type);

Entity * Scene_GetEntity(Scene *scene, EntityId id);

const char * Scene_GetString(const Scene *scene, StringArenaIndex id);

bool Scene_ParseEntities(Scene *scene);

#endif
