#include "base/StringArena.h"

#include <stb_ds.h>

void StringArena_Free(StringArena *arena) {
	arrfree(arena->data);
	arrfree(arena->lens);

	arena->data = NULL;
	arena->lens = NULL;
}

void StringArena_Init(StringArena *arena) {
	StringArena_Free(arena);

	StringArena_Insert(arena, "NULL");
}

bool StringArena_Find(const StringArena *arena, const char *str, StringArenaIndex *offset) {
	return StringArena_FindN(arena, str, strlen(str), offset);
}

bool StringArena_FindN(const StringArena *arena, const char *str, size_t len, StringArenaIndex *offset) {
	const char *pos = arena->data;

	size_t num_strings = arrlen(arena->lens);

	for(size_t i = 0; i < num_strings; i++) {
		size_t current_len = arena->lens[i];

		if(current_len == len) {
			if(memcmp(pos, str, len) == 0) {
				*offset = (StringArenaIndex) (pos - arena->data);
				return true;
			}
		}

		pos += current_len + 1;
	}

	return false;
}

size_t StringArena_Insert(StringArena *arena, const char *str) {
	return StringArena_InsertN(arena, str, strlen(str));
}

size_t StringArena_InsertN(StringArena *arena, const char *str, size_t len) {
	StringArenaIndex offset;

	if(StringArena_FindN(arena, str, len, &offset)) {
		return offset;
	}

	offset = arrlen(arena->data);

	arrpush(arena->lens, len);

	for(size_t i = 0; i < len; i++) arrpush(arena->data, str[i]);

	arrpush(arena->data, '\0');

	return offset;
}

const char * StringArena_Get(const StringArena *arena, size_t offset) {
	return arena->data + offset;
}
