#version 330 core
out vec4 FragColor;

in vec2 v_uv;

uniform vec3 u_color;
uniform sampler2D u_diffuse;
uniform sampler2D u_lightmap;

void main() {
	FragColor = vec4(u_color, 1.0) * texture(u_lightmap, v_uv);
}
