#include "base/Model.h"

#define Model_GetVerticesByteSize(model) ((model).total_vertices * sizeof(ModelVertex))
#define Header_GetVerticesByteSize(header) ((header).frame_num_vertices * (header).num_frames * sizeof(ModelVertex))

typedef struct ModelHeader {
	char magic[4];
	uint32_t num_frames;
	uint32_t texture_size;
} ModelHeader;

static void Model_ComputeTotalVertices(Model *model);
static bool Model_CheckMinimalFileSize(fs_file *file, const ModelHeader *header);
static void Model_CreateGLBuffers(Model *model, ResourcesGL *resources, const char *data);

static void Model_ComputeTotalVertices(Model *model) {
	model->total_vertices = 0;
	const uint32_t *i;

	Arena_ForEach(i, model->frame_num_vertices) {
		model->total_vertices += *i;
	}
}

static bool Model_CheckMinimalFileSize(fs_file *file, const ModelHeader *header) {
	size_t expected_minimal_file_size =
		sizeof(*header) +
		header->num_frames * (sizeof(uint32_t) + sizeof(uint32_t));

	fs_file_info info;

	if(fs_file_get_info(file, &info) != FS_SUCCESS) {
		return false;
	}

	return info.size > expected_minimal_file_size;
}

static void Model_CreateGLBuffers(Model *model, ResourcesGL *resources, const char *data) {
	model->vao = ResourcesGL_GetAvail(resources, vaos);
	model->vbo = ResourcesGL_GetAvail(resources, bos);
	model->texture = ResourcesGL_GetAvail(resources, textures);

	glBindVertexArray(model->vao);
	glBindBuffer(GL_ARRAY_BUFFER, model->vbo);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(ModelVertex), (void *) offsetof(ModelVertex, position));
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(ModelVertex), (void *) offsetof(ModelVertex, normal));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(ModelVertex), (void *) offsetof(ModelVertex, uv));
	glEnableVertexAttribArray(2);

	glBufferData(
			GL_ARRAY_BUFFER,
			Model_GetVerticesByteSize(*model),
			data,
			GL_STATIC_DRAW
			);

	glBindVertexArray(0);
}

bool Model_Load(Model *model, ResourcesGL *resources, const char *filename) {
	fs_file *file;

	if(fs_file_open(global_fs, filename, FS_READ, &file) != FS_SUCCESS) {
		Log_Error("[Model] Failed to open file: %s\n", filename);
		return false;
	}

	ModelHeader header;

	if(fs_file_read(file, &header, sizeof(header), NULL) != FS_SUCCESS) {
		Log_Error("[Model] Failed to read header.\n");
		fs_file_close(file);
		return false;
	}

	if(memcmp(header.magic, "nmdl", 4) != 0) {
		Log_Error("[Model] File is not a valid .mdl.\n");
		fs_file_close(file);
		return false;
	}

	if(!Model_CheckMinimalFileSize(file, &header)) {
		Log_Error("[Model] File size is wrong.\n");
		fs_file_close(file);
		return false;
	}

	model->num_frames = header.num_frames;

	Arena_CleanReadFromFile(file, model->frame_vertex_start, header.num_frames);
	Arena_CleanReadFromFile(file, model->frame_num_vertices, header.num_frames);

	Model_ComputeTotalVertices(model);

	void *vertices_data = malloc(Model_GetVerticesByteSize(*model));
	assert(vertices_data);

	if(fs_file_read(file, vertices_data, Model_GetVerticesByteSize(*model), NULL) != FS_SUCCESS) {
		Log_Error("[Model] Failed to read vertex data.\n");
		free(vertices_data);
		fs_file_close(file);
		return false;
	}

	Model_CreateGLBuffers(model, resources, vertices_data);
	free(vertices_data);

	void *texture_data = malloc(header.texture_size);
	assert(texture_data);

	if(fs_file_read(file, texture_data, header.texture_size, NULL) != FS_SUCCESS) {
		Log_Error("[Model] Failed to load texture data.\n");
		free(texture_data);
		fs_file_close(file);
		return false;
	}

	if(!ResourcesGL_LoadTextureFromMem(model->texture, texture_data, header.texture_size)) {
		Log_Error("[Model] Failed to load texture.\n");

		free(texture_data);
		fs_file_close(file);
		return false;

	}

	free(texture_data);
	fs_file_close(file);

	return true;
}
