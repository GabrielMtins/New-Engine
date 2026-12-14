#include "base/Renderer.h"
#include "embed/Shaders.h"

static bool Renderer_InitModelShader(BaseShaderConfig *cfg, ResourcesGL *resources);
static bool Renderer_InitMapShader(BaseShaderConfig *cfg, ResourcesGL *resources);
static void Renderer_BeginRenderingModel(const Renderer *renderer, float lerp);
static void Renderer_BeginRenderingMap(const Renderer *renderer, float lerp);
static void Renderer_RenderMapObject(const Renderer *renderer, const RenderObject *object);
static void Renderer_RenderModelObject(const Renderer *renderer, const RenderObject *object);

bool Renderer_Init(Renderer *renderer, ResourcesGL *resources, const Map *map) {
	bool success = true;

	success &= Renderer_InitModelShader(&renderer->model_shader, resources);
	success &= Renderer_InitMapShader(&renderer->map_shader, resources);

	renderer->old_view3d = glms_mat4_identity();
	renderer->map = map;
	renderer->resources = resources;

	return success;
}

void Renderer_RenderClear(Renderer *renderer) {
	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	renderer->mode = RENDEROBJECT_NONE;
}

void Renderer_BeginRenderingMode(Renderer *renderer, RenderObjectType mode, float lerp) {
	if(renderer->mode == mode) return;

	renderer->mode = mode;

	switch(mode) {
		case RENDEROBJECT_MODEL:
			Renderer_BeginRenderingModel(renderer, lerp);
			break;

		case RENDEROBJECT_MAP:
			Renderer_BeginRenderingMap(renderer, lerp);
			break;

		default:
			break;
	}
}

void Renderer_RenderObject(const Renderer *renderer, const RenderObject *object) {
	switch(object->type) {
		case RENDEROBJECT_MODEL:
			Renderer_RenderModelObject(renderer, object);
			break;

		case RENDEROBJECT_MAP:
			Renderer_RenderMapObject(renderer, object);
			break;

		default:
			break;
	}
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


static bool Renderer_InitModelShader(BaseShaderConfig *cfg, ResourcesGL *resources) {
	cfg->id = ResourcesGL_GetShaderProgram(resources, model_vs, model_fs);

	if(!cfg->id) {
		return false;
	}

	cfg->u_model = glGetUniformLocation(cfg->id, "u_model");
	cfg->u_old_model = glGetUniformLocation(cfg->id, "u_old_model");
	cfg->u_view = glGetUniformLocation(cfg->id, "u_view");
	cfg->u_old_view = glGetUniformLocation(cfg->id, "u_old_view");
	cfg->u_projection = glGetUniformLocation(cfg->id, "u_projection");

	cfg->u_lerp = glGetUniformLocation(cfg->id, "u_lerp");

	cfg->u_diffuse = glGetUniformLocation(cfg->id, "u_diffuse");

	cfg->u_color = glGetUniformLocation(cfg->id, "u_color");

	return true;
}

static bool Renderer_InitMapShader(BaseShaderConfig *cfg, ResourcesGL *resources) {
	cfg->id = ResourcesGL_GetShaderProgram(resources, map_vs, map_fs);

	if(!cfg->id) {
		return false;
	}

	cfg->u_model = glGetUniformLocation(cfg->id, "u_model");
	cfg->u_old_model = glGetUniformLocation(cfg->id, "u_old_model");
	cfg->u_view = glGetUniformLocation(cfg->id, "u_view");
	cfg->u_old_view = glGetUniformLocation(cfg->id, "u_old_view");
	cfg->u_projection = glGetUniformLocation(cfg->id, "u_projection");

	cfg->u_lerp = glGetUniformLocation(cfg->id, "u_lerp");

	cfg->u_diffuse = glGetUniformLocation(cfg->id, "u_diffuse");
	cfg->u_lightmap = glGetUniformLocation(cfg->id, "u_lightmap");

	return true;
}

static void Renderer_BeginRenderingModel(const Renderer *renderer, float lerp) {
	glUseProgram(renderer->model_shader.id);

	glUniformMatrix4fv(
			renderer->model_shader.u_view,
			1, GL_FALSE,
			&renderer->view3d.raw[0][0]
			);

	glUniformMatrix4fv(
			renderer->model_shader.u_old_view,
			1, GL_FALSE,
			&renderer->old_view3d.raw[0][0]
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

	glUniform1f(renderer->model_shader.u_lerp, lerp);
}

static void Renderer_BeginRenderingMap(const Renderer *renderer, float lerp) {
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
	glBindTexture(GL_TEXTURE_2D_ARRAY, renderer->map->textures);

	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, renderer->map->lightmap.texture);

	glBindVertexArray(renderer->map->vao);
}

static void Renderer_RenderMapObject(const Renderer *renderer, const RenderObject *object) {
	glUniformMatrix4fv(
			renderer->map_shader.u_old_model,
			1, GL_FALSE,
			&object->old_model_matrix.raw[0][0]
			);

	glUniformMatrix4fv(
			renderer->map_shader.u_model,
			1, GL_FALSE,
			&object->model_matrix.raw[0][0]
			);

	size_t offset, num_indices;

	Map_GetDrawIndices(renderer->map, object->map_model_id, &offset, &num_indices);

	glDrawElements(
			GL_TRIANGLES,
			num_indices,
			GL_UNSIGNED_INT,
			(const void *) offset
			);
}

static void Renderer_RenderModelObject(const Renderer *renderer, const RenderObject *object) {
	const Model *model = &Arena_Get(
			renderer->resources->models,
			object->res_model.id
			);

	glUniformMatrix4fv(
			renderer->model_shader.u_model,
			1, GL_FALSE,
			&object->model_matrix.raw[0][0]
			);

	glUniformMatrix4fv(
			renderer->model_shader.u_old_model,
			1, GL_FALSE,
			&object->old_model_matrix.raw[0][0]
			);

	glUniform3f(
			renderer->model_shader.u_color,
			object->res_model.color.x,
			object->res_model.color.y,
			object->res_model.color.z
			);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, model->texture);

	glBindVertexArray(model->vao);
	glDrawArrays(
			GL_TRIANGLES,
			object->res_model.frame * model->num_vertices,
			model->num_vertices
			);
}
