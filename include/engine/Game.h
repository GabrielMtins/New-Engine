#ifndef GAME_H
#define GAME_H

#include "base/ContextSDL.h"
#include "base/Renderer.h"
#include "engine/Scene.h"

typedef struct Game {
	ContextSDL ctx;
	ResourcesGL resources;
	Renderer renderer;
	Scene scene;

	bool running;

	Tick old_tick;
} Game;

bool Game_Init(Game *game);

void Game_Loop(Game *game);

void Game_Run(Game *game);

void Game_Destroy(Game *game);

#endif
