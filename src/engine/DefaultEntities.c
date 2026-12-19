#include "engine/Entity.h"
#include "engine/Game.h"
#include "engine/Physics.h"

#define BRUSH_UPDATE_MS 33

static bool BrushEntity_ShouldUpdate(Scene *scene, Entity *entity);

static bool BrushEntity_ShouldUpdate(Scene *scene, Entity *entity) {
	if(scene->tick < entity->next_think) return false;

	entity->next_think = scene->tick + BRUSH_UPDATE_MS;

	return true;
}

// ======== WORLDSPAWN ========

void Worldspawn_Create(Game *game, Entity *entity) {
	(void) game;

	entity->hitbox.type = HITBOX_MAP;

	entity->render_obj.type = RENDEROBJECT_MAP;
	entity->render_obj.map_model_id = 0;

	entity->hitbox.layer |= COLLISION_WORLD;
}

// ======== TRIGGER =========

static void Helper_TriggerEntityWithName(Scene *scene, StringArenaIndex name);

void Trigger_Create(Game *game, Entity *entity) {
	(void) game;

	entity->hitbox.type = HITBOX_MAP;
	entity->hitbox.mask = COLLISION_TRIGGERABLE;
	entity->render_obj.type = RENDEROBJECT_MAP;

	entity->trigger.state = TRIGGERSTATE_SEARCH;
}

void Trigger_Update(Scene *scene, Entity *entity, float dt) {
	(void) dt;
	if(!entity->target_string) return;

	switch(entity->trigger.state) {
		case TRIGGERSTATE_SEARCH:
			if(!BrushEntity_ShouldUpdate(scene, entity)) break;
			if(!Physics_TestCollisionEntity(scene, entity)) break;

			entity->next_think = scene->tick + entity->trigger.wait;
			entity->trigger.state = TRIGGERSTATE_WAIT;
			break;

		case TRIGGERSTATE_WAIT:
			if(scene->tick < entity->next_think) break;

			switch(entity->type) {
				case TRIGGER_ONCE:
					Entity_Kill(entity);
					// fallthrough
				case TRIGGER_MULTIPLE:
					entity->trigger.state = TRIGGERSTATE_RESET;
					entity->next_think = scene->tick + entity->trigger.delay;
					Helper_TriggerEntityWithName(scene, entity->target_string);
					break;

				case TRIGGER_COUNTER:
					entity->trigger.state = TRIGGERSTATE_RESET;
					entity->next_think = scene->tick + entity->trigger.delay;

					if(entity->trigger.counter <= 1) {
						Helper_TriggerEntityWithName(scene, entity->target_string);
						Entity_Kill(entity);
					} else {
						entity->trigger.counter--;
					}
					break;


				default:
					break;
			}
			break;

		case TRIGGERSTATE_RESET:
			if(!BrushEntity_ShouldUpdate(scene, entity)) break;
			if(Physics_TestCollisionEntity(scene, entity)) break;

			entity->trigger.state = TRIGGERSTATE_SEARCH;
			break;
	}
}

static void Helper_TriggerEntityWithName(Scene *scene, StringArenaIndex name) {
	if(!name) return;

	Entity *entity;

	Arena_ForEach(entity, scene->entities) {
		if(entity->name == name) {
			entity->triggered = true;
		}
	}
}

// ====== FUNC_* =======

void FuncDoor_Create(Game *game, Entity *entity) {
	(void) game;
	entity->hitbox.type = HITBOX_MAP;
	entity->render_obj.type = RENDEROBJECT_MAP;
	entity->hitbox.layer |= COLLISION_WORLD;

	entity->func.door.position_close = entity->position;
	entity->func.door.time = glms_vec3_norm(entity->func.door.movement) / entity->func.door.speed;
}

void FuncDoor_Update(Scene *scene, Entity *entity, float dt) {
	FuncDoorState new_state = entity->func.door.state;

	switch(entity->func.door.state) {
		case FUNCDOOR_CLOSE:
			if(entity->triggered) {
				new_state = FUNCDOOR_OPENING;
			}
			break;

		case FUNCDOOR_OPENING:
			entity->func.door.perc += dt / entity->func.door.time;

			if(entity->func.door.perc > 1.0f) {
				entity->func.door.perc = 1.0f;
				new_state = FUNCDOOR_OPEN;
			}
			break;

		case FUNCDOOR_OPEN:
			if(entity->triggered) {
				new_state = FUNCDOOR_CLOSING;
			}
			break;

		case FUNCDOOR_CLOSING:
			entity->func.door.perc -= dt / entity->func.door.time;

			if(entity->func.door.perc < 0.0f) {
				entity->func.door.perc = 0.0f;
				new_state = FUNCDOOR_CLOSE;
			}
			break;

		default:
			break;
	}

	entity->func.door.state = new_state;

	entity->position = glms_vec3_add(
			entity->func.door.position_close,
			glms_vec3_scale(entity->func.door.movement, entity->func.door.perc)
			);

	entity->render_obj.model_matrix = glms_translate_make(entity->position);

	entity->triggered = false;
}
