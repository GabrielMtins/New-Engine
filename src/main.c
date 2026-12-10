#include <stdio.h>
#include <assert.h>

#include "engine/Game.h"

static Game game = {0};

int main(void) {
	if(!Game_Init(&game)) {
		return 1;
	}

	Game_Run(&game);

	Game_Destroy(&game);

	return 0;
}
