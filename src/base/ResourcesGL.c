#include "base/ResourcesGL.h"

#include <stb_image.h>

static GLuint ResourcesGL_CreateShader(int type, const char *src);

bool ResourcesGL_Init(ResourcesGL *resources) {
	glGenVertexArrays(RESOURCES_MAX_VAOS, resources->vaos.data);

	if(glGetError() != GL_NO_ERROR) {
		Log_Error("[ResourcesGL] Failed to create VAOs.\n");
		return false;
	}
	
	Log_Print("[ResourcesGL] Created VAOs.\n");

	glGenBuffers(RESOURCES_MAX_BOS, resources->bos.data);

	if(glGetError() != GL_NO_ERROR) {
		Log_Error("[ResourcesGL] Failed to create VBOs.\n");
		return false;
	}

	Log_Print("[ResourcesGL] Created VBOs.\n");

	glGenTextures(RESOURCES_MAX_TEXTURES, resources->textures.data);

	if(glGetError() != GL_NO_ERROR) {
		Log_Error("[ResourcesGL] Failed to create textures.\n");
		return false;
	}

	Log_Print("[ResourcesGL] Created textures.\n");

	return true;
}

void * ResourcesGL_LoadImageFromFile(const char *filename, int *w, int *h, int channels) {
	void *file_data;
	size_t file_data_size;

	int res = fs_file_open_and_read(
			global_fs,
			filename,
			FS_FORMAT_BINARY,
			&file_data,
			&file_data_size
			);

	if(res != FS_SUCCESS) {
		Log_Error("[ResourcesGL] Failed to load file: %s\n", filename);
	}

	void *image = stbi_load_from_memory(
			file_data,
			file_data_size,
			w, h, NULL,
			channels
			);

	fs_free(file_data, NULL);

	if(image == NULL) {
		Log_Error("[ResourcesGL] Failed to load image content: %s\n", filename);
	}

	return image;
}

void * ResourcesGL_LoadImageFromMem(const void *data, size_t size, int *w, int *h, int channels) {
	return stbi_load_from_memory(
			data,
			size,
			w, h, NULL,
			channels
			);
}

bool ResourcesGL_LoadTextureFromFile(GLuint texture, const char *filename) {
	int w, h;
	void *image_data = ResourcesGL_LoadImageFromFile(filename, &w, &h, 4);

	if(image_data == NULL) return false;

	ResourcesGL_SetTextureRGBAData(texture, image_data, w, h);

	free(image_data);
	return true;
}

bool ResourcesGL_LoadTextureFromMem(GLuint texture, const void *data, size_t size) {
	int w, h;
	unsigned char *rgba_data = stbi_load_from_memory(data, size, &w, &h, NULL, 4);

	if(!rgba_data) {
		return false;
	}

	ResourcesGL_SetTextureRGBAData(texture, rgba_data, w, h);

	stbi_image_free(rgba_data);

	return true;
}

void ResourcesGL_SetTextureRGBData(GLuint texture, const void *data, size_t width, size_t height) {
	glBindTexture(GL_TEXTURE_2D, texture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	glTexImage2D(
			GL_TEXTURE_2D,
			0,
			GL_RGB,
			width, height,
			0,
			GL_RGB,
			GL_UNSIGNED_BYTE,
			data
			);

	glGenerateMipmap(GL_TEXTURE_2D);

	glBindTexture(GL_TEXTURE_2D, 0);
}

void ResourcesGL_SetTextureRGBAData(GLuint texture, const void *data, size_t width, size_t height) {
	glBindTexture(GL_TEXTURE_2D, texture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	glTexImage2D(
			GL_TEXTURE_2D,
			0,
			GL_RGBA,
			width, height,
			0,
			GL_RGBA,
			GL_UNSIGNED_BYTE,
			data
			);

	glGenerateMipmap(GL_TEXTURE_2D);

	glBindTexture(GL_TEXTURE_2D, 0);
}

void ResourcesGL_SetTextureModeNearest(GLuint texture) {
	glBindTexture(GL_TEXTURE_2D, texture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void ResourcesGL_SetTextureModeLinear(GLuint texture) {
	glBindTexture(GL_TEXTURE_2D, texture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

GLuint ResourcesGL_CompileShaderProgram(ResourcesGL *resources, const char *vertex_src, const char *frag_src) {
	assert(!Arena_IsFull(resources->shaders));

	GLuint vertex = ResourcesGL_CreateShader(GL_VERTEX_SHADER, vertex_src);
	GLuint fragment = ResourcesGL_CreateShader(GL_FRAGMENT_SHADER, frag_src);

	if(!vertex) {
		Log_Error("[ResourcesGL] Failed to compile vertex shader.\n");
		return 0;
	}

	if(!fragment) {
		Log_Error("[ResourcesGL] Failed to compile fragment shader.\n");
		return 0;
	}

	GLuint program = glCreateProgram();

	if(!program) {
		return 0;
	}

	int success;

	glAttachShader(program, vertex);
	glAttachShader(program, fragment);
	glLinkProgram(program);
	glGetProgramiv(program, GL_LINK_STATUS, &success);

	if(!success) {
		char info[512];
		glGetProgramInfoLog(program, sizeof(info), NULL, info);
		Log_Error("[ResourcesGL] Failed to link shader:\n%s\n", info);

		return 0;
	}

	return Arena_Push(resources->shaders, program);
}

void ResourcesGL_Destroy(ResourcesGL *resources) {
	glDeleteVertexArrays(Arena_MaxSize(resources->vaos), resources->vaos.data);
	glDeleteBuffers(Arena_MaxSize(resources->bos), resources->bos.data);
	glDeleteTextures(Arena_MaxSize(resources->textures), resources->textures.data);

	GLuint *program;

	Arena_ForEach(program, resources->shaders) {
		glDeleteProgram(*program);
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
