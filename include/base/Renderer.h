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
	RENDEROBJECT_MAP,
	RENDEROBJECT_MODEL,
	RENDEROBJECT_SPRITE2D,
} RenderObjectType;

typedef struct ModelRenderObject {
	ResModelId id;
	uint32_t frame;
	vec3s color;
} ModelRenderObject;

typedef struct Sprite2DRenderObject {
	SpriteBatchId id;
	uint32_t cell;

	vec2s position;
	vec2s old_position;
} Sprite2DRenderObject;

typedef struct RenderObject {
	RenderObjectType type;

	union {
		ModelRenderObject res_model;
		Sprite2DRenderObject sprite2d;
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

typedef struct Sprite2DShaderConfig {
	GLuint id;

	int u_model;
	int u_old_model;
	int u_projection;

	int u_uv_transform;

	int u_lerp;

	int u_diffuse;
} Sprite2DShaderConfig;

typedef struct Renderer {
	BaseShaderConfig model_shader;
	BaseShaderConfig map_shader;
	Sprite2DShaderConfig sprite2d_shader;

	mat4s old_view3d, view3d;
	mat4s projection3d;
	mat4s projection2d;

	const ResourcesGL *resources;
	const Map *map;

	RenderObjectType mode;

	ivec2s dimensions;

	struct {
		ivec2s logical_size; // for 2d projection.
		float fov_y; // in radians, for 3d projection
	} projection_cfg;
} Renderer;

bool Renderer_Init(Renderer *renderer, ResourcesGL *resources, const Map *map);

void Renderer_RenderClear(Renderer *renderer, ivec2s dimensions);

void Renderer_BeginRenderingMode(Renderer *renderer, RenderObjectType mode, float lerp);

void Renderer_RenderObject(const Renderer *renderer, const RenderObject *object);

void Renderer_RenderPresent(ContextSDL *ctx);

#endif
