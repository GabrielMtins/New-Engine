#ifndef RENDERER2D_H
#define RENDERER2D_H

#include "config/EngineConfig.h"
#include "base/Global.h"
#include "base/Arena.h"

typedef struct Renderer2DVertex {
	vec2s pos;
	vec2s uv;
	vec3s color;
} Renderer2DVertex;

typedef struct Renderer2D {
	Arena_Declare(Renderer2DVertex, vertices, RENDERER2D_MAX_VERTICES);

	unsigned int vao;
	unsigned int vbo;
} Renderer2D;

#endif
