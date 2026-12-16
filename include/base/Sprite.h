#ifndef SPRITE_H
#define SPRITE_H

#include "base/ResourcesGL.h"
#include <stdbool.h>

typedef struct SpriteModel {
	unsigned int vao;
	unsigned int vbo;
} SpriteModel;

void Sprite_InitModels(ResourcesGL *resources);

const SpriteModel * Sprite2D_GetModel(void);

const SpriteModel * Sprite3D_GetModel(void);

bool SpriteBatch_Load(SpriteBatch *batch, ResourcesGL *resources, const char *filename, size_t cell_width, size_t cell_height);

mat3s SpriteBatch_GetUVMatrix(const SpriteBatch *batch, size_t cell);

mat3s Sprite2D_GetPositionMatrix(const SpriteBatch *batch, vec2s position);

mat4s Sprite3D_GetPositionMatrix(const SpriteBatch *batch, vec3s position, float height);

#endif
