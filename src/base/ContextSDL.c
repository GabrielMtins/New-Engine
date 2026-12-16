#include "base/ContextSDL.h"

bool ContextSDL_Init(ContextSDL *ctx) {
	if(!SDL_Init(SDL_INIT_VIDEO)) {
		Log_Error("[ContextSDL] Failed to initialize SDL: %s", SDL_GetError());
		return false;
	}

	Log_Print("[ContextSDL] Initialized SDL successfully!\n");

	ctx->dimensions.x = 1200;
	ctx->dimensions.y = 900;

	ctx->window = SDL_CreateWindow(
			WINDOW_NAME,
			ctx->dimensions.x, ctx->dimensions.y,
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
	glViewport(0, 0, ctx->dimensions.x, ctx->dimensions.y);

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
				ctx->dimensions.x = event.window.data1;
				ctx->dimensions.y = event.window.data2;
				break;

			case SDL_EVENT_MOUSE_MOTION:
				ctx->mouse_motion.x = event.motion.xrel;
				ctx->mouse_motion.y = event.motion.yrel;

				ctx->mouse_motion = glms_vec2_divs(
						ctx->mouse_motion,
						ctx->dimensions.y < ctx->dimensions.x
						? ctx->dimensions.y : ctx->dimensions.x
						);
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
