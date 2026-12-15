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

void RenderSystem_AddRenderObject(RenderSystem *system, const RenderObject *obj);

void RenderSystem_AddEntityObjects(RenderSystem *system, const EntityArena *entities);

void RenderSystem_Clear(RenderSystem *system);

void RenderSystem_Render(const RenderSystem *system, struct Game *game, float lerp);

#endif
