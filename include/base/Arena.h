#ifndef ARENA_H
#define ARENA_H

#define Arena_Declare(type, name, size) \
	struct {\
		type data[size];\
		size_t len;\
	} name

#define Arena_MaxSize(arena) (sizeof((arena).data) / sizeof((arena).data[0]))
#define Arena_IsEmpty(arena) ((arena).len == 0)
#define Arena_IsFull(arena) ((arena).len == Arena_MaxSize(arena))
#define Arena_Push(arena, new_data) ((arena).data[(arena).len++] = (new_data))
#define Arena_Pop(arena) ((arena).data[--(arena).len])
#define Arena_Front(arena) ((arena).data[0])
#define Arena_Back(arena) ((arena).data[(arena).len - 1])
#define Arena_PushUnitialized(arena) ((arena).data[(arena).len++])
#define Arena_Clear(arena) ((arena).len = 0)

#define Arena_GetIndex(arena, index) ((arena).data[index])

#define Arena_ForEach(ptr, arena) \
	for(ptr = &Arena_Front(arena); ptr < &Arena_Front(arena) + (arena).len; ptr++) 

#endif
