#include "engine/Scene.h"
#include "engine/Game.h"
#include "engine/Physics.h"
#include "engine/Logic.h"

static Entity * Scene_FindFreeEntity(Scene *scene);

bool Scene_LoadMap(Game *game, const char *filename) {
	Scene *scene = &game->scene;

	if(!Map_Load(&scene->map, filename)) {
		return false;
	}

	Scene_ParseEntities(game);

	return true;
}

void Scene_Update(Game *game, float dt) {
	Scene *scene = &game->scene;

	Logic_UpdateEntities(game, dt);
	Physics_MoveEntities(&scene->map, &scene->entities, dt);
	RenderSystem_AddObjects(&game->scene.render_system, &game->scene.entities);
}

void Scene_Render(struct Game *game) {
	RenderSystem_Render(&game->scene.render_system, game);
}

Entity * Scene_AddEntity(Scene *scene, EntityType type) {
	Entity *avail = Scene_FindFreeEntity(scene);

	return avail;
}

Entity * Scene_CreateEntity(Game *game, EntityType type) {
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
	entity->id.generation++;

	return avail;
}
