#include "engine/Renderer.h"
#include "embed/Shaders.h"

static bool Renderer_InitModelShader(BaseShaderConfig *cfg, ResourcesGL *resources);

bool Renderer_Init(Renderer *renderer, ResourcesGL *resources) {
	bool success = true;

	success &= Renderer_InitModelShader(&renderer->model_shader, resources);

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
