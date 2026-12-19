#ifndef DECAL_H
#define DECAL_H

#include "base/Renderer.h"
#include "engine/Entity.h"
#include <stdbool.h>

typedef struct Decal {
	RenderObject render_obj;
	EntityId parent;

	mat4s base_matrix;
} Decal;

Decal Decal_Create(Entity *parent, vec3s position, vec2s size, vec3s normal, SpriteBatchId id, uint32_t cell);

bool Decal_UpdatePosition(struct Scene *scene, Decal *decal);

#endif
