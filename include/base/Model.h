#ifndef MODEL_H
#define MODEL_H

#include "base/Global.h"
#include "base/ResourcesGL.h"

typedef struct ModelVertex {
	vec3s position;
	vec3s normal;
	vec2s uv;
} ModelVertex;

typedef struct Model {
	GLuint vao;
	GLuint vbo;
	GLuint texture;

	/**
	 * owned, size : num_vertices * num_animations
	 */
	ModelVertex *vertices;

	size_t num_vertices;
	size_t num_frames;
} Model;

bool Model_LoadFromMem(Model *model, ResourcesGL *resources, const char *data, size_t size);

void Model_DrawFrame(Model *model, size_t frame);

void Model_Destroy(Model *model);

#endif
