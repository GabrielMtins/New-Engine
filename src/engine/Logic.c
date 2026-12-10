#include "engine/Logic.h"

void Logic_UpdateEntities(Game *game, float dt) {
	Entity *entity;

	Arena_ForEach(entity, game->scene.entities) {
		if(!Entity_IsValid(entity)) continue;

		Entity_Update(game, entity, dt);
	}
}
