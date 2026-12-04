// Arcane Comet's burning zone (flat2, Add): pink fissures glowing through the ground, a flicker of fire running over
// them, brightest where the comet struck; soft at the radius. The actor's alpha fades it (through rgb).

uniform float timer;

float cz_hash(vec2 p) {
	vec3 q = fract(mod(vec3(p.xyx), 256.0) * 0.1031);
	q += dot(q, q.yzx + 33.33);
	return fract((q.x + q.y) * q.z);
}

float cz_noise(vec2 p) {
	vec2 i = floor(p);
	vec2 f = p - i;
	f = f * f * (3.0 - 2.0 * f);
	return mix(mix(cz_hash(i), cz_hash(i + vec2(1.0, 0.0)), f.x), mix(cz_hash(i + vec2(0.0, 1.0)), cz_hash(i + vec2(1.0, 1.0)), f.x), f.y);
}

vec4 Process(vec4 color) {
	vec2 p = (gl_TexCoord[0].st - 0.5) * 2.0;
	float r = length(p);
	float t = mod(timer, 512.0);

	// fissures: the ridges of two noise octaves, a little warp so they wander
	vec2 q = p * 7.0 + vec2(cz_noise(p * 3.0 + 11.0), cz_noise(p * 3.0 + 29.0)) * 1.2;
	float n = cz_noise(q) * 0.65 + cz_noise(q * 2.3 + 7.0) * 0.35;
	float ridge = 1.0 - abs(n - 0.5) * 2.0;
	float crack = pow(clamp(ridge, 0.0, 1.0), 7.0);

	// the fire's flicker running over the ground, and a slow throb with the zone's hits
	float flick = cz_noise(p * 3.5 + vec2(t * 0.9, -t * 1.3));
	flick = 0.45 + 0.75 * smoothstep(0.35, 0.85, flick);
	float throb = 0.85 + 0.15 * cos(6.2831853 * fract(t * 0.6 - r * 0.5));

	float heat = 0.55 + 0.45 * exp(-r * r / 0.15);
	vec3 col = vec3(1.0, 0.78, 0.95) * crack * 1.2 * flick + vec3(0.9, 0.2, 0.7) * crack * 0.9 +
		vec3(0.55, 0.08, 0.42) * (0.10 + 0.08 * flick);
	col *= heat * throb * (1.0 - smoothstep(0.82, 1.0, r));
	return vec4(min(col, vec3(1.0)) * clamp(color.a, 0.0, 1.0), 1.0);
}
