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
#define Log_Warning(...) fprintf(stdout, __VA_ARGS__)
#define Log_Error(...) fprintf(stderr, __VA_ARGS__)

// Safe free, checks if x is null before calling free
#define sfree(x) \
	if(x) free(x)

#define maxi(a, b) ((a) > (b) ? (a) : (b))
#define mini(a, b) ((a) < (b) ? (a) : (b))

typedef uint32_t index_t;
typedef uint64_t Tick;

extern fs *global_fs;

#endif
