#ifndef RESOURCESGL_H
#define RESOURCESGL_H

#include "base/Global.h"
#include "base/Arena.h"
#include "config/EngineConfig.h"

#define ResourcesGL_GetAvail(resources, data) Arena_PushUnitialized((resources)->data)

typedef uint32_t ResModelId;
typedef uint32_t SpriteBatchId;

typedef struct Model {
	GLuint vao;
	GLuint vbo;
	GLuint texture;

	size_t total_vertices;
	size_t num_frames;

	Arena_Declare(uint32_t, frame_vertex_start, MODEL_MAX_FRAMES);
	Arena_Declare(uint32_t, frame_num_vertices, MODEL_MAX_FRAMES);
} Model;

typedef struct SpriteBatch {
	size_t cell_width, cell_height;
	float norm_cell_width, norm_cell_height;
	size_t num_cells_x;

	GLuint texture;
} SpriteBatch;

typedef struct ResourcesGL {
	Arena_Declare(GLuint, vaos, RESOURCES_MAX_VAOS);
	Arena_Declare(GLuint, bos, RESOURCES_MAX_BOS);
	Arena_Declare(GLuint, textures, RESOURCES_MAX_TEXTURES);
	Arena_Declare(GLuint, shaders, RESOURCES_MAX_SHADERS);

	Arena_Declare(Model, models, RESOURCES_MAX_MODELS);
	Arena_Declare(SpriteBatch, sprite_batches, RESOURCES_MAX_SPRITE_BATCHES);
} ResourcesGL;

bool ResourcesGL_Init(ResourcesGL *resources);

void * ResourcesGL_LoadImageFromFile(const char *filename, int *w, int *h, int channels);

void * ResourcesGL_LoadImageFromMem(const void *data, size_t size, int *w, int *h, int channels);

bool ResourcesGL_LoadTextureFromFile(GLuint texture, const char *filename);

bool ResourcesGL_LoadTextureFromMem(GLuint texture, const void *data, size_t size);

void ResourcesGL_SetTextureRGBData(GLuint texture, const void *data, size_t width, size_t height);

void ResourcesGL_SetTextureRGBAData(GLuint texture, const void *data, size_t width, size_t height);

void ResourcesGL_SetTextureModeNearest(GLuint texture);

void ResourcesGL_SetTextureModeLinear(GLuint texture);

GLuint ResourcesGL_CompileShaderProgram(ResourcesGL *resources, const char *vertex_src, const char *frag_src);

void ResourcesGL_Destroy(ResourcesGL *resources);

#endif
