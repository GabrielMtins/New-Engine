#ifndef CONTEXT_SDL_H
#define CONTEXT_SDL_H

#include "base/Global.h"
#include "base/ResourcesGL.h"

typedef struct ContextSDL {
	SDL_Window *window;
	SDL_GLContext gl;

	ResourcesGL resources;
} ContextSDL;

bool ContextSDL_Init(ContextSDL *ctx);

void ContextSDL_Destroy(ContextSDL *ctx);

#endif
