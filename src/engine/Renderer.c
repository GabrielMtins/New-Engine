#include "engine/Renderer.h"
#include "embed/Shaders.h"

static bool Renderer_InitModelShader(BaseShaderConfig *cfg, ResourcesGL *resources);

bool Renderer_Init(Renderer *renderer, ResourcesGL *resources) {
	bool success = true;

	success &= Renderer_InitModelShader(&renderer->model_shader, resources);

	return success;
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
