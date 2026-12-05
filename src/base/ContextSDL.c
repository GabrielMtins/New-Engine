#include "base/ContextSDL.h"

bool ContextSDL_Init(ContextSDL *ctx) {
	if(!SDL_Init(SDL_INIT_VIDEO)) {
		Log_Error("[ContextSDL] Failed to initialize SDL: %s", SDL_GetError());
		return false;
	}

	Log_Print("[ContextSDL] Initialized SDL successfully!\n");

	ctx->window = SDL_CreateWindow(
			WINDOW_NAME,
			800, 600,
			SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
			);

	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

	if(!ctx->window) {
		Log_Error("[ContextSDL] Failed to create window: %s", SDL_GetError());
		return false;
	}

	Log_Print("[ContextSDL] Created SDL Window.\n");

	ctx->gl = SDL_GL_CreateContext(ctx->window);

	if(!ctx->gl) {
		Log_Error("[ContextSDL] Failed to create gl context %s", SDL_GetError());
		return false;
	}

	Log_Print("[ContextSDL] Created GL Context.\n");

	if(!gladLoadGLLoader((GLADloadproc) SDL_GL_GetProcAddress)) {
		Log_Error("[ContextSDL] Failed to load OpenGL functions.\n");
		return false;
	}

	Log_Print("[ContextSDL] Loaded OpenGL functions.\n");

	assert(ResourcesGL_Init(&ctx->resources));

	glEnable(GL_DEPTH_TEST);

	return true;
}

void ContextSDL_Destroy(ContextSDL *ctx) {
	ResourcesGL_Destroy(&ctx->resources);
	SDL_GL_DestroyContext(ctx->gl);
	SDL_DestroyWindow(ctx->window);

	SDL_Quit();
}
