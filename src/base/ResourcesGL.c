#include "base/ResourcesGL.h"

#include <stb_image.h>

static GLuint ResourcesGL_CreateShader(int type, const char *src);

bool ResourcesGL_Init(ResourcesGL *resources) {
	glGenVertexArrays(RESOURCES_MAX_VAOS, resources->vaos);

	if(glGetError() != GL_NO_ERROR) {
		Log_Error("[ResourcesGL] Failed to create VAOs.\n");
		return false;
	}
	
	Log_Print("[ResourcesGL] Created VAOs.\n");

	glGenBuffers(RESOURCES_MAX_VBOS, resources->vbos);

	if(glGetError() != GL_NO_ERROR) {
		Log_Error("[ResourcesGL] Failed to create VBOs.\n");
		return false;
	}

	Log_Print("[ResourcesGL] Created VBOs.\n");

	glGenTextures(RESOURCES_MAX_TEXTURES, resources->textures);

	if(glGetError() != GL_NO_ERROR) {
		Log_Error("[ResourcesGL] Failed to create textures.\n");
		return false;
	}

	Log_Print("[ResourcesGL] Created textures.\n");

	resources->num_textures = 0;
	resources->num_vaos = 0;
	resources->num_vbos = 0;
	resources->num_shaders = 0;

	return true;
}

GLuint ResourcesGL_GetAvailVAO(ResourcesGL *resources) {
	assert(resources->num_vaos != RESOURCES_MAX_VAOS);

	return resources->vaos[resources->num_vaos++];
}

GLuint ResourcesGL_GetAvailVBO(ResourcesGL *resources) {
	assert(resources->num_vbos != RESOURCES_MAX_VBOS);

	return resources->vbos[resources->num_vbos++];
}

GLuint ResourcesGL_GetAvailTexture(ResourcesGL *resources) {
	assert(resources->num_textures != RESOURCES_MAX_TEXTURES);

	return resources->textures[resources->num_textures++];
}

GLuint ResourcesGL_LoadTextureFromMem(ResourcesGL *resources, const void *data, size_t size) {
	int w, h;
	unsigned char *rgba_data = stbi_load_from_memory(data, size, &w, &h, NULL, 4);

	if(!rgba_data) {
		return 0;
	}

	GLuint texture = ResourcesGL_GetAvailTexture(resources);

	glBindTexture(GL_TEXTURE_2D, texture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	glTexImage2D(
			GL_TEXTURE_2D,
			0,
			GL_RGBA,
			w, h,
			0,
			GL_RGBA,
			GL_UNSIGNED_BYTE,
			rgba_data
			);

	glBindTexture(GL_TEXTURE_2D, 0);

	stbi_image_free(rgba_data);

	return texture;
}

GLuint ResourcesGL_GetShaderProgram(ResourcesGL *resources, const char *vertex_src, const char *frag_src) {
	assert(resources->num_shaders != RESOURCES_MAX_SHADERS);

	GLuint vertex = ResourcesGL_CreateShader(GL_VERTEX_SHADER, vertex_src);
	GLuint fragment = ResourcesGL_CreateShader(GL_FRAGMENT_SHADER, frag_src);

	assert(vertex != 0 && fragment != 0);

	GLuint program = glCreateProgram();

	assert(program != 0 && "[ResourcesGL] Failed to create program.");

	int success;

	glAttachShader(program, vertex);
	glAttachShader(program, fragment);
	glLinkProgram(program);
	glGetProgramiv(program, GL_LINK_STATUS, &success);

	if(!success) {
		char info[512];
		glGetProgramInfoLog(program, sizeof(info), NULL, info);
		Log_Error("[ResourcesGL] Failed to link shader:\n%s\n", info);
		abort();
	}

	return (resources->shaders[resources->num_shaders++] = program);
}

void ResourcesGL_Destroy(ResourcesGL *resources) {
	glDeleteVertexArrays(RESOURCES_MAX_VAOS, resources->vaos);
	glDeleteBuffers(RESOURCES_MAX_VBOS, resources->vbos);
	glDeleteTextures(RESOURCES_MAX_TEXTURES, resources->textures);

	for(size_t i = 0; i < resources->num_shaders; i++) {
		glDeleteProgram(resources->shaders[i]);
	}
}

static GLuint ResourcesGL_CreateShader(int type, const char *src) {
	GLuint shader = glCreateShader(type);
	int success;

	if(shader == 0) {
		Log_Error("[ResourcesGL] Failed to create shader.\n");
	}

	glShaderSource(shader, 1, &src, NULL);
	glCompileShader(shader);

	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

	if(!success) {
		char log[512];
		glGetShaderInfoLog(shader, sizeof(log), NULL, log);

		Log_Error("[ResourcesGL] Compilation failed:\n %s\n", log);
		glDeleteShader(shader);

		return 0;
	}

	return shader;
}
