#include "engine/Scene.h"
#include "engine/Game.h"

#define DEFAULT_PARSING_TABLE(DO) 

#define PARSE_VEC3(map, def, key, value) Parser_GetEntityValueVec3(map, def, key, &(value))
#define PARSE_STRINDEX(map, def, key, value) Parser_GetEntityValue(map, def, key, &(value))
#define PARSE_FLOAT(map, def, key, value) Parser_GetEntityValueFloat(map, def, key, &(value))
#define PARSE_INT(map, def, key, value) \
	do { \
		int tmp; \
		if(!Parser_GetEntityValueInt(map, def, key, &tmp)) break; \
		value = tmp; \
	} while(0)

static void Parser_ParseEntity(Scene *scene, const MapEntityDef *def);
static void Parser_ParseDefaultValues(Entity *entity, const Map *map, const MapEntityDef *def);
static EntityType Parser_GetEntityType(const Map *map, const MapEntityDef *def);
static bool Parser_GetEntityValueInt(const Map *map, const MapEntityDef *entity, const char *key, int *out);
static bool Parser_GetEntityValueFloat(const Map *map, const MapEntityDef *entity, const char *key, float *out);
static bool Parser_GetEntityValueVec3(const Map *map, const MapEntityDef *entity, const char *key, vec3s *out);
static const char * Parser_GetEntityValueStr(const Map *map, const MapEntityDef *entity, const char *key);
static bool Parser_GetEntityValue(const Map *map, const MapEntityDef *entity, const char *key, StringArenaIndex *out);

bool Scene_ParseEntities(Scene *scene) {
	const MapEntityDef *def;

	Arena_ForEach(def, scene->map.entities) {
		Parser_ParseEntity(scene, def);
	}

	return true;
}

static void Parser_ParseEntity(Scene *scene, const MapEntityDef *def) {
	EntityType type = Parser_GetEntityType(&scene->map, def);

	if(type == ENTITY_NONE) return;

	Entity *entity = Scene_AddEntity(scene, type);

	Parser_ParseDefaultValues(entity, &scene->map, def);

	#define EXPAND_PARSE_DATA(str, data, macro) (macro(&scene->map, def, str, entity->data));
	#define EXPAND_AS_CASE(klassname, id, FOR_PARSING_TABLE) case id: { FOR_PARSING_TABLE(EXPAND_PARSE_DATA) } break;
	switch(type) {
		FOR_ENTITY_PARSE(EXPAND_AS_CASE)
		FOR_DEFAULT_ENTITY_PARSE(EXPAND_AS_CASE)

		default:
			break;
	}
	#undef EXPAND_PARSE_DATA
	#undef EXPAND_AS_CASE
}

static void Parser_ParseDefaultValues(Entity *entity, const Map *map, const MapEntityDef *def) {
	PARSE_VEC3(map, def, "origin", entity->position);
	PARSE_STRINDEX(map, def, "target", entity->target_string);
	PARSE_STRINDEX(map, def, "name", entity->name);

	int model_id = 0;

	PARSE_INT(map, def, "model", model_id);

	entity->hitbox.map_model_id = model_id;
	entity->render_obj.map_model_id = model_id;
}

static EntityType Parser_GetEntityType(const Map *map, const MapEntityDef *def) {
	const char *classname = Parser_GetEntityValueStr(map, def, "classname");

	if(classname == NULL) {
		Log_Error("[Scene] Entity does not have a classname.");
		return ENTITY_NONE;
	}

	#define EXPAND_AS_IF_RETURN(klassname, id, ...) if(strcmp(classname, klassname) == 0) return id;
	FOR_ENTITY_PARSE(EXPAND_AS_IF_RETURN)
	FOR_DEFAULT_ENTITY_PARSE(EXPAND_AS_IF_RETURN)
	#undef EXPAND_AS_IF_RETURN

	Log_Error("[Scene] Couldn't find a entity with classname: %s\n", classname);

	return ENTITY_NONE;
}

static bool Parser_GetEntityValueInt(const Map *map, const MapEntityDef *entity, const char *key, int *out) {
	const char *str = Parser_GetEntityValueStr(map, entity, key);

	if(!str) return false;

	return sscanf(str, "%d", out) == 1;
}

static bool Parser_GetEntityValueFloat(const Map *map, const MapEntityDef *entity, const char *key, float *out) {
	const char *str = Parser_GetEntityValueStr(map, entity, key);

	if(!str) return false;

	return sscanf(str, "%f", out) == 1;
}

static bool Parser_GetEntityValueVec3(const Map *map, const MapEntityDef *entity, const char *key, vec3s *out) {
	const char *str = Parser_GetEntityValueStr(map, entity, key);

	if(!str) return false;

	return sscanf(
			str,
			"%f %f %f",
			&out->x, &out->y, &out->z
		  ) == 3;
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
