#ifndef MODEL_H
#define MODEL_H

#include "base/Global.h"
#include "base/ResourcesGL.h"

typedef struct Model {
	GLuint vao;
	GLuint vbo;
	GLuint texture;

	size_t num_vertices;
	size_t num_frames;
} Model;

bool Model_LoadFromMem(Model *model, ResourcesGL *resources, const char *data, size_t size);

void Model_DrawFrame(const Model *model, size_t frame);

#endif
