#include "engine/Scene.h"
#include "engine/Game.h"

static Entity * Scene_FindFreeEntity(Scene *scene);

bool Scene_LoadMap(Game *game, const char *filename) {
	Scene *scene = &game->scene;

	if(!Map_Load(&scene->map, filename)) {
		return false;
	}

	Scene_AddEntity(game, ENTITY_WORLDSPAWN);

	return true;
}

EntityID Scene_AddEntity(Game *game, EntityType type) {
	Entity *avail = Scene_FindFreeEntity(&game->scene);

	Entity_Create(game, avail, type);

	return avail->id;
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
		Arena_PushUnitialized(scene->entities);

		avail = &Arena_Back(scene->entities);
		avail->id.index = Arena_Size(scene->entities) - 1;
	}

	EntityID old_id = avail->id;

	memset(entity, 0, sizeof(Entity));

	entity->id = old_id;

	return avail;
}
