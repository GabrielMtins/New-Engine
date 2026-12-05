#include "engine/Game.h"

bool Game_Init(Game *game) {
	if(!ContextSDL_Init(&game->ctx)) {
		return false;
	}

	if(!Renderer_Init(&game->renderer, &game->ctx.resources)) {
		return false;
	}

	return true;
}

void Game_Destroy(Game *game) {
	ContextSDL_Destroy(&game->ctx);
}
