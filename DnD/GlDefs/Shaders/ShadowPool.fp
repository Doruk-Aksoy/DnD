// The pool under a shadow's feet (flat2 under SHPOOL: three tileable noise fields): thin violet tendrils curling round
// and in toward the feet, a faint haze between, gone at the rim. Drawn additive, faded through the actor's alpha.

uniform float timer;

#define TAU 6.2831853

vec4 Process(vec4 color) {
	vec2 p = gl_TexCoord[0].st - 0.5;
	float r = length(p) * 2.0;
	float edge = 1.0 - smoothstep(0.45, 1.0, r);
	if(edge <= 0.0)
		return vec4(0.0);
	float t = mod(timer, 512.0);
	float a = r > 1e-4 ? atan(p.y, p.x) / TAU : 0.0;

	// tendrils: noise stretched along a spiral (many turns of angle, little of radius), so it draws as curling lines
	float sp = a * 3.0 + r * 0.9 - t * 0.06;
	float n1 = getTexel(vec2(sp, r * 0.35 + t * 0.03)).r;
	float n2 = getTexel(vec2(a * 2.0 - r * 0.4 + t * 0.04, r * 0.5 - t * 0.05)).g;
	float line = 1.0 - abs(n1 - 0.5) * 2.0;
	float tendril = smoothstep(0.82, 0.97, line) * smoothstep(0.35, 0.65, n2);
	float inner = smoothstep(0.08, 0.5, r);

	vec3 col = vec3(0.55, 0.22, 1.0) * tendril * inner * 1.1 + vec3(0.18, 0.05, 0.38) * inner * edge * 0.22;
	return vec4(col * edge, edge * color.a);
}
