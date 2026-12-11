#ifndef RENDERSYSTEM_H
#define RENDERSYSTEM_H

#include "engine/Entity.h"
#include "config/EngineConfig.h"

struct Game;

typedef struct Camera {
	vec3s position;
	vec3s rotations;
} Camera;

typedef struct RenderSystem {
	Arena_Declare(RenderObject, objects, RENDERSYSTEM_MAX_OBJECTS);

	Camera camera, old_camera;
} RenderSystem;

void RenderSystem_AddObjects(RenderSystem *system, const EntityArena *entities);

void RenderSystem_Render(RenderSystem *system, struct Game *game);

#endif
