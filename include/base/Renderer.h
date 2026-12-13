#ifndef RENDERER_H
#define RENDERER_H

#include "base/ContextSDL.h"
#include "base/ResourcesGL.h"
#include "base/Model.h"
#include "base/Map.h"

typedef enum RenderObjectType {
	RENDEROBJECT_NONE = 0,
	RENDEROBJECT_MODEL,
	RENDEROBJECT_MAP,
	RENDEROBJECT_SPRITE2D,
} RenderObjectType;

typedef struct RenderObject {
	RenderObjectType type;

	union {
		ResModelId res_model_id;
		MapModelId map_model_id;
	};

	mat4s old_model_matrix;
	mat4s model_matrix;
} RenderObject;

typedef struct BaseShaderConfig {
	GLuint id;

	int u_model;
	int u_old_view;
	int u_view;
	int u_projection;

	int u_lerp;

	int u_diffuse;
	int u_lightmap;
} BaseShaderConfig;

typedef struct Renderer {
	BaseShaderConfig model_shader;
	BaseShaderConfig map_shader;

	mat4s old_view3d, view3d;
	mat4s projection3d;
} Renderer;

bool Renderer_Init(Renderer *renderer, ResourcesGL *resources);

void Renderer_RenderClear(void);

void Renderer_BeginModelRendering(Renderer *renderer);

void Renderer_RenderModel(Renderer *renderer, Model *model, index_t frame, mat4s model_matrix);

void Renderer_BeginMapRendering(Renderer *renderer, Map *map, float lerp);

void Renderer_RenderMapModel(Renderer *renderer, const Map *map, size_t model_index, mat4s model_matrix);

void Renderer_RenderPresent(ContextSDL *ctx);

#endif
