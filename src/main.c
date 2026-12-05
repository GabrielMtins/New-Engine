#include <stdio.h>
#include <assert.h>

#include "engine/Game.h"

static Game game = {0};

int main(void) {
	assert(Game_Init(&game));

	Game_Run(&game);

	Game_Destroy(&game);

	return 0;
}
