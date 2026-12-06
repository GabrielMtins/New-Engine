#include "base/Model.h"
#include "base/Filesystem.h"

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

static void Model_CreateGLBuffers(Model *model, ResourcesGL *resources, const char *data);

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

bool Model_Load(Model *model, ResourcesGL *resources, const char *filename) {
	FSFile *file;

	file = FS_OpenFile(filename);

	if(file == NULL) {
		Log_Error("[Model] Failed to open file: %s\n", filename);
		return false;
	}

	ModelHeader header;

	FSFile_Read(file, &header, sizeof(header), 1);

	if(memcmp(header.magic, "nmdl", 4) != 0) {
		Log_Error("[Model] File is not a valid .mdl.\n");
		FS_CloseFile(file);
		return false;
	}

	model->num_vertices = header.num_vertices;
	model->num_frames = header.num_frames;

	void *vertices_data = malloc(Model_GetVerticesByteSize(*model));
	FSFile_Read(file, vertices_data, Model_GetVerticesByteSize(*model), 1);
	Model_CreateGLBuffers(model, resources, vertices_data);
	free(vertices_data);

	void *texture_data = malloc(header.texture_size);
	FSFile_Read(file, texture_data, header.texture_size, 1);
	model->texture = ResourcesGL_LoadTextureFromMem(resources, texture_data, header.texture_size);
	free(texture_data);

	if(model->texture == 0) {
		Log_Error("[Model] Failed to load texture.\n");
		FS_CloseFile(file);
		return false;
	}

	FS_CloseFile(file);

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
