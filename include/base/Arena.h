#ifndef ARENA_H
#define ARENA_H

#include <string.h>
#include <stddef.h>
#include <stdlib.h>

#define Arena_DeclareArenaType(basetype, name, size) \
	typedef struct name { \
		basetype data[size]; \
		size_t len; \
	} name

#define Arena_Declare(basetype, name, size) \
	struct {\
		basetype data[size];\
		size_t len;\
	} name

#define Arena_Size(arena) ((arena).len)
#define Arena_ByteSize(arena) (sizeof((arena).data[0]) * (arena).len)
#define Arena_MaxSize(arena) (sizeof((arena).data) / sizeof((arena).data[0]))
#define Arena_AvailableSpace(arena) (Arena_MaxSize(arena) - (arena).len)
#define Arena_IsEmpty(arena) ((arena).len == 0)
#define Arena_IsFull(arena) ((arena).len == Arena_MaxSize(arena))
#define Arena_IncreaseSizeExpr(arena) (Arena_IsFull(arena) ? ((arena).len - 1) : (arena).len++)
#define Arena_Push(arena, new_data) ((arena).data[Arena_IncreaseSizeExpr(arena)] = (new_data))
#define Arena_Pop(arena) ((arena).data[Arena_IsFull(arena) ? 0 : --(arena).len])
#define Arena_Front(arena) ((arena).data[0])
#define Arena_Back(arena) ((arena).data[(arena).len - 1])
#define Arena_PushUnitialized(arena) ((arena).data[Arena_IncreaseSizeExpr(arena)])
#define Arena_Clear(arena) ((arena).len = 0)

#define Arena_Get(arena, index) ((arena).data[index])

#define Arena_ForEach(ptr, arena) \
	for(ptr = (arena).data; ptr < (arena).data + (arena).len; ptr++) 

#define Arena_PushArray(arena, arr, size) memcpy((arena).data + ((arena).len += size) - size, arr, size * sizeof((arena).data[0]));

#define Arena_ReadFromFile(file, arena, size) \
	do { \
		if(size == 0) break; \
		assert((arena).len + (size) <= Arena_MaxSize(arena)); \
		fs_file_read(file, (arena).data + (arena).len, (size) * sizeof((arena).data[0]), NULL); \
		(arena).len += size; \
	} while(0)

#define Arena_CleanReadFromFile(file, arena, size) \
	do { \
		(arena).len = 0; \
		Arena_ReadFromFile(file, arena, size); \
	} while(0)

#define Arena_PushZero(arena) \
	do { \
		Arena_PushUnitialized(arena); \
		memset(&Arena_Back(arena), 0, sizeof((arena).data[0])); \
	} while(0)

#define Arena_Sort(arena, cmp) \
	do { \
		if(Arena_IsEmpty(arena)) break; \
		qsort((arena).data, (arena).len, sizeof((arena).data[0]), cmp); \
	} while(0)

#endif
