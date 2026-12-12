#version 330 core
out vec4 FragColor;

in vec2 v_uv;

uniform sampler2D u_diffuse;
uniform sampler2D u_lightmap;

void main() {
	FragColor = texture(u_lightmap, v_uv);
}
