#ifndef RENDERER_H
#define RENDERER_H

#include "base/ContextSDL.h"
#include "base/ResourcesGL.h"
#include "base/Model.h"
#include "base/Map.h"

#define ShaderCfg_GetUniform(cfg, data) \
	do { \
		(cfg)->data = glGetUniformLocation((cfg)->id, #data); \
		if((cfg)->data < 0) { \
			Log_Error("[Renderer] Failed to get uniform for: " #data " in shader program: %u\n", cfg->id); \
		} \
	} while(0)

typedef enum RenderObjectType {
	RENDEROBJECT_NONE = 0,
	RENDEROBJECT_MODEL,
	RENDEROBJECT_MAP,
	RENDEROBJECT_SPRITE2D,
} RenderObjectType;

typedef struct ModelRenderObject {
	ResModelId id;
	uint32_t frame;
	vec3s color;
} ModelRenderObject;

typedef struct RenderObject {
	RenderObjectType type;

	union {
		ModelRenderObject res_model;
		MapModelId map_model_id;
	};

	mat4s old_model_matrix;
	mat4s model_matrix;
} RenderObject;

typedef struct BaseShaderConfig {
	GLuint id;

	int u_old_model;
	int u_model;
	int u_old_view;
	int u_view;
	int u_projection;

	int u_lerp;

	int u_diffuse;
	int u_lightmap;

	int u_color;
} BaseShaderConfig;

typedef struct Renderer {
	BaseShaderConfig model_shader;
	BaseShaderConfig map_shader;

	mat4s old_view3d, view3d;
	mat4s projection3d;

	const ResourcesGL *resources;
	const Map *map;

	RenderObjectType mode;

	ivec2s dimensions;
} Renderer;

bool Renderer_Init(Renderer *renderer, ResourcesGL *resources, const Map *map);

void Renderer_RenderClear(Renderer *renderer);

void Renderer_BeginRenderingMode(Renderer *renderer, RenderObjectType mode, float lerp);

void Renderer_RenderObject(const Renderer *renderer, const RenderObject *object);

void Renderer_RenderPresent(ContextSDL *ctx);

#endif
