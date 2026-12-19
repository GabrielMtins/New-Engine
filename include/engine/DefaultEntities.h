#ifndef DEFAULT_ENTITIES_H
#define DEFAULT_ENTITIES_H

#include "config/EntityDef.h"
#include "base/Global.h"

// DEFAULT ENTITIES:
//
// DONE:
// - Worldspawn
// - trigger_once
// - func_door
//
// TODO:
// - trigger_multiple
// - trigger_counter
// - trigger_hurt

#define FOR_DEFAULT_ENTITY_TYPE(DO) \
	DO(ENTITY_WORLDSPAWN, Entity_NullStruct,    Worldspawn_Create, Entity_NullUpdate ) \
	DO(TRIGGER_ONCE,      TriggerBrush trigger, Trigger_Create,    Trigger_Update    ) \
	DO(TRIGGER_MULTIPLE,  Entity_NullStruct,    Trigger_Create,    Trigger_Update    ) \
	DO(TRIGGER_COUNTER,   Entity_NullStruct,    Trigger_Create,    Trigger_Update    ) \
	DO(FUNC_DOOR,         FuncBrush func,       FuncDoor_Create,   FuncDoor_Update   ) \

#define FUNCDOOR_PARSING_TABLE(DO) \
	DO("movement", func.door.movement, PARSE_VEC3 ) \
	DO("speed",    func.door.speed,    PARSE_FLOAT)

#define TRIGGER_PARSING_TABLE(DO) \
	DO("wait",    trigger.wait,    PARSE_INT) \
	DO("delay",   trigger.delay,   PARSE_INT) \
	DO("counter", trigger.counter, PARSE_INT)

#define FOR_DEFAULT_ENTITY_PARSE(DO) \
	DO("worldspawn",       ENTITY_WORLDSPAWN, DEFAULT_PARSING_TABLE ) \
	DO("trigger_once",     TRIGGER_ONCE,      TRIGGER_PARSING_TABLE ) \
	DO("trigger_multiple", TRIGGER_MULTIPLE,  TRIGGER_PARSING_TABLE ) \
	DO("trigger_counter",  TRIGGER_COUNTER,   TRIGGER_PARSING_TABLE ) \
	DO("func_door",        FUNC_DOOR,         FUNCDOOR_PARSING_TABLE)

typedef enum TriggerState {
	TRIGGERSTATE_SEARCH,
	TRIGGERSTATE_WAIT,
	TRIGGERSTATE_RESET,
} TriggerState;

typedef struct TriggerBrush {
	TriggerState state;

	Tick wait;
	Tick delay;

	size_t counter;
} TriggerBrush;

typedef enum FuncDoorState {
	FUNCDOOR_CLOSE,
	FUNCDOOR_OPENING,
	FUNCDOOR_OPEN,
	FUNCDOOR_CLOSING,
} FuncDoorState;

typedef struct FuncBrush {
	union {
		struct {
			FuncDoorState state;

			vec3s position_close;
			vec3s movement;
			float speed;
			Tick wait;

			float time;
			float perc;
		} door;
	};
} FuncBrush;

#endif
