#ifndef ARENA_H
#define ARENA_H

#include <string.h>

#define Arena_DeclareArenaType(type, basetype, size) \
	typedef struct type { \
		basetype data[size]; \
		size_t len; \
	} type;

#define Arena_Declare(type, name, size) \
	struct {\
		type data[size];\
		size_t len;\
	} name

#define Arena_MaxSize(arena) (sizeof((arena).data) / sizeof((arena).data[0]))
#define Arena_AvailableSpace(arena) (Arena_MaxSize(arena) - (arena).len)
#define Arena_IsEmpty(arena) ((arena).len == 0)
#define Arena_IsFull(arena) ((arena).len == Arena_MaxSize(arena))
#define Arena_Push(arena, new_data) (Arena_IsFull(arena) ? (new_data) : ((arena).data[(arena).len++] = (new_data)))
#define Arena_Pop(arena) (Arena_IsEmpty(arena) ? Arena_Front(arena) : ((arena).data[--(arena).len]))
#define Arena_Front(arena) ((arena).data[0])
#define Arena_Back(arena) ((arena).data[(arena).len - 1])
#define Arena_PushUnitialized(arena) (Arena_IsFull(arena) ? Arena_Back(arena) : ((arena).data[(arena).len++]))
#define Arena_Clear(arena) ((arena).len = 0)

#define Arena_Get(arena, index) ((arena).data[index])

#define Arena_ForEach(ptr, arena) \
	for(ptr = (arena).data; ptr < (arena).data + (arena).len; ptr++) 

#define Arena_PushArray(arena, arr, size) \
	do { \
		memcpy((arena).data + (arena).len, arr, size * sizeof((arena).data[0])); \
		(arena).len += size; \
	} while(0)

#endif
