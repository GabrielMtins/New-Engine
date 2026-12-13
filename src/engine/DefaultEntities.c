#include "engine/Entity.h"
#include "engine/Game.h"
#include "engine/Physics.h"

#define TRIGGER_UPDATE_MS 33

// ======== WORLDSPAWN ========

void Worldspawn_Create(Game *game, Entity *entity) {
	(void) game;

	entity->hitbox.type = HITBOX_MAP;

	entity->render_obj.type = RENDEROBJECT_MAP;
	entity->render_obj.map_model_id = 0;
}

// ======== TRIGGER =========

static void Helper_TriggerEntityWithName(Scene *scene, StringArenaIndex name);

void Trigger_Create(Game *game, Entity *entity) {
	(void) game;

	entity->hitbox.type = HITBOX_MAP;
	entity->hitbox.mask = 1;
	entity->render_obj.type = RENDEROBJECT_MAP;
}

void TriggerOnce_Update(Scene *scene, Entity *entity, float dt) {
	(void) dt;

	if(scene->tick < entity->next_think) return;

	entity->next_think = scene->tick + TRIGGER_UPDATE_MS;

	if(!Physics_TestCollisionEntity(scene, entity)) {
		return;
	}

	printf("Hello, World!\n");
	entity->type = ENTITY_NONE;

	if(!entity->target_string) {
		return;
	}

	Helper_TriggerEntityWithName(scene, entity->target_string);
}

static void Helper_TriggerEntityWithName(Scene *scene, StringArenaIndex name) {
	Entity *entity;

	Arena_ForEach(entity, scene->entities) {
		if(entity->name == name) {
			entity->triggered = true;
		}
	}
}
