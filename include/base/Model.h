#ifndef MODEL_H
#define MODEL_H

#include "base/Global.h"
#include "base/ResourcesGL.h"

typedef struct Model {
	GLuint vao;
	GLuint vbo;
	GLuint texture;

	index_t num_vertices;
	index_t num_frames;
} Model;

bool Model_LoadFromMem(Model *model, ResourcesGL *resources, const char *data, size_t size);

void Model_BindTexture(const Model *model);

void Model_DrawFrame(const Model *model, index_t frame);

#endif
