#ifndef MAP_H
#define MAP_H

// TODO: Add an octree/spatial hash optimization for worldspawn

#include "base/Arena.h"
#include "config/EngineConfig.h"
#include "base/Global.h"
#include "base/Collision.h"
#include "base/ResourcesGL.h"
#include "base/StringArena.h"

typedef uint32_t MapModelId;

typedef struct MapVertex {
	vec3s pos;
	vec3s normal;
	vec2s uv_diffuse;
	vec2s uv_lightmap;
	int32_t texture_index;
} MapVertex;

typedef struct MapModelData {
	uint32_t index_start;
	uint32_t num_indices;
	uint32_t brush_start;
	uint32_t num_brushes;
} MapModelData;

typedef struct MapBrushData {
	uint32_t plane_start;
	uint32_t num_planes;

	uint32_t point_start;
	uint32_t num_points;

	uint32_t index_start;
	uint32_t num_indices;

	AABB hitbox;
} MapBrushData;

typedef struct MapLightmap {
	uint8_t *data;
	size_t width, height;
	GLuint texture;
} MapLightmap;

typedef struct MapEntityDef {
	uint32_t pair_start;
	uint32_t num_pairs;
} MapEntityDef;

typedef struct MapKeyValue {
	uint32_t key, value; // pos in the string arena
} MapKeyValue;

typedef struct Map {
	Arena_Declare(MapModelData, model_data, MAP_MAX_MODELS);
	Arena_Declare(MapBrushData, brush_data, MAP_MAX_BRUSHES);
	Arena_Declare(vec4s, planes, MAP_MAX_PLANES);
	Arena_Declare(vec3s, points, MAP_MAX_POINTS);
	Arena_Declare(MapVertex, vertices, MAP_MAX_VERTICES);
	Arena_Declare(uint32_t, indices, MAP_MAX_INDICES);

	StringArena string_arena;

	Arena_Declare(MapEntityDef, entities, MAP_MAX_ENTITIES);
	Arena_Declare(MapKeyValue, kvpairs, MAP_MAX_KVPAIRS);
	Arena_Declare(mat4s, barycentric_matrices, MAP_MAX_BARYCENTRIC_MATRICES);

	MapLightmap lightmap;

	GLuint vao;
	GLuint vbo;
	GLuint ebo;
	GLuint textures; // texture array
} Map;

void Map_Init(Map *map, ResourcesGL *resources);

bool Map_Load(Map *map, const char *filename);

void Map_GetDrawIndices(const Map *map, MapModelId model_index, size_t *offset, size_t *num_indices);

bool Map_ParseEntityString(Map *map, const char *entity_str);

Polyhedron Map_GetBrushPolyhedron(const Map *map, size_t brush_index);

MapVertex Map_GetMapVertexForIndex(const Map *map, size_t index);

vec3s Map_GetLightmapColorForPoint(const Map *map, vec3s point, size_t triangle_index);

#endif
