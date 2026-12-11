#include "base/StringArena.h"

void StringArena_Free(StringArena *arena) {
	sfree(arena->data);
	sfree(arena->lens);

	arena->data = NULL;
	arena->lens = NULL;

	arena->num_strings = 0;
	arena->size = 0;
	arena->capacity = 0;
}

void StringArena_Init(StringArena *arena, size_t capacity) {
	StringArena_Free(arena);

	arena->data = malloc(capacity);
	arena->lens = malloc(capacity * sizeof(size_t));
	arena->num_strings = 0;
	arena->size = 0;
	arena->capacity = capacity;
}

size_t StringArena_Find(const StringArena *arena, const char *str) {
	return StringArena_FindN(arena, str, strlen(str));
}

size_t StringArena_FindN(const StringArena *arena, const char *str, size_t len) {
	const char *pos = arena->data;

	for(size_t i = 0; i < arena->num_strings; i++) {
		size_t current_len = arena->lens[i];

		if(current_len == len) {
			if(memcmp(pos, str, len) == 0) {
				return (size_t) (pos - arena->data);
			}
		}

		pos += current_len + 1;
	}

	return arena->capacity;
}

size_t StringArena_Insert(StringArena *arena, const char *str) {
	return StringArena_InsertN(arena, str, strlen(str));
}

size_t StringArena_InsertN(StringArena *arena, const char *str, size_t len) {
	size_t index = StringArena_FindN(arena, str, len);

	if(index != arena->capacity) return index;

	if(arena->size + len + 1 > arena->capacity) return arena->capacity;

	arena->lens[arena->num_strings++] = len;
	index = arena->size;

	memcpy(arena->data + index, str, len);
	arena->data[index + len] = '\0';

	arena->size += len + 1;

	return index;
}
