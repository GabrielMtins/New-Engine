#include "base/Map.h"

#include <stb_image.h>

#define TEXTURE_PATH_FORMAT "textures/%s.png"

typedef struct MapEntityString {
	const char *data;
	size_t len;
	size_t pos;
} MapEntityString;

typedef struct MapTextureString {
	char data[64];
} MapTextureString;

typedef struct MapHeader {
	char magic[4];
	uint32_t num_models;
	uint32_t num_brushes;
	uint32_t num_planes;
	uint32_t num_points;
	uint32_t num_vertices;
	uint32_t num_indices;
	uint32_t lightmap_size;
	uint32_t num_textures;
	uint32_t entity_str_len;
} MapHeader;


static mat4s Map_GetBarycentricMatrix(const vec3s triangle[3]);
static vec3s Lightmap_GetPixelColor(const Map *map, int x, int y);
static vec2s Map_GetLightmapUVInterpolated(const Map *map, vec3s point, size_t index_start);
static vec3s Map_ConvertToBarycentric(const Map *map, size_t index_start, vec3s point);
static bool Map_CheckFileSize(const MapHeader *header, fs_file *file);
static void Map_CreateTextureArrayBuffer(Map *map, size_t num_textures);
static char * Map_GetTexturePath(const char *filename);
static bool Map_LoadTextureLayer(const char *filename, size_t layer);
static bool Map_LoadTextures(Map *map, const MapHeader *header, fs_file *file);
static bool Map_LoadLightmap(Map *map, const MapHeader *header, fs_file *file);
static bool Map_LoadEntities(Map *map, const MapHeader *header, fs_file *file);
static void Map_PrecomputeBarycentricMatrices(Map *map);

static void Map_BuildBuffers(Map *map);

void Map_Init(Map *map, ResourcesGL *resources) {
	map->vao = ResourcesGL_GetAvail(resources, vaos);
	map->vbo = ResourcesGL_GetAvail(resources, bos);
	map->ebo = ResourcesGL_GetAvail(resources, bos);
	map->lightmap.texture = ResourcesGL_GetAvail(resources, textures);
	map->textures = ResourcesGL_GetAvail(resources, textures);

	glBindVertexArray(map->vao);
	glBindBuffer(GL_ARRAY_BUFFER, map->vbo);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, map->ebo);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(MapVertex), (void *) offsetof(MapVertex, pos));
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(MapVertex), (void *) offsetof(MapVertex, normal));
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(MapVertex), (void *) offsetof(MapVertex, uv_diffuse));
	glEnableVertexAttribArray(2);

	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, sizeof(MapVertex), (void *) offsetof(MapVertex, uv_lightmap));
	glEnableVertexAttribArray(3);

	glVertexAttribIPointer(4, 1, GL_INT, sizeof(MapVertex), (void *) offsetof(MapVertex, texture_index));
	glEnableVertexAttribArray(4);

	glBindVertexArray(0);
}

bool Map_Load(Map *map, const char *filename) {
	fs_file *file;

	if(fs_file_open(global_fs, filename, FS_READ, &file) != FS_SUCCESS) {
		Log_Error("[Map] Failed to load map: %s.\n", filename);
		return false;
	}

	MapHeader header;

	if(fs_file_read(file, &header, sizeof(header), NULL) != FS_SUCCESS) {
		Log_Error("[Map] Failed to loader header.\n");
		fs_file_close(file);
		return false;
	}

	if(memcmp(header.magic, "nbmf", 4) != 0) {
		Log_Error("[Map] Wrong file format.\n");
		fs_file_close(file);
		return false;
	}

	if(!Map_CheckFileSize(&header, file)) {
		Log_Error("[Map] Wrong file size.\n");
		fs_file_close(file);
		return false;
	}

	Arena_CleanReadFromFile(file, map->model_data, header.num_models);
	Arena_CleanReadFromFile(file, map->brush_data, header.num_brushes);
	Arena_CleanReadFromFile(file, map->planes,     header.num_planes);
	Arena_CleanReadFromFile(file, map->points,     header.num_points);
	Arena_CleanReadFromFile(file, map->vertices,   header.num_vertices);
	Arena_CleanReadFromFile(file, map->indices,    header.num_indices);

	if(!Map_LoadLightmap(map, &header, file)) {
		Log_Error("[Map] Failed to load lightmap.\n");
		fs_file_close(file);
		return false;
	}

	if(!Map_LoadTextures(map, &header, file)) {
		return false;
	}

	if(!Map_LoadEntities(map, &header, file)) {
		return false;
	}

	Map_PrecomputeBarycentricMatrices(map);
	Map_BuildBuffers(map);

	fs_file_close(file);
	return true;
}

void Map_GetDrawIndices(const Map *map, MapModelId model_index, size_t *offset, size_t *num_indices) {
	assert(model_index < map->model_data.len);

	*offset = map->model_data.data[model_index].index_start * sizeof(uint32_t);
	*num_indices = map->model_data.data[model_index].num_indices;
}

Polyhedron Map_GetBrushPolyhedron(const Map *map, size_t brush_index) {
	const MapBrushData *brush = &Arena_Get(map->brush_data, brush_index);

	return (Polyhedron) {
		.points = &Arena_Get(map->points, brush->point_start),
		.num_points = brush->num_points,

		.planes = &Arena_Get(map->planes, brush->plane_start),
		.num_planes = brush->num_planes,
		
		.aabb = brush->hitbox
	};
}

MapVertex Map_GetMapVertexForIndex(const Map *map, size_t index) {
	return Arena_Get(
			map->vertices,
			Arena_Get(
				map->indices,
				index
				)
			);
}

vec3s Map_GetLightmapColorForPoint(const Map *map, vec3s point, size_t triangle_index) {
	vec2s uv = Map_GetLightmapUVInterpolated(map, point, triangle_index);

	uv.x *= map->lightmap.width;
	uv.y *= map->lightmap.height;

	ivec2s pixel = {{uv.x, uv.y}};

	uv = glms_vec2_fract(uv);

	const float weights[] = {
		(1.0f - uv.x) * (1.0f - uv.y),
		(uv.x) * (1.0f - uv.y),
		(1.0f - uv.x) * (uv.y),
		(uv.x) * (uv.y),
	};

	vec3s final_color = GLMS_VEC3_ZERO;

	for(int i = 0; i < 4; i++) {
		int dx = i % 2;
		int dy = i / 2;

		vec3s current_color = Lightmap_GetPixelColor(map, pixel.x + dx, pixel.y + dy);
		current_color = glms_vec3_scale(current_color, weights[i]);

		final_color = glms_vec3_add(final_color, current_color);
	}

	return final_color;
}

static mat4s Map_GetBarycentricMatrix(const vec3s triangle[3]) {
	vec3s normal = glms_normalize(glms_cross(
				glms_vec3_sub(triangle[1], triangle[0]),
				glms_vec3_sub(triangle[2], triangle[0])
				));

	vec3s nx = glms_normalize(glms_cross(
				normal,
				glms_vec3_sub(triangle[2], triangle[0])
				));

	vec3s ny = glms_normalize(glms_cross(
				nx,
				normal
				));

	mat4s m1 = glms_mat4_transpose(
			(mat4s) {{
				{0.0f, 0.0f, 0.0f, 1.0f},
				{nx.x, nx.y, nx.z, 0.0f},
				{ny.x, ny.y, ny.z, 0.0f},
				{0.0f, 0.0f, 0.0f, 1.0f},
			}}
			);

	mat4s m2 = {0};

	for(int i = 0; i < 3; i++) {
		m2.col[i] = (vec4s) {{
			1.0f,
			glms_dot(triangle[i], nx),
			glms_dot(triangle[i], ny),
			0.0f
		}};
	}

	m2.col[3] = (vec4s) {{0.0f, 0.0f, 0.0f, 1.0f}};

	m2 = glms_mat4_inv(m2);

	return glms_mat4_mul(m2, m1);
}

static vec3s Lightmap_GetPixelColor(const Map *map, int x, int y) {
	if(x < 0 || y < 0 || x >= (int) map->lightmap.width || y >= (int) map->lightmap.height) {
		return GLMS_VEC3_ZERO;
	}

	const uint8_t *color = &map->lightmap.data[3 * (x  + y * map->lightmap.width)];

	return (vec3s) {{
		(float) color[0] / 255.0f,
		(float) color[1] / 255.0f,
		(float) color[2] / 255.0f,
	}};
}

static vec2s Map_GetLightmapUVInterpolated(const Map *map, vec3s point, size_t index_start) {
	vec3s bary = Map_ConvertToBarycentric(map, index_start, point);

	const vec2s uvs[3] = {
		Map_GetMapVertexForIndex(map, index_start + 0).uv_lightmap,
		Map_GetMapVertexForIndex(map, index_start + 1).uv_lightmap,
		Map_GetMapVertexForIndex(map, index_start + 2).uv_lightmap,
	};

	vec2s interpolated = GLMS_VEC2_ZERO;

	for(int i = 0; i < 3; i++) {
		vec2s computed = glms_vec2_scale(uvs[i], bary.raw[i]);
		interpolated = glms_vec2_add(interpolated, computed);
	}

	return interpolated;
}

static vec3s Map_ConvertToBarycentric(const Map *map, size_t index_start, vec3s point) {
	return glms_mat4_mulv3(
			Arena_Get(map->barycentric_matrices, index_start / 3),
			point, 1.0f
			);
}

static bool Map_CheckFileSize(const MapHeader *header, fs_file *file) {
	fs_file_info info;

	if(fs_file_get_info(file, &info) != FS_SUCCESS) {
		return false;
	}

	size_t expected_size = 
		sizeof(*header) +
		header->num_models * sizeof(MapModelData) +
		header->num_brushes * sizeof(MapBrushData) +
		header->num_planes * sizeof(vec4s) +
		header->num_points * sizeof(vec3s) +
		header->num_vertices * sizeof(MapVertex) +
		header->num_indices * sizeof(uint32_t) +
		header->lightmap_size + 
		header->num_textures * 64 +
		header->entity_str_len;

	if(expected_size != info.size) {
		return false;
	}

	return true;
}

static char * Map_GetTexturePath(const char *filename) {
	int size = snprintf(NULL, 0, TEXTURE_PATH_FORMAT, filename) + 1;
	
	assert(size > 0);

	char *str = malloc(size);

	snprintf(str, size, TEXTURE_PATH_FORMAT, filename);

	str[size - 1] = '\0';

	return str;
}

static bool Map_LoadTextureLayer(const char *filename, size_t layer) {
	char *path = Map_GetTexturePath(filename);

	int w, h;
	void *image_data = ResourcesGL_LoadImageFromFile(path, &w, &h, 4);

	assert(w == MAP_TEXTURE_SIZE && h == MAP_TEXTURE_SIZE);

	free(path);

	if(!image_data) {
		Log_Error("[Map] Failed to load texture: %s\n", filename);
		return false;
	}

	glTexSubImage3D(
			GL_TEXTURE_2D_ARRAY,
			0, 
			0, 0, layer,
			MAP_TEXTURE_SIZE, MAP_TEXTURE_SIZE, 1,
			GL_RGBA,
			GL_UNSIGNED_BYTE,
			image_data
			);

	free(image_data);
	return true;
}

static bool Map_LoadTextures(Map *map, const MapHeader *header, fs_file *file) {
	if(header->num_textures == 0) return true;

	Map_CreateTextureArrayBuffer(map, header->num_textures);

	size_t bytes = header->num_textures * sizeof(MapTextureString);
	MapTextureString *textures = malloc(bytes);

	fs_file_read(file, textures, bytes, NULL);

	for(size_t i = 0; i < header->num_textures; i++) {
		bool res = Map_LoadTextureLayer(textures[i].data, i);

		if(!res) return false;
	}

	glGenerateMipmap(GL_TEXTURE_2D_ARRAY);

	return true;
}

static void Map_CreateTextureArrayBuffer(Map *map, size_t num_textures) {
	glBindTexture(GL_TEXTURE_2D_ARRAY, map->textures);

	glTexImage3D(
			GL_TEXTURE_2D_ARRAY,
			0,
			GL_RGBA,
			MAP_TEXTURE_SIZE,
			MAP_TEXTURE_SIZE,
			num_textures,
			0,
			GL_RGBA,
			GL_UNSIGNED_BYTE,
			NULL
			);

	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_REPEAT);
}

static bool Map_LoadLightmap(Map *map, const MapHeader *header, fs_file *file) {
	// TODO: load a default lightmap texture if header->lightmap_size is zero
	if(header->lightmap_size == 0) return true;

	void *raw = malloc(header->lightmap_size);
	int width = 0, height = 0;

	fs_file_read(file, raw, header->lightmap_size, NULL);

	sfree(map->lightmap.data);

	map->lightmap.data = ResourcesGL_LoadImageFromMem(raw, header->lightmap_size, &width, &height, 3);
	map->lightmap.width = width;
	map->lightmap.height = height;

	if(!map->lightmap.data) {
		free(raw);
		return false;
	}

	free(raw);

	ResourcesGL_SetTextureRGBData(
			map->lightmap.texture,
			map->lightmap.data,
			map->lightmap.width,
			map->lightmap.height
			);

	return true;
}

static bool Map_LoadEntities(Map *map, const MapHeader *header, fs_file *file) {
	char *str = malloc(header->entity_str_len + 1);
	str[header->entity_str_len] = '\0';

	fs_file_read(file, str, header->entity_str_len, NULL);

	StringArena_Init(&map->string_arena);
	Arena_Clear(map->entities);
	Arena_Clear(map->kvpairs);

	if(!Map_ParseEntityString(map, str)) {
		Log_Error("[Map] Failed to parse entity data.\n");
		free(str);

		return false;
	}

	free(str);
	return true;
}

static void Map_PrecomputeBarycentricMatrices(Map *map) {
	for(size_t i = 0; i < Arena_Size(map->indices); i += 3) {
		const vec3s triangle[3] = {
			Map_GetMapVertexForIndex(map, i + 0).pos,
			Map_GetMapVertexForIndex(map, i + 1).pos,
			Map_GetMapVertexForIndex(map, i + 2).pos,
		};

		Arena_Push(
				map->barycentric_matrices,
				Map_GetBarycentricMatrix(triangle)
				);
	}
}

static void Map_BuildBuffers(Map *map) {
	glBindVertexArray(map->vao);

	glBindBuffer(GL_ARRAY_BUFFER, map->vbo);
	glBufferData(
			GL_ARRAY_BUFFER,
			Arena_ByteSize(map->vertices),
			map->vertices.data,
			GL_STATIC_DRAW
			);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, map->ebo);
	glBufferData(
			GL_ELEMENT_ARRAY_BUFFER,
			Arena_ByteSize(map->indices),
			map->indices.data,
			GL_STATIC_DRAW
			);

	glBindVertexArray(0);
}
