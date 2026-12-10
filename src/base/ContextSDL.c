#include "base/ContextSDL.h"

bool ContextSDL_Init(ContextSDL *ctx) {
	if(!SDL_Init(SDL_INIT_VIDEO)) {
		Log_Error("[ContextSDL] Failed to initialize SDL: %s", SDL_GetError());
		return false;
	}

	Log_Print("[ContextSDL] Initialized SDL successfully!\n");

	ctx->width = 1200;
	ctx->height = 900;

	ctx->window = SDL_CreateWindow(
			WINDOW_NAME,
			ctx->width, ctx->height,
			SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
			);

	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetSwapInterval(1);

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

	glEnable(GL_DEPTH_TEST);
	glViewport(0, 0, ctx->width, ctx->height);

	SDL_SetWindowRelativeMouseMode(ctx->window, true);

	return true;
}

bool ContextSDL_PollEvents(ContextSDL *ctx) {
	bool running = true;
	SDL_Event event;

	ctx->mouse_motion = GLMS_VEC2_ZERO;

	while(SDL_PollEvent(&event)) {
		switch(event.type) {
			case SDL_EVENT_QUIT:
				running = false;
				break;

			case SDL_EVENT_WINDOW_RESIZED:
				ctx->width = event.window.data1;
				ctx->height = event.window.data2;
				break;

			case SDL_EVENT_MOUSE_MOTION:
				ctx->mouse_motion.x = event.motion.xrel / ctx->width;
				ctx->mouse_motion.y = event.motion.yrel / ctx->height;
				break;
		}
	}

	return running;
}

void ContextSDL_Destroy(ContextSDL *ctx) {
	SDL_GL_DestroyContext(ctx->gl);
	SDL_DestroyWindow(ctx->window);

	SDL_Quit();
}
