#ifndef MAP_H
#define MAP_H

// TODO: Map is not probably going to be exportable with fwrite... so just
// change it everything to use a default malloc() instead of an arena.
//
// TODO: Add an octree optimization for worldspawn

#include "base/Arena.h"
#include "config/EngineConfig.h"
#include "base/Global.h"
#include "base/Collision.h"
#include "base/ResourcesGL.h"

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

	Hitbox hitbox;
} MapBrushData;

typedef struct MapLightmap {
	uint8_t *data;
	size_t width, height;
	GLuint texture;
} MapLightmap;

typedef struct Map {
	Arena_Declare(MapModelData, model_data, MAP_MAX_MODELS);
	Arena_Declare(MapBrushData, brush_data, MAP_MAX_BRUSHES);
	Arena_Declare(vec4s, planes, MAP_MAX_PLANES);
	Arena_Declare(vec3s, points, MAP_MAX_POINTS);
	Arena_Declare(MapVertex, vertices, MAP_MAX_VERTICES);
	Arena_Declare(uint32_t, indices, MAP_MAX_INDICES);

	MapLightmap lightmap;

	GLuint vao;
	GLuint vbo;
	GLuint ebo;
	GLuint textures; // texture array
} Map;

void Map_Init(Map *map, ResourcesGL *resources);

bool Map_Load(Map *map, const char *filename);

void Map_Draw(Map *map, size_t model_index);

#endif
