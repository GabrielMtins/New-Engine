#version 330 core
layout (location = 0) in vec3 a_pos;
layout (location = 1) in vec3 a_normal;
layout (location = 2) in vec2 a_uv_diffuse;
layout (location = 3) in vec2 a_uv_lightmap;
layout (location = 4) in int a_texture_index;

uniform mat4 u_model;
uniform mat4 u_view;
uniform mat4 u_old_view;
uniform mat4 u_projection;
uniform float u_lerp;

flat out int v_texture_index;
out vec2 v_uv_diffuse;
out vec2 v_uv_lightmap;
out vec3 v_normal;

void main() {
	vec4 old_pos = u_projection * u_old_view * u_model * vec4(a_pos, 1.0);
	vec4 new_pos = u_projection * u_view * u_model * vec4(a_pos, 1.0);

	gl_Position = mix(old_pos, new_pos, u_lerp);

	//gl_Position = u_projection * u_view * u_model * vec4(a_pos, 1.0);
	v_normal = a_normal;
	v_uv_lightmap = a_uv_lightmap;
	v_uv_diffuse = a_uv_diffuse;
	v_texture_index = a_texture_index;
}
