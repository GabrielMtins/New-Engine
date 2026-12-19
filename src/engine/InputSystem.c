#include "engine/InputSystem.h"
#include "engine/Game.h"

static void InputSystem_UpdateKey(InputSystem *system, uint32_t id);

void InputSystem_AddInput(InputSystem *system, uint32_t id, uint32_t key, InputType type) {
	system->input_type[id] = type;
	system->input_to_keys[id] = key;
}

void InputSystem_AddInputKey(InputSystem *system, uint32_t id, uint32_t key) {
	InputSystem_AddInput(system, id, key, INPUTTYPE_KEY);
}

void InputSystem_AddInputMouse(InputSystem *system, uint32_t id, uint32_t key) {
	InputSystem_AddInput(system, id, key, INPUTTYPE_MOUSE);
}

void InputSystem_UpdateByEvents(InputSystem *system, ContextSDL *ctx) {
	system->mouse_motion = ctx->mouse_motion;
	system->window_size = (vec2s){{ctx->dimensions.x, ctx->dimensions.y}};
	SDL_GetMouseState(&system->mouse_position.x, &system->mouse_position.y);

	for(size_t i = 0; i < INPUTSYSTEM_MAX_INPUTS; i++) {
		InputSystem_UpdateKey(system, i);
	}
}

void InputSystem_UpdateState(InputSystem *system) {
	system->old_input_state = system->input_state;
	system->input_state = system->new_input_state;
}

bool InputSystem_GetKey(InputSystem *system, uint32_t id) {
	return (system->input_state & (1 << id));
}

bool InputSystem_GetKeyDown(InputSystem *system, uint32_t id) {
	return (system->input_state & (1 << id)) && !(system->old_input_state & (1 << id));
}

bool InputSystem_GetKeyUp(InputSystem *system, uint32_t id) {
	return !(system->input_state & (1 << id)) && (system->old_input_state & (1 << id));
}

static void InputSystem_UpdateKey(InputSystem *system, uint32_t id) {
	const bool *keys = SDL_GetKeyboardState(NULL);
	unsigned int mouse_flags = SDL_GetMouseState(NULL, NULL);
	
	bool down = false;

	switch(system->input_type[id]) {
		case INPUTTYPE_NONE:
			break;

		case INPUTTYPE_KEY:
			down = keys[system->input_to_keys[id]];
			break;

		case INPUTTYPE_MOUSE:
			down = mouse_flags & SDL_BUTTON_MASK(system->input_to_keys[id]);
			break;
	}

	system->new_input_state &= ~(1 << id);

	if(down) {
		system->new_input_state |= (1 << id);
	}
}
