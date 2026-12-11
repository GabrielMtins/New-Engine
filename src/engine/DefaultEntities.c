#include "engine/Entity.h"
#include "engine/Game.h"

void Worldspawn_Create(Game *game, Entity *entity) {
	(void) game;

	entity->hitbox.type = HITBOX_MAP;

	entity->render_obj.type = RENDEROBJECT_MAP;
	entity->render_obj.map_model_id = 0;
}
