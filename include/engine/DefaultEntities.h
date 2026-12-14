#ifndef DEFAULT_ENTITIES_H
#define DEFAULT_ENTITIES_H

#include "config/EntityDef.h"

#define FOR_DEFAULT_ENTITY_TYPE(DO) \
	DO(ENTITY_WORLDSPAWN, Entity_NullStruct,    Worldspawn_Create, Entity_NullUpdate ) \
	DO(TRIGGER_ONCE,      TriggerBrush trigger, Trigger_Create,    TriggerOnce_Update) \
	DO(FUNC_DOOR,         FuncBrush func,       FuncDoor_Create,   FuncDoor_Update   ) \

#define FOR_DEFAULT_ENTITY_PARSE(DO) \
	DO("worldspawn",   ENTITY_WORLDSPAWN, DEFAULT_PARSING_TABLE) \
	DO("trigger_once", TRIGGER_ONCE,      DEFAULT_PARSING_TABLE) \
	DO("func_door",    FUNC_DOOR,      DEFAULT_PARSING_TABLE)

typedef struct TriggerBrush {
	float x;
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
