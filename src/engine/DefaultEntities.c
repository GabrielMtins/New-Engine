#include "engine/DefaultEntities.h"
#include "engine/Game.h"

void Worldspawn_Create(Game *game, Entity *entity) {
	(void) game;

	entity->hitbox.type = HITBOX_MAP;
}
