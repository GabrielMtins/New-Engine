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

typedef enum AABBType {
	HITBOX_NONE = 0,
	HITBOX_AABB,
	HITBOX_MAP,
} AABBType;

typedef enum EntityType {
	ENTITY_NONE = 0,
	#define EXPAND_AS_ENUM(type, ...) type,
	FOR_DEFAULT_ENTITY_TYPE(EXPAND_AS_ENUM)
	FOR_ENTITY_TYPE(EXPAND_AS_ENUM)
	#undef EXPAND_AS_ENUM
} EntityType;

struct Game;
struct Scene;

typedef struct Entity {
	EntityId id;
	EntityType type;

	StringArenaIndex name;
	StringArenaIndex target_string;

	struct {
		AABBType type;

		union {
			MapModelId model_id;
			AABB aabb;
		};

		uint32_t layer;
		uint32_t mask;
	} hitbox;

	RenderObject render_obj;

	vec3s position;
	vec3s velocity;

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

#endif
