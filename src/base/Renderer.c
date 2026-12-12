#include "base/Renderer.h"
#include "embed/Shaders.h"

static bool Renderer_InitModelShader(BaseShaderConfig *cfg, ResourcesGL *resources);
static bool Renderer_InitMapShader(BaseShaderConfig *cfg, ResourcesGL *resources);

bool Renderer_Init(Renderer *renderer, ResourcesGL *resources) {
	bool success = true;

	success &= Renderer_InitModelShader(&renderer->model_shader, resources);
	success &= Renderer_InitMapShader(&renderer->map_shader, resources);

	renderer->old_view3d = glms_mat4_identity();

	return success;
}

void Renderer_RenderClear(void) {
	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer_RenderPresent(ContextSDL *ctx) {
	SDL_GL_SwapWindow(ctx->window);
}

void Renderer_BeginModelRendering(Renderer *renderer) {
	glUseProgram(renderer->model_shader.id);

	glUniformMatrix4fv(
			renderer->model_shader.u_view,
			1, GL_FALSE,
			&renderer->view3d.raw[0][0]
			);

	glUniformMatrix4fv(
			renderer->model_shader.u_projection,
			1, GL_FALSE,
			&renderer->projection3d.raw[0][0]
			);

	glUniform1i(
			renderer->model_shader.u_diffuse,
			0
			);
}

void Renderer_RenderModel(Renderer *renderer, Model *model, index_t frame, mat4s model_matrix) {
	glUniformMatrix4fv(
			renderer->model_shader.u_model,
			1, GL_FALSE,
			&model_matrix.raw[0][0]
			);

	glActiveTexture(GL_TEXTURE0);
	Model_BindTexture(model);
	Model_DrawFrame(model, frame);
}

void Renderer_BeginMapRendering(Renderer *renderer, Map *map, float lerp) {
	glUseProgram(renderer->map_shader.id);

	glUniformMatrix4fv(
			renderer->map_shader.u_view,
			1, GL_FALSE,
			&renderer->view3d.raw[0][0]
			);

	glUniformMatrix4fv(
			renderer->map_shader.u_old_view,
			1, GL_FALSE,
			&renderer->old_view3d.raw[0][0]
			);

	glUniformMatrix4fv(
			renderer->map_shader.u_projection,
			1, GL_FALSE,
			&renderer->projection3d.raw[0][0]
			);

	glUniform1f(renderer->map_shader.u_lerp, lerp);

	glUniform1i(
			renderer->map_shader.u_diffuse,
			0
			);

	glUniform1i(
			renderer->map_shader.u_lightmap,
			1
			);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D_ARRAY, map->textures);

	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, map->lightmap.texture);
	glBindVertexArray(map->vao);
}

void Renderer_RenderMapModel(Renderer *renderer, const Map *map, size_t model_index, mat4s model_matrix) {
	glUniformMatrix4fv(
			renderer->map_shader.u_model,
			1, GL_FALSE,
			&model_matrix.raw[0][0]
			);

	Map_Draw(map, model_index);
}

static bool Renderer_InitModelShader(BaseShaderConfig *cfg, ResourcesGL *resources) {
	cfg->id = ResourcesGL_GetShaderProgram(resources, model_vs, model_fs);

	if(!cfg->id) {
		return false;
	}

	cfg->u_model = glGetUniformLocation(cfg->id, "u_model");
	cfg->u_view = glGetUniformLocation(cfg->id, "u_view");
	cfg->u_projection = glGetUniformLocation(cfg->id, "u_projection");
	cfg->u_diffuse = glGetUniformLocation(cfg->id, "u_diffuse");

	return true;
}

static bool Renderer_InitMapShader(BaseShaderConfig *cfg, ResourcesGL *resources) {
	cfg->id = ResourcesGL_GetShaderProgram(resources, map_vs, map_fs);

	if(!cfg->id) {
		return false;
	}

	cfg->u_model = glGetUniformLocation(cfg->id, "u_model");
	cfg->u_view = glGetUniformLocation(cfg->id, "u_view");
	cfg->u_old_view = glGetUniformLocation(cfg->id, "u_old_view");
	cfg->u_projection = glGetUniformLocation(cfg->id, "u_projection");

	cfg->u_lerp = glGetUniformLocation(cfg->id, "u_lerp");

	cfg->u_diffuse = glGetUniformLocation(cfg->id, "u_diffuse");
	cfg->u_lightmap = glGetUniformLocation(cfg->id, "u_lightmap");

	return true;
}
