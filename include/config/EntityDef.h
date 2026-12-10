#ifndef ENTITY_DEF_H
#define ENTITY_DEF_H

#include <stdint.h>
#include <cglm/struct.h>

typedef struct EntityID {
	uint16_t index;
	uint16_t generation;
} EntityID;

#define FOR_ENTITY_TYPE(DO) \
	DO(ENTITY_PLAYER, Player player, Player_Create, Player_Update)

typedef union Player {
	vec3s view_rotations;
} Player;

#endif
