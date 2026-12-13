#ifndef DEFAULT_ENTITIES_H
#define DEFAULT_ENTITIES_H

#include "config/EntityDef.h"

#define FOR_DEFAULT_ENTITY_TYPE(DO) \
	DO(ENTITY_WORLDSPAWN, Entity_NullStruct,    Worldspawn_Create, Entity_NullUpdate) \
	DO(TRIGGER_ONCE,      TriggerBrush trigger, Trigger_Create,    TriggerOnce_Update)

#define FOR_DEFAULT_ENTITY_PARSE(DO) \
	DO("worldspawn",   ENTITY_WORLDSPAWN, DEFAULT_PARSING_TABLE) \
	DO("trigger_once", TRIGGER_ONCE,      DEFAULT_PARSING_TABLE)

typedef struct TriggerBrush {
	float x;
} TriggerBrush;

typedef struct FuncBrush {
	float height;
} FuncBrush;

#endif
