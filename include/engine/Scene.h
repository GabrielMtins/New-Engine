#ifndef SCENE_H
#define SCENE_H

#include "config/EngineConfig.h"
#include "base/Arena.h"
#include "engine/Entity.h"

#include "base/Map.h"

typedef uint64_t Tick;

typedef struct Scene {
	Arena_Declare(Entity, entities, SCENE_MAX_ENTITIES);

	EntityID worldspawn_id;
	EntityID player_id;

	Map map;
} Scene;

EntityID Scene_AddEntity(struct Game *game, EntityType type);

#endif
