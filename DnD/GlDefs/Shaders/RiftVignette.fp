// Temporal Rift's trip back on the caster's own screen (HUD image RFVIG over the whole screen; the shader draws it all):
// a violet edge glow, fine streaks rushing in from the edges, a ring of clock ticks spinning backwards; the middle clear.

uniform float timer;

#define TAU     6.2831853
#define SECTORS 110.0   // streak lanes round the screen
#define INWARD  2.2     // streak runs a second toward the middle
#define CLEAR0  0.16    // the clear middle, and where the streaks are whole, in screen heights from the middle
#define CLEAR1  0.46

float rv_hash(vec3 p) {
	p = fract(mod(p, 256.0) * 0.1031);
	p += dot(p, p.yzx + 33.33);
	return fract((p.x + p.y) * p.z);
}

vec4 Process(vec4 color) {
	vec2 uv = gl_TexCoord[0].st;
	float t = mod(timer, 512.0);
	// the screen's width over its height, from the image's own stretch across a pixel
	float asp = abs(dFdy(uv.y)) / max(abs(dFdx(uv.x)), 1e-6);
	vec2 q = vec2((uv.x - 0.5) * asp, uv.y - 0.5);
	float r = length(q);
	float a = atan(q.y, q.x + 1e-6);

	// the edge glow, the two edges blended so the corners round off
	float dx = 0.5 * asp - abs(q.x);
	float dy = 0.5 - abs(q.y);
	float ds = -0.03 * log(exp(-dx / 0.03) + exp(-dy / 0.03));
	float edge = exp(-max(ds, 0.0) / 0.1);

	// streaks: a dash in each lit lane, sliding toward the middle and thinning as it goes
	float lane = a / TAU * SECTORS;
	float cell = floor(lane);
	float across = lane - cell - 0.5;
	float ph = rv_hash(vec3(mod(cell, 256.0), 3.0, 1.0));
	float lit = step(0.62, rv_hash(vec3(mod(cell, 256.0), 7.0, 2.0)));
	float s = fract(r * 2.4 + t * INWARD * (0.8 + 0.4 * ph) + ph);
	float dash = smoothstep(0.0, 0.25, s) * (1.0 - smoothstep(0.35, 0.6, s));
	float streak = lit * dash * exp(-across * across / 0.02) * smoothstep(CLEAR0, CLEAR1, r);

	// the clock ring: sixty ticks, the fives longer, turning backwards a turn every two seconds
	float tk = a / TAU * 60.0 + t * 30.0;
	float tc = fract(tk) - 0.5;
	float five = 1.0 - step(0.5, mod(floor(tk + 0.5), 5.0));
	float band = smoothstep(0.405, 0.415, r) * (1.0 - smoothstep(0.445 + 0.02 * five, 0.455 + 0.02 * five, r));
	float ring = exp(-tc * tc / 0.004) * band + exp(-(r - 0.40) * (r - 0.40) / 0.00004) * 0.6;

	vec3 vio = vec3(0.6, 0.36, 1.0), pale = vec3(0.88, 0.82, 1.0);
	vec3 col = vio * edge * 0.6 + pale * streak * 0.5 + vio * streak * 0.3 + pale * ring * 0.28 + vio * 0.015;
	return vec4(min(col, vec3(1.0)), color.a);
}
