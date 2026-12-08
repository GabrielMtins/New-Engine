#ifndef MODEL_H
#define MODEL_H

#include "base/Global.h"
#include "base/ResourcesGL.h"

bool Model_Load(Model *model, ResourcesGL *resources, const char *filename);

void Model_BindTexture(const Model *model);

void Model_DrawFrame(const Model *model, index_t frame);

#endif
