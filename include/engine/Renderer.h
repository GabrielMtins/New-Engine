#ifndef RENDERER_H
#define RENDERER_H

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

	mat4s view;
	mat4s projection;
} Renderer;

bool Renderer_Init(Renderer *renderer, ResourcesGL *resources);

#endif
