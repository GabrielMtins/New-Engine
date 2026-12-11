#ifndef PHYSICS_H
#define PHYSICS_H

#include "base/Map.h"
#include "engine/Entity.h"
#include "engine/Scene.h"

void Physics_MoveEntities(const Map *map, EntityArena *entities, float dt);


#endif
