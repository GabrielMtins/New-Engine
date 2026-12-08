#ifndef RENDERER_H
#define RENDERER_H

#include "base/ContextSDL.h"
#include "base/ResourcesGL.h"
#include "base/Model.h"
#include "base/Map.h"

typedef struct BaseShaderConfig {
	GLuint id;

	int u_model;
	int u_view;
	int u_projection;

	int u_diffuse;
	int u_lightmap;
} BaseShaderConfig;

typedef struct Renderer {
	BaseShaderConfig model_shader;
	BaseShaderConfig map_shader;

	mat4s view3d;
	mat4s projection3d;
} Renderer;

bool Renderer_Init(Renderer *renderer, ResourcesGL *resources);

void Renderer_RenderClear(void);

void Renderer_BeginModelRendering(Renderer *renderer);

void Renderer_RenderModel(Renderer *renderer, Model *model, index_t frame, mat4s model_matrix);

void Renderer_BeginMapRendering(Renderer *renderer, Map *map);

void Renderer_RenderMapModel(Renderer *renderer, Map *map, size_t model_index, mat4s model_matrix);

void Renderer_RenderPresent(ContextSDL *ctx);

#endif
