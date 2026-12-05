#include "engine/Game.h"

static void Game_PollEvents(Game *game);

bool Game_Init(Game *game) {
	if(!ContextSDL_Init(&game->ctx)) {
		return false;
	}

	if(!Renderer_Init(&game->renderer, &game->ctx.resources)) {
		return false;
	}

	return true;
}

void Game_Loop(Game *game) {
	Game_PollEvents(game);

	Renderer_RenderClear();
	Renderer_RenderPresent(&game->ctx);
}

void Game_Run(Game *game) {
	while(!game->quit) {
		Game_Loop(game);
	}
}

void Game_Destroy(Game *game) {
	ContextSDL_Destroy(&game->ctx);
}

static void Game_PollEvents(Game *game) {
	SDL_Event event;

	while(SDL_PollEvent(&event)) {
		if(event.type == SDL_EVENT_QUIT) {
			game->quit = true;
		}
	}
}
