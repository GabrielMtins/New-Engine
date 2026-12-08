#ifndef ENGINE_GLOBAL_H
#define ENGINE_GLOBAL_H

#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <glad/glad.h>
#include <assert.h>

#include <fs.h>
#include <cglm/struct.h>

#define Log_Print(...) fprintf(stdout, __VA_ARGS__)
#define Log_Error(...) fprintf(stderr, __VA_ARGS__)

#define sfree(x) \
	do { \
		if(x) free(x); \
	} while(0)

typedef uint32_t index_t;
typedef uint8_t * ByteVector;

extern fs *global_fs;

#endif
