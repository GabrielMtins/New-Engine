#include "base/Renderer.h"
#include "base/Sprite.h"
#include "embed/Shaders.h"

#define glUniformMat4s(loc, mat) \
	glUniformMatrix4fv( \
			loc, \
			1, GL_FALSE, \
			&(mat).raw[0][0] \
			)

#define glUniformMat3s(loc, mat) \
	glUniformMatrix3fv( \
			loc, \
			1, GL_FALSE, \
			&(mat).raw[0][0] \
			)

#define glUniform(loc, value) _Generic((value), \
		mat3s: glUniformMat3s, \
		float: glUniform1f \
		)(loc, value)

static void Renderer_UpdateProjectionMatrices(Renderer *renderer);
static bool Renderer_InitModelShader(BaseShaderConfig *cfg, ResourcesGL *resources);
static bool Renderer_InitMapShader(BaseShaderConfig *cfg, ResourcesGL *resources);
static bool Renderer_InitSprite3DShader(BaseShaderConfig *cfg, ResourcesGL *resources);
static bool Renderer_InitSprite2DShader(BaseShaderConfig *cfg, ResourcesGL *resources);
static void Renderer_BeginRenderingModel(const Renderer *renderer, float lerp);
static void Renderer_BeginRenderingMap(const Renderer *renderer, float lerp);
static void Renderer_BeginRenderingSprite3D(const Renderer *renderer, float lerp);
static void Renderer_BeginRenderingSprite2D(const Renderer *renderer, float lerp);
static void Renderer_RenderMapObject(const Renderer *renderer, const RenderObject *object);
static void Renderer_RenderModelObject(const Renderer *renderer, const RenderObject *object);
static void Renderer_RenderSprite3DObject(const Renderer *renderer, const RenderObject *object);
static void Renderer_RenderSprite2DObject(const Renderer *renderer, const RenderObject *object);

bool Renderer_Init(Renderer *renderer, ResourcesGL *resources, const Map *map) {
	bool success = true;

	success &= Renderer_InitModelShader(&renderer->model_shader, resources);
	success &= Renderer_InitMapShader(&renderer->map_shader, resources);
	success &= Renderer_InitSprite2DShader(&renderer->sprite2d_shader, resources);
	success &= Renderer_InitSprite3DShader(&renderer->sprite3d_shader, resources);

	renderer->projection_cfg.fov_y = glm_rad(60.0f);
	renderer->projection_cfg.logical_size = (ivec2s) {{400, 300}};
	renderer->old_view3d = glms_mat4_identity();
	renderer->map = map;
	renderer->resources = resources;

	glEnable(GL_BLEND);  
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	return success;
}

void Renderer_RenderClear(Renderer *renderer, ivec2s dimensions) {
	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);

	renderer->mode = RENDEROBJECT_NONE;

	bool update = !glms_ivec2_eqv(renderer->dimensions, dimensions);
	renderer->dimensions = dimensions;

	if(update) {
		Renderer_UpdateProjectionMatrices(renderer);
		glViewport(0, 0, renderer->dimensions.x, renderer->dimensions.y);
	}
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

		case RENDEROBJECT_SPRITE3D:
			Renderer_BeginRenderingSprite3D(renderer, lerp);
			break;

		case RENDEROBJECT_SPRITE2D:
			Renderer_BeginRenderingSprite2D(renderer, lerp);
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

		case RENDEROBJECT_SPRITE3D:
			Renderer_RenderSprite3DObject(renderer, object);
			break;

		case RENDEROBJECT_SPRITE2D:
			Renderer_RenderSprite2DObject(renderer, object);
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

	glUniformMat4s(renderer->model_shader.u_view, renderer->view3d);
	glUniformMat4s(renderer->model_shader.u_projection, renderer->projection3d);

	glUniform1i(renderer->model_shader.u_diffuse, 0);
}

static void Renderer_UpdateProjectionMatrices(Renderer *renderer) {
	renderer->projection3d = glms_perspective(
			renderer->projection_cfg.fov_y,
			(float) renderer->dimensions.x / renderer->dimensions.y,
			0.1f,
			100.0f
			);

	vec2s min = (vec2s) {{0.0f, 0.0f}};
	vec2s max = (vec2s) {{renderer->projection_cfg.logical_size.x, renderer->projection_cfg.logical_size.y}};
	vec2s correction = GLMS_VEC2_ZERO;
	float actual_ratio = (float) renderer->dimensions.x / renderer->dimensions.y;
	float expected_ratio = (float) max.x / max.y;

	if(actual_ratio > expected_ratio) {
		correction.x = (max.y * actual_ratio - max.x) * 0.5f;
	} else {
		correction.y = (max.x / actual_ratio - max.y) * 0.5f;
	}

	min = glms_vec2_sub(min, correction);
	max = glms_vec2_add(max, correction);

	renderer->projection2d = glms_ortho(
			min.x, max.x,
			max.y, min.y,
			-1.0f,
			1.0f
			);
}

static bool Renderer_InitModelShader(BaseShaderConfig *cfg, ResourcesGL *resources) {
	cfg->id = ResourcesGL_CompileShaderProgram(resources, model_vs, model_fs);

	if(!cfg->id) {
		return false;
	}

	ShaderCfg_GetUniform(cfg, u_model);
	ShaderCfg_GetUniform(cfg, u_old_model);
	ShaderCfg_GetUniform(cfg, u_view);
	ShaderCfg_GetUniform(cfg, u_old_view);
	ShaderCfg_GetUniform(cfg, u_projection);
	ShaderCfg_GetUniform(cfg, u_lerp);
	ShaderCfg_GetUniform(cfg, u_diffuse);
	ShaderCfg_GetUniform(cfg, u_color);

	return true;
}

static bool Renderer_InitMapShader(BaseShaderConfig *cfg, ResourcesGL *resources) {
	cfg->id = ResourcesGL_CompileShaderProgram(resources, map_vs, map_fs);

	if(!cfg->id) {
		return false;
	}

	ShaderCfg_GetUniform(cfg, u_model);
	ShaderCfg_GetUniform(cfg, u_old_model);
	ShaderCfg_GetUniform(cfg, u_view);
	ShaderCfg_GetUniform(cfg, u_old_view);
	ShaderCfg_GetUniform(cfg, u_projection);
	ShaderCfg_GetUniform(cfg, u_lerp);
	ShaderCfg_GetUniform(cfg, u_diffuse);
	ShaderCfg_GetUniform(cfg, u_lightmap);

	return true;
}

static bool Renderer_InitSprite3DShader(BaseShaderConfig *cfg, ResourcesGL *resources) {
	cfg->id = ResourcesGL_CompileShaderProgram(resources, sprite3d_vs, sprite3d_fs);

	if(!cfg->id) {
		return false;
	}

	ShaderCfg_GetUniform(cfg, u_model);
	ShaderCfg_GetUniform(cfg, u_old_model);
	ShaderCfg_GetUniform(cfg, u_view);
	ShaderCfg_GetUniform(cfg, u_old_view);
	ShaderCfg_GetUniform(cfg, u_projection);
	ShaderCfg_GetUniform(cfg, u_lerp);
	ShaderCfg_GetUniform(cfg, u_diffuse);
	ShaderCfg_GetUniform(cfg, u_uv_transform);
	ShaderCfg_GetUniform(cfg, u_color);

	return true;
}

static bool Renderer_InitSprite2DShader(BaseShaderConfig *cfg, ResourcesGL *resources) {
	cfg->id = ResourcesGL_CompileShaderProgram(resources, sprite2d_vs, sprite2d_fs);

	if(!cfg->id) {
		return false;
	}

	ShaderCfg_GetUniform(cfg, u_model);
	ShaderCfg_GetUniform(cfg, u_old_model);
	ShaderCfg_GetUniform(cfg, u_projection);
	ShaderCfg_GetUniform(cfg, u_diffuse);
	ShaderCfg_GetUniform(cfg, u_uv_transform);
	ShaderCfg_GetUniform(cfg, u_lerp);

	return true;
}

static void Renderer_BeginRenderingModel(const Renderer *renderer, float lerp) {
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);
	glUseProgram(renderer->model_shader.id);

	glUniformMat4s(renderer->model_shader.u_view, renderer->view3d);
	glUniformMat4s(renderer->model_shader.u_old_view, renderer->old_view3d);
	glUniformMat4s(renderer->model_shader.u_projection, renderer->projection3d);

	glUniform1i(renderer->model_shader.u_diffuse, 0);

	glUniform1f(renderer->model_shader.u_lerp, lerp);
}

static void Renderer_BeginRenderingMap(const Renderer *renderer, float lerp) {
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);
	glUseProgram(renderer->map_shader.id);

	glUniformMat4s(renderer->map_shader.u_view, renderer->view3d);
	glUniformMat4s(renderer->map_shader.u_old_view, renderer->old_view3d);
	glUniformMat4s(renderer->map_shader.u_projection, renderer->projection3d);

	glUniform1f(renderer->map_shader.u_lerp, lerp);
	glUniform1i(renderer->map_shader.u_diffuse, 0);
	glUniform1i(renderer->map_shader.u_lightmap, 1);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D_ARRAY, renderer->map->textures);

	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, renderer->map->lightmap.texture);

	glBindVertexArray(renderer->map->vao);
}

static void Renderer_BeginRenderingSprite3D(const Renderer *renderer, float lerp) {
	glEnable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);
	glUseProgram(renderer->sprite3d_shader.id);
	glUniform1i(renderer->sprite3d_shader.u_diffuse, 0);
	glUniform1f(renderer->sprite3d_shader.u_lerp, lerp);

	glUniformMat4s(renderer->sprite3d_shader.u_projection, renderer->projection3d);
	glUniformMat4s(renderer->sprite3d_shader.u_view, renderer->view3d);
	glUniformMat4s(renderer->sprite3d_shader.u_old_view, renderer->old_view3d);

	glBindVertexArray(Sprite3D_GetModel()->vao);
}

static void Renderer_BeginRenderingSprite2D(const Renderer *renderer, float lerp) {
	glDisable(GL_CULL_FACE);
	glDisable(GL_DEPTH_TEST);
	glUseProgram(renderer->sprite2d_shader.id);
	glUniform1i(renderer->sprite2d_shader.u_diffuse, 0);
	glUniform1f(renderer->sprite2d_shader.u_lerp, lerp);

	glUniformMat4s(renderer->sprite2d_shader.u_projection, renderer->projection2d);

	glBindVertexArray(Sprite2D_GetModel()->vao);
}

static void Renderer_RenderMapObject(const Renderer *renderer, const RenderObject *object) {
	glUniformMat4s(renderer->map_shader.u_old_model, object->old_model_matrix);

	glUniformMat4s(renderer->map_shader.u_model, object->model_matrix);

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

	glUniformMat4s(renderer->model_shader.u_model, object->model_matrix);
	glUniformMat4s(renderer->model_shader.u_old_model, object->old_model_matrix);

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
			Arena_Get(model->frame_vertex_start, object->res_model.frame),
			Arena_Get(model->frame_num_vertices, object->res_model.frame)
			);
}

static void Renderer_RenderSprite3DObject(const Renderer *renderer, const RenderObject *object) {
	const SpriteBatch *batch = &Arena_Get(
			renderer->resources->sprite_batches,
			object->sprite3d.id
			);

	glUniformMat4s(renderer->sprite3d_shader.u_model, object->model_matrix);
	glUniformMat4s(renderer->sprite3d_shader.u_old_model, object->old_model_matrix);
	glUniformMat3s(renderer->sprite3d_shader.u_uv_transform, SpriteBatch_GetUVMatrix(batch, object->sprite3d.cell));

	glUniform3f(renderer->sprite3d_shader.u_color, object->sprite3d.color.r, object->sprite3d.color.g, object->sprite3d.color.b);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, batch->texture);

	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
}

static void Renderer_RenderSprite2DObject(const Renderer *renderer, const RenderObject *object) {
	const SpriteBatch *batch = &Arena_Get(
			renderer->resources->sprite_batches,
			object->sprite2d.id
			);

	glUniformMat3s(renderer->sprite2d_shader.u_model, Sprite2D_GetPositionMatrix(batch, object->sprite2d.position));
	glUniformMat3s(renderer->sprite2d_shader.u_old_model, Sprite2D_GetPositionMatrix(batch, object->sprite2d.old_position));
	glUniformMat3s(renderer->sprite2d_shader.u_uv_transform, SpriteBatch_GetUVMatrix(batch, object->sprite2d.cell));

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, batch->texture);

	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
}
