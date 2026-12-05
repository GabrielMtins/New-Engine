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

static bool Model_HandleLoad(Model *model, ResourcesGL *resources, const char *data, size_t size);
static void Model_CreateGLBuffers(Model *model, ResourcesGL *resources, const char *data);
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
		Log_Error("[Model] Expected %lu KiB but the file has %lu KiB.\n",
				Header_GetVerticesByteSize(header),
				size
				);
		return false;
	}

	model->num_vertices = header.num_vertices;
	model->num_frames = header.num_frames;

	Model_CreateGLBuffers(model, resources, data);

	data += Model_GetVerticesByteSize(*model);

	model->texture = ResourcesGL_LoadTextureFromMem(resources, data, header.texture_size);

	if(model->texture == 0) {
		Log_Error("[Model] Failed to load texture.\n");
		return false;
	}

	return true;
}

static void Model_CreateGLBuffers(Model *model, ResourcesGL *resources, const char *data) {
	model->vao = ResourcesGL_GetAvailVAO(resources);
	model->vbo = ResourcesGL_GetAvailVBO(resources);

	glBindVertexArray(model->vao);

	glBindBuffer(GL_ARRAY_BUFFER, model->vbo);
	glBufferData(
			GL_ARRAY_BUFFER,
			Model_GetVerticesByteSize(*model),
			data,
			GL_STATIC_DRAW
			);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(ModelVertex), (void *) offsetof(ModelVertex, position));
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(ModelVertex), (void *) offsetof(ModelVertex, normal));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(ModelVertex), (void *) offsetof(ModelVertex, uv));
	glEnableVertexAttribArray(2);

	glBindVertexArray(0);
}

bool Model_LoadFromMem(Model *model, ResourcesGL *resources, const char *data, size_t size) {
	if(!Model_HandleLoad(model, resources, data, size)) {
		return false;
	}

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

static bool Model_CheckDataSize(const ModelHeader *header, size_t data_size) {
	size_t expected_size =
		sizeof(ModelHeader) +
		Header_GetVerticesByteSize(*header) +
		header->texture_size;

	return expected_size == data_size;
}
