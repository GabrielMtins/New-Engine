#ifndef GAME_H
#define GAME_H

#include "base/ContextSDL.h"
#include "engine/Renderer.h"

typedef struct Game {
	ContextSDL ctx;
	Renderer renderer;

	bool quit;
} Game;

bool Game_Init(Game *game);

void Game_Loop(Game *game);

void Game_Run(Game *game);

void Game_Destroy(Game *game);

#endif
