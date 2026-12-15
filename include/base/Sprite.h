#ifndef SPRITE_H
#define SPRITE_H

#include "base/ResourcesGL.h"
#include <stdbool.h>

typedef struct SpriteModel {
	unsigned int vao;
	unsigned int vbo;
} SpriteModel;

void Sprite_InitModels(ResourcesGL *resources);

const SpriteModel * Sprite_GetModel2D(void);

bool SpriteBatch_Load(SpriteBatch *batch, ResourcesGL *resources, const char *filename, size_t cell_width, size_t cell_height);

mat3s SpriteBatch_GetUVMatrix(const SpriteBatch *batch, size_t cell);

mat3s SpriteBatch_GetPositionMatrix(const SpriteBatch *batch, vec2s position);

#endif
