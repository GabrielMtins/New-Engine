#include "base/Sprite.h"

typedef struct SpriteVertex2D {
	vec2s position;
	vec2s uv;
} SpriteVertex2D;

typedef struct SpriteVertex3D {
	vec3s position;
	vec2s uv;
} SpriteVertex3D;

static const SpriteVertex2D sprite2d_vertices[] = {
	{{{0.0f, 1.0f}}, {{0.0f, 1.0f}}},
	{{{1.0f, 1.0f}}, {{1.0f, 1.0f}}},
	{{{1.0f, 0.0f}}, {{1.0f, 0.0f}}},
	{{{0.0f, 0.0f}}, {{0.0f, 0.0f}}},
};

static const SpriteVertex3D sprite3d_vertices[] = {
	{{{-0.5f, -0.5f, 0.0f}}, {{0.0f, 1.0f}}},
	{{{+0.5f, -0.5f, 0.0f}}, {{1.0f, 1.0f}}},
	{{{+0.5f, +0.5f, 0.0f}}, {{1.0f, 0.0f}}},
	{{{-0.5f, +0.5f, 0.0f}}, {{0.0f, 0.0f}}},
};

static SpriteModel sprite2d_model = {0};
static SpriteModel sprite3d_model = {0};

static void Sprite2D_InitModel(ResourcesGL *resources);
static void Sprite3D_InitModel(ResourcesGL *resources);

void Sprite_InitModels(ResourcesGL *resources) {
	Sprite2D_InitModel(resources);
	Sprite3D_InitModel(resources);
}

const SpriteModel * Sprite2D_GetModel(void) {
	return &sprite2d_model;
}

const SpriteModel * Sprite3D_GetModel(void) {
	return &sprite3d_model;
}

bool SpriteBatch_Load(SpriteBatch *batch, ResourcesGL *resources, const char *filename, size_t cell_width, size_t cell_height) {
	if(!batch->texture) {
		batch->texture = ResourcesGL_GetAvail(resources, textures);
	}

	int w, h;

	void *image = ResourcesGL_LoadImageFromFile(filename, &w, &h, 4);

	if(!image) {
		return false;
	}

	batch->cell_width = cell_width;
	batch->cell_height = cell_height;
	batch->norm_cell_width = (float) cell_width / w;
	batch->norm_cell_height = (float) cell_height / h;

	batch->num_cells_x = w / cell_width;

	ResourcesGL_SetTextureRGBAData(batch->texture, image, w, h);
	ResourcesGL_SetTextureModeNearest(batch->texture);

	return true;
}

mat3s SpriteBatch_GetUVMatrix(const SpriteBatch *batch, size_t cell) {
	mat3s transform = glms_mat3_identity();

	transform = glms_scale2d(
			transform,
			(vec2s) {{
				batch->norm_cell_width,
				batch->norm_cell_height
			}}
			);

	transform = glms_translate2d(
			transform,
			(vec2s) {{
				cell % batch->num_cells_x,
				cell / batch->num_cells_x
			}}
			);

	return transform;
}

mat3s Sprite2D_GetPositionMatrix(const SpriteBatch *batch, vec2s position) {
	mat3s transform = glms_mat3_identity();

	transform = glms_translate2d(
			transform,
			position
			);

	transform = glms_scale2d(
			transform,
			(vec2s) {{
				batch->cell_width,
				batch->cell_height,
			}}
			);

	return transform;
}

mat4s Sprite3D_GetPositionMatrix(const SpriteBatch *batch, vec3s position, float height) {
	float width = height * batch->cell_width / batch->cell_height;

	mat4s transform = glms_mat4_identity();

	transform = glms_translate(transform, position);
	transform = glms_scale(transform, (vec3s) {{width, height, 0.0f}});
	transform = glms_translate_y(transform, 0.5f);

	return transform;
}

static void Sprite2D_InitModel(ResourcesGL *resources) {
	sprite2d_model.vao = ResourcesGL_GetAvail(resources, vaos);
	sprite2d_model.vbo = ResourcesGL_GetAvail(resources, bos);

	glBindVertexArray(sprite2d_model.vao);
	glBindBuffer(GL_ARRAY_BUFFER, sprite2d_model.vbo);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(SpriteVertex2D), (void *) offsetof(SpriteVertex2D, position));
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(SpriteVertex2D), (void *) offsetof(SpriteVertex2D, uv));
	glEnableVertexAttribArray(1);

	glBufferData(
			GL_ARRAY_BUFFER,
			sizeof(sprite2d_vertices),
			sprite2d_vertices,
			GL_STATIC_DRAW
			);

	glBindVertexArray(0);
}

static void Sprite3D_InitModel(ResourcesGL *resources) {
	sprite3d_model.vao = ResourcesGL_GetAvail(resources, vaos);
	sprite3d_model.vbo = ResourcesGL_GetAvail(resources, bos);

	glBindVertexArray(sprite3d_model.vao);
	glBindBuffer(GL_ARRAY_BUFFER, sprite3d_model.vbo);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(SpriteVertex3D), (void *) offsetof(SpriteVertex3D, position));
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(SpriteVertex3D), (void *) offsetof(SpriteVertex3D, uv));
	glEnableVertexAttribArray(1);

	glBufferData(
			GL_ARRAY_BUFFER,
			sizeof(sprite3d_vertices),
			sprite3d_vertices,
			GL_STATIC_DRAW
			);

	glBindVertexArray(0);
}
