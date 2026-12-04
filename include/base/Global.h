#ifndef ENGINE_GLOBAL_H
#define ENGINE_GLOBAL_H

#include <SDL3/SDL.h>
#include <stdio.h>
#include <glad/glad.h>

#define Log_Print(...) fprintf(stdout, __VA_ARGS__)
#define Log_Error(...) fprintf(stderr, __VA_ARGS__)

#endif
