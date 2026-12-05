#include "base/Model.h"

#define Model_GetVerticesByteSize(model) ((model).num_vertices * (model).num_frames * sizeof(ModelVertex))

typedef struct ModelHeader {
	char magic[4];
	uint32_t num_vertices;
	uint32_t num_frames;
	uint32_t texture_size;
} ModelHeader;

static bool Model_HandleLoad(Model *model, ResourcesGL *resources, const char *data, size_t size);
static void Model_CreateGLBuffers(Model *model, ResourcesGL *resources);
static bool Model_CheckDataSize(const ModelHeader *header, size_t data_size);

static bool Model_HandleLoad(Model *model, ResourcesGL *resources, const char *data, size_t size) {
	if(size < sizeof(ModelHeader)) {
		Log_Error("[Model] Data is too small.\n");
		return false;
	}

	ModelHeader header;

	memcpy(&header, data, sizeof(header));
	data += sizeof(header);

	if(memcmp(header.magic, "nmdl", 4) != 0) {
		Log_Error("[Model] File is not a valid .mdl.\n");
		return false;
	}

	if(!Model_CheckDataSize(&header, size)) {
		Log_Error("[Model] Data size is not the expected.\n");
		return false;
	}

	size_t vertices_bytes = Model_GetVerticesByteSize(*model);
	model->vertices = malloc(vertices_bytes);

	assert(model->vertices && "[Model] Malloc failed.");

	model->num_vertices = header.num_vertices;
	model->num_frames = header.num_frames;

	memcpy(
			model->vertices,
			data,
			vertices_bytes
			);
	data += vertices_bytes;

	model->texture = ResourcesGL_LoadTextureFromMem(resources, data, header.texture_size);

	if(model->texture == 0) {
		Log_Error("[Model] Failed to load texture.\n");
		return false;
	}

	return true;
}

static void Model_CreateGLBuffers(Model *model, ResourcesGL *resources) {
	model->vao = ResourcesGL_GetAvailVAO(resources);
	model->vbo = ResourcesGL_GetAvailVBO(resources);

	glBindVertexArray(model->vao);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(ModelVertex), (void *) offsetof(ModelVertex, position));
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(ModelVertex), (void *) offsetof(ModelVertex, normal));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(ModelVertex), (void *) offsetof(ModelVertex, uv));
	glEnableVertexAttribArray(2);

	glBindBuffer(GL_ARRAY_BUFFER, model->vbo);

	glBufferData(
			GL_ARRAY_BUFFER,
			Model_GetVerticesByteSize(*model),
			model->vertices,
			GL_STATIC_DRAW
			);
}

bool Model_LoadFromMem(Model *model, ResourcesGL *resources, const char *data, size_t size) {
	if(!Model_HandleLoad(model, resources, data, size)) {
		return false;
	}

	Model_CreateGLBuffers(model, resources);

	return true;
}

void Model_DrawFrame(Model *model, size_t frame) {
	glDrawArrays(
			GL_TRIANGLES,
			frame * model->num_vertices,
			model->num_vertices
			);
}

void Model_Destroy(Model *model) {
	if(model->vertices) {
		free(model->vertices);
	}
}

static bool Model_CheckDataSize(const ModelHeader *header, size_t data_size) {
	size_t expected_size =
		sizeof(ModelHeader) +
		header->num_vertices * header->num_frames * sizeof(ModelVertex) +
		header->texture_size;

	return expected_size == data_size;
}
