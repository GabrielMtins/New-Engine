#version 330 core

#include "interpolate.glsl"

layout (location = 0) in vec3 a_pos;
layout (location = 1) in vec2 a_uv;

uniform mat4 u_model;
uniform mat4 u_old_model;
uniform mat4 u_view;
uniform mat4 u_old_view;
uniform mat4 u_projection;

uniform mat3 u_uv_transform;

uniform float u_lerp;

out vec2 v_uv;

void main() {
	gl_Position = u_projection * interpolate(a_pos, u_old_model, u_old_view, u_model, u_view, u_lerp);
	v_uv = (u_uv_transform * vec3(a_uv, 1.0)).xy;
}


