#ifndef ENTITY_DEF_H
#define ENTITY_DEF_H

#include <stdint.h>
#include <cglm/struct.h>

// ENTITY TABLE:
// id, union, create, update
#define FOR_ENTITY_TYPE(DO) \
	DO(ENTITY_PLAYER, Player player, Player_Create, Player_Update)

// PARSE TABLE:
// id, classname, parsing table
#define FOR_ENTITY_PARSE(DO) \
	DO("info_player_start", ENTITY_PLAYER, DEFAULT_PARSING_TABLE)

typedef union Player {
	vec3s view_rotations;
} Player;

enum InputId {
	INPUT_FORWARD,
	INPUT_BACK,
	INPUT_LEFT,
	INPUT_RIGHT,
	INPUT_FIRE,
};

#endif
