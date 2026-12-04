// Arcane Comet's mark on the floor (flat2, Add) for the fall: a rim with a band of runes (the skin's 32-rune strip) and
// rings drawing in to the middle, brighter as the comet nears; the actor's alpha is how near (0 to 1).

uniform float timer;

#define TAU     6.2831853
#define RUNES   30.0
#define GLYPHS  32.0
#define BAND0   0.86
#define BAND1   0.95

float cm_line(float d, float wid) {
	return exp(-d * d / (wid * wid));
}

float cm_glyph(float cell, float gx, float cy) {
	float idx = mod(cell * 11.0 + 5.0, GLYPHS);
	float inside = step(0.0, gx) * step(gx, 1.0) * step(0.0, cy) * step(cy, 1.0);
	vec2 st = vec2((idx + clamp(gx, 0.02, 0.98)) / GLYPHS, 1.0 - clamp(cy, 0.02, 0.98));
	return getTexel(st).r * inside;
}

vec4 Process(vec4 color) {
	vec2 p = (gl_TexCoord[0].st - 0.5) * 2.0;
	float r = length(p);
	float t = mod(timer, 512.0);
	float near = clamp(color.a, 0.0, 1.0);
	float a = atan(p.y, p.x + 1e-6);

	float rim = cm_line(r - 0.97, 0.008) + cm_line(r - 0.84, 0.006);
	float ra = fract(a / TAU - fract(t * 0.03)) * RUNES;
	float cy = (r - BAND0) / (BAND1 - BAND0);
	float gx = (fract(ra) - 0.5) * (TAU * r / RUNES) / (BAND1 - BAND0) + 0.5;
	float runes = cm_glyph(floor(ra), gx, cy);

	// three rings running in from the band to the middle, faster as the comet nears
	float rings = 0.0;
	for(int k = 0; k < 3; k++) {
		float ph = fract(near * 1.6 + float(k) / 3.0);
		float rk = 0.8 * (1.0 - ph);
		rings += cm_line(r - rk, 0.006 + 0.01 * ph) * smoothstep(0.0, 0.15, ph) * (1.0 - smoothstep(0.85, 1.0, ph));
	}
	float core = exp(-r * r / 0.004) * near * near;
	float floorglow = exp(-r * r / 0.5) * 0.12 * near;

	vec3 vio = vec3(0.95, 0.32, 0.8), pale = vec3(1.0, 0.82, 0.95);
	vec3 col = (pale * rim * 0.8 + vio * runes * 0.9 + vio * rings * 0.7 + pale * core + vio * floorglow) * (0.35 + 0.65 * near);
	col *= 1.0 - smoothstep(0.98, 1.0, r);
	return vec4(min(col, vec3(1.0)), 1.0);
}
