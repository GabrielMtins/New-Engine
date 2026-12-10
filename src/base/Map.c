#include "base/Map.h"

#include <stb_image.h>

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

static bool Map_CheckFileSize(const MapHeader *header, fs_file *file);
static bool Map_LoadLightmap(Map *map, const MapHeader *header, fs_file *file);

static void Map_BuildBuffers(Map *map);

void Map_Init(Map *map, ResourcesGL *resources) {
	map->vao = ResourcesGL_GetAvailVAO(resources);
	map->vbo = ResourcesGL_GetAvailBO(resources);
	map->ebo = ResourcesGL_GetAvailBO(resources);
	map->lightmap.texture = ResourcesGL_GetAvailTexture(resources);
	map->textures = ResourcesGL_GetAvailTexture(resources);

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

	glVertexAttribPointer(4, 1, GL_INT, GL_FALSE, sizeof(MapVertex), (void *) offsetof(MapVertex, texture_index));
	glEnableVertexAttribArray(4);

	glBindVertexArray(0);
}

bool Map_Load(Map *map, const char *filename) {
	fs_file *file;

	if(fs_file_open(global_fs, filename, FS_READ, &file) != FS_SUCCESS) {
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

	Map_BuildBuffers(map);

	fs_file_close(file);
	return true;
}

void Map_Draw(const Map *map, size_t model_index) {
	assert(model_index < map->model_data.len);

	glDrawElements(
			GL_TRIANGLES,
			map->model_data.data[model_index].num_indices,
			GL_UNSIGNED_INT,
			(const void *) (map->model_data.data[model_index].index_start * sizeof(uint32_t))
			);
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

static bool Map_LoadLightmap(Map *map, const MapHeader *header, fs_file *file) {
	// TODO: load a default lightmap texture if header->lightmap_size is zero
	if(header->lightmap_size == 0) return true;

	void *raw = malloc(header->lightmap_size);
	int width, height;

	fs_file_read(file, raw, header->lightmap_size, NULL);

	sfree(map->lightmap.data);

	map->lightmap.data = stbi_load_from_memory(
			raw, header->lightmap_size,
			&width,
			&height,
			NULL,
			3
			);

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
