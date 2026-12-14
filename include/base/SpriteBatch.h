#ifndef SPRITE_BATCH_H
#define SPRITE_BATCH_H

#include "base/ResourcesGL.h"

bool SpriteBatch_Load(SpriteBatch *batch, ResourcesGL *resources, const char *filename, size_t cell_width, size_t cell_height);

mat3s SpriteBatch_GetUVTransform(const SpriteBatch *batch, size_t cell);

#endif
