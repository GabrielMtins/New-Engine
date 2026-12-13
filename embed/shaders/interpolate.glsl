vec4 interpolate(vec3 point, mat4 old_model, mat4 old_view, mat4 new_model, mat4 new_view, float lerp) {
	vec4 before = old_view * old_model * vec4(point, 1.0);
	vec4 after = new_view * new_model * vec4(point, 1.0);

	return mix(before, after, lerp);
}
