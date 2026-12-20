#include "engine/InputSystem.h"
#include "engine/Game.h"

struct {
	uint32_t old_input_state;
	uint32_t input_state;
	uint32_t new_input_state;

	uint32_t input_to_keys[INPUTSYSTEM_MAX_INPUTS];
	InputType input_type[INPUTSYSTEM_MAX_INPUTS];

	vec2s mouse_motion;
	vec2s mouse_position;
	vec2s window_size;
} input_context;

static void Input_UpdateKey(uint32_t id);

void Input_AddInput(uint32_t id, uint32_t key, InputType type) {
	input_context.input_type[id] = type;
	input_context.input_to_keys[id] = key;
}

void Input_AddInputKey(uint32_t id, uint32_t key) {
	Input_AddInput(id, key, INPUTTYPE_KEY);
}

void Input_AddInputMouse(uint32_t id, uint32_t key) {
	Input_AddInput(id, key, INPUTTYPE_MOUSE);
}

void Input_UpdateByEvents(ContextSDL *ctx) {
	input_context.mouse_motion = ctx->mouse_motion;
	input_context.window_size = (vec2s){{ctx->dimensions.x, ctx->dimensions.y}};
	SDL_GetMouseState(&input_context.mouse_position.x, &input_context.mouse_position.y);

	for(size_t i = 0; i < INPUTSYSTEM_MAX_INPUTS; i++) {
		Input_UpdateKey(i);
	}
}

void Input_UpdateState(void) {
	input_context.old_input_state = input_context.input_state;
	input_context.input_state = input_context.new_input_state;
}

bool Input_GetKey(uint32_t id) {
	return (input_context.input_state & (1 << id));
}

bool Input_GetKeyDown(uint32_t id) {
	return (input_context.input_state & (1 << id)) && !(input_context.old_input_state & (1 << id));
}

bool Input_GetKeyUp(uint32_t id) {
	return !(input_context.input_state & (1 << id)) && (input_context.old_input_state & (1 << id));
}

vec2s Input_GetMouseMotion(void) {
	return input_context.mouse_motion;
}

static void Input_UpdateKey(uint32_t id) {
	const bool *keys = SDL_GetKeyboardState(NULL);
	unsigned int mouse_flags = SDL_GetMouseState(NULL, NULL);
	
	bool down = false;

	switch(input_context.input_type[id]) {
		case INPUTTYPE_NONE:
			break;

		case INPUTTYPE_KEY:
			down = keys[input_context.input_to_keys[id]];
			break;

		case INPUTTYPE_MOUSE:
			down = mouse_flags & SDL_BUTTON_MASK(input_context.input_to_keys[id]);
			break;
	}

	input_context.new_input_state &= ~(1 << id);

	if(down) {
		input_context.new_input_state |= (1 << id);
	}
}
