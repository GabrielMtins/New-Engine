#ifndef MAP_H
#define MAP_H

#include "base/Arena.h"
#include "config/EngineConfig.h"
#include "base/Global.h"
#include "base/Hitbox.h"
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

	Hitbox hitbox;
} MapBrushData;

typedef struct Map {
	Arena_Declare(MapModelData, model_data, MAP_MAX_MODELS);
	Arena_Declare(MapBrushData, brush_data, MAP_MAX_BRUSHES);
	Arena_Declare(vec4s, planes, MAP_MAX_PLANES);
	Arena_Declare(MapVertex, vertices, MAP_MAX_VERTICES);
	Arena_Declare(uint32_t, indices, MAP_MAX_INDICES);
	Arena_Declare(uint8_t, lightmap, MAP_MAX_LIGHTMAP_BYTE_SIZE);

	GLuint vao;
	GLuint vbo;
	GLuint ebo;
	GLuint lightmap_texture;
	GLuint map_texture_array; // texture array
} Map;

void Map_Init(Map *map, ResourcesGL *resources);

bool Map_Load(Map *map, const char *filename);

#endif
