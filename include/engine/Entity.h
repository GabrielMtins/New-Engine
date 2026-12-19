#ifndef ENTITY_H
#define ENTITY_H

#include "base/Global.h"
#include "base/Collision.h"
#include "base/StringArena.h"
#include "base/Renderer.h"
#include "base/ResourcesGL.h"
#include "base/Map.h"

#define Entity_NullStruct int : 0

typedef struct EntityId {
	uint16_t index;
	uint16_t generation;
} EntityId;

#include "config/EntityDef.h"
#include "engine/DefaultEntities.h"

typedef enum CollisionLayer {
	COLLISION_WORLD = 1 << 0,
	COLLISION_PLAYER = 1 << 1,
	COLLISION_TRIGGERABLE = 1 << 2,
} CollisionLayer;

typedef enum HitboxType {
	HITBOX_NONE = 0,
	HITBOX_AABB,
	HITBOX_MAP,
} HitboxType;

typedef enum EntityType {
	ENTITY_NONE = 0,
	#define EXPAND_AS_ENUM(type, ...) type,
	FOR_DEFAULT_ENTITY_TYPE(EXPAND_AS_ENUM)
	FOR_ENTITY_TYPE(EXPAND_AS_ENUM)
	#undef EXPAND_AS_ENUM
} EntityType;

typedef struct Hitbox {
	HitboxType type;

	union {
		MapModelId map_model_id;
		AABB aabb;
	};

	uint32_t layer;
	uint32_t mask;
} Hitbox;

struct Game;
struct Scene;

typedef struct Entity {
	EntityId id;
	EntityType type;

	StringArenaIndex name;
	StringArenaIndex target_string;

	Hitbox hitbox;
	RenderObject render_obj;

	vec3s position;
	vec3s velocity;

	Tick next_think;

	bool triggered;

	union {
		int none;
		#define EXPAND_AS_UNION(type, prop, ...) prop;
		FOR_DEFAULT_ENTITY_TYPE(EXPAND_AS_UNION)
		FOR_ENTITY_TYPE(EXPAND_AS_UNION)
		#undef EXPAND_AS_UNION
	};
} Entity;

Arena_DeclareArenaType(Entity, EntityArena, SCENE_MAX_ENTITIES);

#define EXPAND_AS_FUNC_DECLARATION(type, prop, create, update) \
	void create(struct Game *game, Entity *entity); \
	void update(struct Scene *scene, Entity *entity, float dt);
FOR_DEFAULT_ENTITY_TYPE(EXPAND_AS_FUNC_DECLARATION)
FOR_ENTITY_TYPE(EXPAND_AS_FUNC_DECLARATION)
#undef EXPAND_AS_FUNC_DECLARATION

bool Entity_IsValid(const Entity *entity);

void Entity_UpdateAABB(Entity *entity);

void Entity_Create(struct Game *game, Entity *entity);

void Entity_Update(struct Scene *scene, Entity *entity, float dt);

void Entity_Kill(Entity *entity);

bool Entity_IdEquals(EntityId id1, EntityId id2);

#endif
