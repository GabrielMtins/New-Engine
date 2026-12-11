#ifndef ENTITY_DEF_H
#define ENTITY_DEF_H

#include <stdint.h>
#include <cglm/struct.h>

typedef struct EntityID {
	uint16_t index;
	uint16_t generation;
} EntityID;

// ENTITY TABLE:
// id, union, create, update
#define FOR_ENTITY_TYPE(DO) \
	DO(ENTITY_PLAYER, Player player, Player_Create, Player_Update)

#define DEFAULT_PARSING_TABLE(DO) 

// PARSE TABLE:
// id, classname, parsing table
#define FOR_ENTITY_PARSE(DO) \
	DO(ENTITY_PLAYER, "info_player_start", DEFAULT_PARSING_TABLE)

typedef union Player {
	vec3s view_rotations;
} Player;

#endif
