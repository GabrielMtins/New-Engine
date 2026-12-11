#include <stdio.h>
#include <assert.h>

#include "engine/Game.h"
#include "engine/Scene.h"

#include "base/StringArena.h"

// TODO: add render object functions directly to renderer.
// TODO: add frame interpolation to rendering.
// TODO: reform physics system to use a better approach

// TODO: add default entities (or at least skeletons for them), such as:
// worldspawn, trigger_once, func_door etc

static Game game = {0};

int main(void) {
	if(!Game_Init(&game)) {
		return 1;
	}

	Game_Run(&game);

	Game_Destroy(&game);

	return 0;
}
