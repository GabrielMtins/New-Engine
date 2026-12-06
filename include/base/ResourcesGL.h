#ifndef RESOURCESGL_H
#define RESOURCESGL_H

#include "base/Global.h"
#include "base/Arena.h"
#include "config/EngineConfig.h"

typedef struct ResourcesGL {
	Arena_Declare(GLuint, vaos, RESOURCES_MAX_VAOS);
	Arena_Declare(GLuint, vbos, RESOURCES_MAX_VBOS);
	Arena_Declare(GLuint, textures, RESOURCES_MAX_TEXTURES);
	Arena_Declare(GLuint, shaders, RESOURCES_MAX_SHADERS);
} ResourcesGL;

bool ResourcesGL_Init(ResourcesGL *resources);

GLuint ResourcesGL_GetAvailVAO(ResourcesGL *resources);

GLuint ResourcesGL_GetAvailVBO(ResourcesGL *resources);

GLuint ResourcesGL_GetAvailTexture(ResourcesGL *resources);

GLuint ResourcesGL_LoadTextureFromMem(ResourcesGL *resources, const void *data, size_t size);

GLuint ResourcesGL_GetShaderProgram(ResourcesGL *resources, const char *vertex_src, const char *frag_src);

void ResourcesGL_Destroy(ResourcesGL *resources);

#endif
