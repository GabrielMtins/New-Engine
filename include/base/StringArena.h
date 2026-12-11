#ifndef STRING_ARENA_H
#define STRING_ARENA_H

#include "base/Global.h"

// STRING ARENA HEADER
//
// This is a header for a list of strings.
//
// Use StringArena_Insert() to insert an arena to the header and it returns its
// position. If the string is already on the string arena, it will return that
// position instead. So there are no duplicates.
//
// This is useful to compare strings fast: you can just compare the positions of
// both string in the string arena.

typedef uint32_t StringArenaIndex;

typedef struct StringArena {
	char *data;
	size_t *lens;
} StringArena;

// TODO: change everything to StringArenaIndex

void StringArena_Init(StringArena *arena);

void StringArena_Free(StringArena *arena);

bool StringArena_Find(const StringArena *arena, const char *str, size_t *offset);

bool StringArena_FindN(const StringArena *arena, const char *str, size_t len, size_t *offset);

size_t StringArena_Insert(StringArena *arena, const char *str);

size_t StringArena_InsertN(StringArena *arena, const char *str, size_t len);

const char * StringArena_Get(const StringArena *arena, size_t offset);

#endif
