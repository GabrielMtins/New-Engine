#ifndef MODEL_H
#define MODEL_H

#include "base/Global.h"
#include "base/ResourcesGL.h"

typedef struct ModelVertex {
	vec3s position;
	vec3s normal;
	vec2s uv;
} ModelVertex;

bool Model_Load(Model *model, ResourcesGL *resources, const char *filename);

#endif
