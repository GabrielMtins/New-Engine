#version 330 core
out vec4 FragColor;

in vec2 v_uv;

uniform vec3 u_color;
uniform sampler2D u_diffuse;

void main() {
	vec4 color_texture = texture(u_diffuse, v_uv);

	if(color_texture.w < 0.1) {
		discard;
	}

	FragColor = vec4(u_color, 1.0) * color_texture;
}
