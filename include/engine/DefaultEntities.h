#ifndef DEFAULT_ENTITIES_H
#define DEFAULT_ENTITIES_H

#include "config/EntityDef.h"

#define FOR_DEFAULT_ENTITY_TYPE(DO) \
	DO(ENTITY_WORLDSPAWN, int worldspawn, Worldspawn_Create, Default_Update)

#define FOR_DEFAULT_ENTITY_PARSE(DO) \
	DO(ENTITY_WORLDSPAWN, "worldspawn", DEFAULT_PARSING_TABLE)

#endif
