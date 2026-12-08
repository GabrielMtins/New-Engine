#include "base/Map.h"

typedef struct MapHeader {
	char magic[4];
	uint32_t num_models;
	uint32_t num_brushes;
	uint32_t num_planes;
	uint32_t num_vertices;
	uint32_t num_indices;
	uint32_t lightmap_size;
	uint32_t num_textures;
	uint32_t entity_str_len;
} MapHeader;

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

	// TODO: check header size

	Arena_ReadFromFile(file, map->model_data, header.num_models);
	Arena_ReadFromFile(file, map->brush_data, header.num_brushes);
	Arena_ReadFromFile(file, map->planes,     header.num_planes);
	Arena_ReadFromFile(file, map->vertices,   header.num_vertices);

	// TODO: read lightmap properly
	
	return true;
}
