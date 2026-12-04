// Temporal Rift's clock face on the floor (flat2, Add): a rim and an inner ring, twelve ticks (the quarters longer), and
// two hands turning backwards, the long one quick; a soft violet glow. The actor's alpha fades it (through rgb).

uniform float timer;

#define TAU     6.2831853

float rc_line(float d, float wid) {
	return exp(-d * d / (wid * wid));
}

// distance from p to the segment from the middle out to length l at angle a
float rc_hand(vec2 p, float a, float l) {
	vec2 dir = vec2(cos(a), sin(a));
	float u = clamp(dot(p, dir), 0.0, l);
	return length(p - dir * u);
}

vec4 Process(vec4 color) {
	vec2 p = (gl_TexCoord[0].st - 0.5) * 2.0;
	float r = length(p);
	float t = mod(timer, 512.0);
	float a = atan(p.y, p.x + 1e-6);

	float rims = rc_line(r - 0.9, 0.02) + rc_line(r - 0.8, 0.012) + rc_line(r - 0.14, 0.012);
	// ticks: twelve between the rings, the quarters longer
	float cell = fract(a / TAU * 12.0 + 0.5) - 0.5;
	float quarter = 1.0 - step(0.5, mod(floor(a / TAU * 12.0 + 0.5), 3.0));
	float inner = 0.66 - 0.08 * quarter;
	float ticks = rc_line(cell * r * TAU / 12.0, 0.012) * step(inner, r) * step(r, 0.79);

	// the hands, turning backwards: the long one a turn every 4 seconds, the short one every 48
	float hands = rc_line(rc_hand(p, -TAU * fract(t / 4.0) + 1.5708, 0.62), 0.016) +
		rc_line(rc_hand(p, -TAU * fract(t / 48.0) + 0.5, 0.4), 0.022);
	float core = exp(-r * r / 0.003);
	float glow = exp(-r * r / 0.45) * 0.16;

	vec3 vio = vec3(0.62, 0.42, 1.0), pale = vec3(0.86, 0.8, 1.0);
	vec3 col = pale * rims * 0.75 + vio * ticks * 0.9 + pale * hands * 0.95 + pale * core + vio * glow;
	col *= 1.0 - smoothstep(0.94, 1.0, r);
	return vec4(min(col, vec3(1.0)) * clamp(color.a, 0.0, 1.0), 1.0);
}
