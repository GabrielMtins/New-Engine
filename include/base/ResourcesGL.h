#ifndef RESOURCESGL_H
#define RESOURCESGL_H

#include "base/Global.h"
#include "base/Arena.h"
#include "config/EngineConfig.h"

typedef uint32_t ResModelId;

typedef struct Model {
	GLuint vao;
	GLuint vbo;
	GLuint texture;

	size_t num_vertices;
	size_t num_frames;
} Model;

typedef struct Texture2D {
	GLuint id;

	int width;
	int height;
} Texture2D;

typedef struct ResourcesGL {
	Arena_Declare(GLuint, vaos, RESOURCES_MAX_VAOS);
	Arena_Declare(GLuint, bos, RESOURCES_MAX_BOS);
	Arena_Declare(GLuint, textures, RESOURCES_MAX_TEXTURES);
	Arena_Declare(GLuint, shaders, RESOURCES_MAX_SHADERS);

	Arena_Declare(Model, models, RESOURCES_MAX_MODELS);
} ResourcesGL;

bool ResourcesGL_Init(ResourcesGL *resources);

GLuint ResourcesGL_GetAvailVAO(ResourcesGL *resources);

GLuint ResourcesGL_GetAvailBO(ResourcesGL *resources);

GLuint ResourcesGL_GetAvailTexture(ResourcesGL *resources);

ResModelId ResourcesGL_GetAvailModel(ResourcesGL *resources);

void * ResourcesGL_LoadImageFromFile(const char *filename, int *w, int *h, int channels);

bool ResourcesGL_LoadTextureFromFile(GLuint texture, const char *filename);

bool ResourcesGL_LoadTextureFromMem(GLuint texture, const void *data, size_t size);

void ResourcesGL_SetTextureRGBData(GLuint texture, const void *data, size_t width, size_t height);

void ResourcesGL_SetTextureRGBAData(GLuint texture, const void *data, size_t width, size_t height);

GLuint ResourcesGL_GetShaderProgram(ResourcesGL *resources, const char *vertex_src, const char *frag_src);

void ResourcesGL_Destroy(ResourcesGL *resources);

#endif
