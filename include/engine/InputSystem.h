#ifndef INPUT_SYSTEM_H
#define INPUT_SYSTEM_H

#include "config/EngineConfig.h"
#include "base/ContextSDL.h"

typedef enum InputType {
	INPUTTYPE_NONE = 0,
	INPUTTYPE_KEY,
	INPUTTYPE_MOUSE,
} InputType;

void Input_AddInput(uint32_t id, uint32_t key, InputType type);

void Input_AddInputKey(uint32_t id, uint32_t key);

void Input_AddInputMouse(uint32_t id, uint32_t key);

void Input_UpdateByEvents(ContextSDL *ctx);

void Input_UpdateState(void);

bool Input_GetKey(uint32_t id);

bool Input_GetKeyDown(uint32_t id);

bool Input_GetKeyUp(uint32_t id);

vec2s Input_GetMouseMotion(void);

#endif
