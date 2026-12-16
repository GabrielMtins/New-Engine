#version 330 core

layout (location = 0) in vec2 a_pos;
layout (location = 1) in vec2 a_uv;

uniform mat3 u_model;
uniform mat3 u_old_model;
uniform mat3 u_uv_transform;

uniform mat4 u_projection;

uniform float u_lerp;

out vec2 v_uv;

void main() {
	gl_Position = u_projection * vec4(mix(u_old_model * vec3(a_pos, 1.0), u_model * vec3(a_pos, 1.0), u_lerp).xy, 1.0, 1.0);
	//gl_Position = u_projection * vec4(((u_model) * vec3(a_pos, 1.0)).xy, 0, 1);
	v_uv = (u_uv_transform * vec3(a_uv, 1.0)).xy;
}
