#ifndef STRING_ARENA_H
#define STRING_ARENA_H

#include "base/Global.h"

// STRING ARENA HEADER
//
// This is a header for a list of strings.
//
// Use StringArena_Insert() to insert an arena to the header and it returns its
// position. If the string is already on the string arena, it will return that
// position instead.
//
// This is useful to compare strings fast: you can just compare the positions of
// both string in the string arena.

typedef struct StringArena {
	char *data;
	size_t *lens;

	size_t num_strings;
	size_t size;
	size_t capacity;
} StringArena;

void StringArena_Init(StringArena *arena, size_t capacity);

void StringArena_Free(StringArena *arena);

size_t StringArena_Find(const StringArena *arena, const char *str);

size_t StringArena_FindN(const StringArena *arena, const char *str, size_t len);

size_t StringArena_Insert(StringArena *arena, const char *str);

size_t StringArena_InsertN(StringArena *arena, const char *str, size_t len);

#endif
