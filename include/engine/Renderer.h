#ifndef RENDERER_H
#define RENDERER_H

#include "base/ContextSDL.h"
#include "base/ResourcesGL.h"
#include "base/Model.h"

typedef struct BaseShaderConfig {
	GLuint id;

	GLuint u_model;
	GLuint u_view;
	GLuint u_projection;

	GLuint u_diffuse;
} BaseShaderConfig;

typedef struct Renderer {
	Arena_Declare(Model, models, RENDERER_MAX_MODELS);

	BaseShaderConfig model_shader;

	mat4s view3d;
	mat4s projection3d;
} Renderer;

bool Renderer_Init(Renderer *renderer, ResourcesGL *resources);

void Renderer_RenderClear(void);

void Renderer_BeginModelRendering(Renderer *renderer);

void Renderer_RenderModel(Renderer *renderer, Model *model, index_t frame, mat4s model_matrix);

void Renderer_RenderPresent(ContextSDL *ctx);

#endif
