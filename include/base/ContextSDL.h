#ifndef CONTEXT_SDL_H
#define CONTEXT_SDL_H

#include "base/Global.h"
#include "base/ResourcesGL.h"

typedef struct ContextSDL {
	SDL_Window *window;
	SDL_GLContext gl;

	ivec2s dimensions;

	vec2s mouse_motion;
} ContextSDL;

bool ContextSDL_Init(ContextSDL *ctx);

void ContextSDL_Destroy(ContextSDL *ctx);

bool ContextSDL_PollEvents(ContextSDL *ctx);

#endif
