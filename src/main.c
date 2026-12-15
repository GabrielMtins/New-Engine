#include <stdio.h>

#include "engine/Game.h"

// TODO: add entities to query result on collision
// TODO: add a data structure to optimize search, collision and raytracing in worldspawn
// TODO: add sprites 3d/decals
// TODO: add 2d sprites

static Game game = {0};

int main(void) {
	printf("%zu\n", sizeof(Game) / 1024 / 1024);

	if(!Game_Init(&game)) {
		return 1;
	}

	Game_Run(&game);

	Game_Destroy(&game);

	return 0;
}
