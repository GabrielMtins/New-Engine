#ifndef RESOURCESGL_H
#define RESOURCESGL_H

#include "base/Global.h"
#include "EngineConfig.h"

typedef struct ResourcesGL {
	GLuint vaos[RESOURCES_MAX_VAOS];
	size_t num_vaos;

	GLuint vbos[RESOURCES_MAX_VBOS];
	size_t num_vbos;

	GLuint textures[RESOURCES_MAX_TEXTURES];
	size_t num_textures;

	GLuint shaders[RESOURCES_MAX_SHADERS];
	size_t num_shaders;
} ResourcesGL;

bool ResourcesGL_Init(ResourcesGL *resources);

GLuint ResourcesGL_GetAvailVAO(ResourcesGL *resources);

GLuint ResourcesGL_GetAvailVBO(ResourcesGL *resources);

GLuint ResourcesGL_GetAvailTexture(ResourcesGL *resources);

GLuint ResourcesGL_LoadTextureFromMem(ResourcesGL *resources, const char *data, size_t size);

GLuint ResourcesGL_GetShaderProgram(ResourcesGL *resources, const char *vertex_src, const char *frag_src);

void ResourcesGL_Destroy(ResourcesGL *resources);

#endif
