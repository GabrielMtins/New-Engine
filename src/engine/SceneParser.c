#include "engine/Scene.h"
#include "engine/Game.h"

#define EXPAND_AS_STRING(id, ...) #id,
static const char *str_type_names[] = {
	"None",
	FOR_ENTITY_TYPE(EXPAND_AS_STRING)
	FOR_DEFAULT_ENTITY_TYPE(EXPAND_AS_STRING)
};
#undef EXPAND_AS_STRING

static void Parser_ParseEntity(Game *game, const Map *map, const MapEntityDef *def);
static void Parser_ParseDefaultValues(Entity *entity, const Map *map, const MapEntityDef *def);
static EntityType Parser_GetEntityType(const Map *map, const MapEntityDef *def);
static bool Parser_GetEntityValueVec3(const Map *map, const MapEntityDef *entity, const char *key, vec3s *out);
static const char * Parser_GetEntityValueStr(const Map *map, const MapEntityDef *entity, const char *key);
static bool Parser_GetEntityValue(const Map *map, const MapEntityDef *entity, const char *key, StringArenaIndex *out);

bool Scene_ParseEntities(Game *game) {
	Scene *scene = &game->scene;

	const MapEntityDef *def;

	Arena_ForEach(def, scene->map.entities) {
		Parser_ParseEntity(game, &scene->map, def);
	}

	return true;
}

static void Parser_ParseEntity(Game *game, const Map *map, const MapEntityDef *def) {
	EntityType type = Parser_GetEntityType(map, def);

	if(type == ENTITY_NONE) return;

	Entity *entity = Scene_AddEntity(game, type);

	Parser_ParseDefaultValues(entity, map, def);

	switch(type) {
		default:
			Log_Warning("[Scene] Parsing implementation was not made to this type: %s\n", str_type_names[type]);
			break;
	}
}

static void Parser_ParseDefaultValues(Entity *entity, const Map *map, const MapEntityDef *def) {
	Parser_GetEntityValueVec3(map, def, "origin", &entity->position);
}

static EntityType Parser_GetEntityType(const Map *map, const MapEntityDef *def) {
	const char *classname = Parser_GetEntityValueStr(map, def, "classname");

	if(classname == NULL) {
		Log_Error("[Scene] Entity does not have a classname.");
		return ENTITY_NONE;
	}

	#define EXPAND_AS_IF_RETURN(id, klassname, ...) if(strcmp(classname, klassname) == 0) return id;
	FOR_ENTITY_PARSE(EXPAND_AS_IF_RETURN)
	FOR_DEFAULT_ENTITY_PARSE(EXPAND_AS_IF_RETURN)
	#undef EXPAND_AS_IF_RETURN

	Log_Error("[Scene] Couldn't find a entity with classname: %s\n", classname);

	return ENTITY_NONE;
}

static bool Parser_GetEntityValueVec3(const Map *map, const MapEntityDef *entity, const char *key, vec3s *out) {
	const char *str = Parser_GetEntityValueStr(map, entity, key);

	if(!str) return false;

	vec3s point;

	int res = sscanf(
			str,
			"%f %f %f",
			&point.x, &point.y, &point.z
		  );

	if(res != 3) return false;

	*out = point;

	return true;
}

static const char * Parser_GetEntityValueStr(const Map *map, const MapEntityDef *entity, const char *key) {
	StringArenaIndex index;

	if(!Parser_GetEntityValue(map, entity, key, &index)) {
		return false;
	}

	return StringArena_Get(&map->string_arena, index);
}

static bool Parser_GetEntityValue(const Map *map, const MapEntityDef *entity, const char *key, StringArenaIndex *out) {
	for(size_t i = 0; i < entity->num_pairs; i++) {
		const MapKeyValue *kv = &Arena_Get(map->kvpairs, entity->pair_start + i);

		if(strcmp(key, StringArena_Get(&map->string_arena, kv->key)) == 0) {
			*out = kv->value;
			return true;
		}
	}

	return false;
}
