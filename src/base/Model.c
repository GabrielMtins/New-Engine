#include "base/Model.h"

#define Model_GetVerticesByteSize(model) ((model).num_vertices * (model).num_frames * sizeof(ModelVertex))
#define Header_GetVerticesByteSize(header) ((header).num_vertices * (header).num_frames * sizeof(ModelVertex))

typedef struct ModelVertex {
	vec3s position;
	vec3s normal;
	vec2s uv;
} ModelVertex;

typedef struct ModelHeader {
	char magic[4];
	uint32_t num_vertices;
	uint32_t num_frames;
	uint32_t texture_size;
} ModelHeader;

static bool Model_CheckFileSize(fs_file *file, ModelHeader *header);
static void Model_CreateGLBuffers(Model *model, ResourcesGL *resources, const char *data);

static bool Model_CheckFileSize(fs_file *file, ModelHeader *header) {
	size_t expected_size = 
		sizeof(*header) +
		Header_GetVerticesByteSize(*header) +
		header->texture_size;

	fs_file_info info;

	if(fs_file_get_info(file, &info) != FS_SUCCESS) {
		return false;
	}

	return info.size == expected_size;
}

static void Model_CreateGLBuffers(Model *model, ResourcesGL *resources, const char *data) {
	model->vao = ResourcesGL_GetAvailVAO(resources);
	model->vbo = ResourcesGL_GetAvailBO(resources);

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

	if(!Model_CheckFileSize(file, &header)) {
		Log_Error("[Model] File size is wrong.\n");
	}

	model->num_vertices = header.num_vertices;
	model->num_frames = header.num_frames;

	void *vertices_data = malloc(Model_GetVerticesByteSize(*model));
	assert(vertices_data);

	fs_file_read(file, vertices_data, Model_GetVerticesByteSize(*model), NULL);

	Model_CreateGLBuffers(model, resources, vertices_data);
	free(vertices_data);

	void *texture_data = malloc(header.texture_size);
	assert(texture_data);

	fs_file_read(file, texture_data, header.texture_size, NULL);
	model->texture = ResourcesGL_GetAvailTexture(resources);
	model->texture = ResourcesGL_LoadTextureFromMem(model->texture, texture_data, header.texture_size);
	free(texture_data);

	if(model->texture == 0) {
		Log_Error("[Model] Failed to load texture.\n");
		fs_file_close(file);
		return false;
	}

	fs_file_close(file);

	return true;
}

void Model_BindTexture(const Model *model) {
	glBindTexture(GL_TEXTURE_2D, model->texture);
}

void Model_DrawFrame(const Model *model, index_t frame) {
	glBindVertexArray(model->vao);
	glDrawArrays(
			GL_TRIANGLES,
			frame * model->num_vertices,
			model->num_vertices
			);
}
