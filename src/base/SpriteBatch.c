#include "base/SpriteBatch.h"

bool SpriteBatch_Load(SpriteBatch *batch, ResourcesGL *resources, const char *filename, size_t cell_width, size_t cell_height) {
	if(!batch->texture) {
		batch->texture = ResourcesGL_GetAvail(resources, textures);
	}

	int w, h;

	void *image = ResourcesGL_LoadImageFromFile(filename, &w, &h, 4);

	if(!image) {
		return false;
	}

	batch->norm_cell_width = (float) cell_width / w;
	batch->norm_cell_height = (float) cell_height / h;

	batch->num_cells_x = w / cell_width;

	ResourcesGL_SetTextureRGBAData(batch->texture, image, w, h);

	return true;
}

mat3s SpriteBatch_GetUVTransform(const SpriteBatch *batch, size_t cell) {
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
