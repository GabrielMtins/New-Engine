#include "engine/Scene.h"
#include "engine/Game.h"

static Entity * Scene_FindFreeEntity(Scene *scene);

bool Scene_LoadMap(Game *game, const char *filename) {
	Scene *scene = &game->scene;

	if(!Map_Load(&scene->map, filename)) {
		return false;
	}

	Scene_ParseEntities(game);

	return true;
}

Entity * Scene_AddEntity(Game *game, EntityType type) {
	Entity *avail = Scene_FindFreeEntity(&game->scene);

	Entity_Create(game, avail, type);

	return avail;
}

Entity * Scene_GetEntity(Scene *scene, EntityID id) {
	if(id.index >= Arena_MaxSize(scene->entities)) return NULL;

	Entity *entity = &Arena_Get(scene->entities, id.index);

	if(entity->id.generation != id.generation) return NULL;

	return entity;
}

const char * Scene_GetString(const Scene *scene, StringArenaIndex id) {
	return StringArena_Get(&scene->map.string_arena, id);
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
