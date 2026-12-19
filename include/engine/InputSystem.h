#ifndef INPUT_SYSTEM_H
#define INPUT_SYSTEM_H

#include "config/EngineConfig.h"
#include "base/ContextSDL.h"

typedef enum InputType {
	INPUTTYPE_NONE = 0,
	INPUTTYPE_KEY,
	INPUTTYPE_MOUSE,
} InputType;

typedef struct InputSystem {
	uint32_t old_input_state;
	uint32_t input_state;
	uint32_t new_input_state;

	uint32_t input_to_keys[INPUTSYSTEM_MAX_INPUTS];
	InputType input_type[INPUTSYSTEM_MAX_INPUTS];

	vec2s mouse_motion;
	vec2s mouse_position;
	vec2s window_size;
} InputSystem;


void InputSystem_AddInput(InputSystem *system, uint32_t id, uint32_t key, InputType type);

void InputSystem_AddInputKey(InputSystem *system, uint32_t id, uint32_t key);

void InputSystem_AddInputMouse(InputSystem *system, uint32_t id, uint32_t key);

void InputSystem_UpdateByEvents(InputSystem *system, ContextSDL *ctx);

void InputSystem_UpdateState(InputSystem *system);

bool InputSystem_GetKey(InputSystem *system, uint32_t id);

bool InputSystem_GetKeyDown(InputSystem *system, uint32_t id);

bool InputSystem_GetKeyUp(InputSystem *system, uint32_t id);

#endif
