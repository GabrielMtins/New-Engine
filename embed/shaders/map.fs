#version 330 core
out vec4 FragColor;

in vec3 v_normal;
in vec2 v_uv_lightmap;
in vec2 v_uv_diffuse;

flat in int v_texture_index;

uniform sampler2DArray u_diffuse;
uniform sampler2D u_lightmap;

void main() {
	FragColor = texture(u_lightmap, v_uv_lightmap) * texture(u_diffuse, vec3(v_uv_diffuse, float(v_texture_index)));
	//FragColor = texture(u_lightmap, v_uv_lightmap);
}
