#include "engine/DefaultEntities.h"

void Worldspawn_Create(Game *game, Entity *entity) {
	(void) game;

	entity->hitbox.type = HITBOX_MAP;
	entity->hitbox.model_id = 0;
}
