#include "base/Sprite.h"

typedef struct SpriteVertex2D {
	vec2s position;
	vec2s uv;
} SpriteVertex2D;

static const SpriteVertex2D sprite_vertices_2d[] = {
	{{{0.0f, 1.0f}}, {{0.0f, 1.0f}}},
	{{{1.0f, 0.0f}}, {{1.0f, 0.0f}}},
	{{{0.0f, 0.0f}}, {{0.0f, 0.0f}}},

	{{{0.0f, 1.0f}}, {{0.0f, 1.0f}}},
	{{{1.0f, 1.0f}}, {{1.0f, 1.0f}}},
	{{{1.0f, 0.0f}}, {{1.0f, 0.0f}}},
};

static SpriteModel sprite_model_2d = {0};

static void Sprite_InitModel2D(ResourcesGL *resources);

void Sprite_InitModels(ResourcesGL *resources) {
	Sprite_InitModel2D(resources);
}

const SpriteModel * Sprite_GetModel2D(void) {
	return &sprite_model_2d;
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

mat3s SpriteBatch_GetPositionMatrix(const SpriteBatch *batch, vec2s position) {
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

static void Sprite_InitModel2D(ResourcesGL *resources) {
	sprite_model_2d.vao = ResourcesGL_GetAvail(resources, vaos);
	sprite_model_2d.vbo = ResourcesGL_GetAvail(resources, bos);

	glBindVertexArray(sprite_model_2d.vao);
	glBindBuffer(GL_ARRAY_BUFFER, sprite_model_2d.vbo);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(SpriteVertex2D), (void *) offsetof(SpriteVertex2D, position));
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(SpriteVertex2D), (void *) offsetof(SpriteVertex2D, uv));
	glEnableVertexAttribArray(1);

	glBufferData(
			GL_ARRAY_BUFFER,
			sizeof(sprite_vertices_2d),
			sprite_vertices_2d,
			GL_STATIC_DRAW
			);

	glBindVertexArray(0);
}
