#include <stdio.h>
#include <assert.h>

#include "engine/Game.h"

// TODO
// - add map loader
// - 2d rendering (something like sdl_renderer but simpler)

int main(void) {
	Game *game = calloc(1, sizeof(Game));

	if(!Game_Init(game)) {
		return 1;
	}

	Game_Run(game);

	Game_Destroy(game);

	return 0;
}
