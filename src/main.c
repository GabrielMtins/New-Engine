#include <stdio.h>
#include <assert.h>

#include "engine/Game.h"

static Game game = {0};

int main(void) {
	assert(Game_Init(&game));

	printf("size: %zu KB\n", sizeof(game) / 1024);

	Game_Destroy(&game);

	return 0;
}
