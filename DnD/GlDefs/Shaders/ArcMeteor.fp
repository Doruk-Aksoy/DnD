// Arcane Comet's meteorite (ACMETEOR.md3 under ACROCK, Shrapnel's rock under its own name): violet-black cleaved rock
// cracked over a pink core and lit by the comet's; faces into the fall burn. Model space (matrix 7), so it tumbles with it.

#ifdef NO_FOG
varying vec4 pixelpos;
uniform vec3 camerapos;
#endif

uniform float timer;

#define CELL     4.5    // md3 units between the cracks' plate centres
#define WIDTH    0.32   // a crack's half width along the surface, in md3 units
#define KEEP     0.65   // the share of cell walls that crack at all
#define TEXSCALE 40.0   // md3 units the skin's width spans

vec3 am_hash3(vec3 p) {
	p = fract(mod(p, 256.0) * vec3(0.1031, 0.1030, 0.0973));
	p += dot(p, p.yxz + 33.33);
	return fract((p.xxy + p.yxx) * p.zyx);
}

float am_hash(vec3 p) {
	p = fract(mod(p, 256.0) * 0.1031);
	p += dot(p, p.yzx + 33.33);
	return fract((p.x + p.y) * p.z);
}

// The distance to the wall between the nearest two cells, signed by side; pick is that wall's own die roll.
float am_wall(vec3 p, out float pick) {
	vec3 b = floor(p), n1 = b, n2 = b;
	float f1 = 8.0, f2 = 8.0;
	for(int i = -1; i <= 1; ++i)
		for(int j = -1; j <= 1; ++j)
			for(int k = -1; k <= 1; ++k) {
				vec3 c = b + vec3(float(i), float(j), float(k));
				vec3 q = c + am_hash3(c + 64.0) - p;
				float d = dot(q, q);
				if(d < f1) {
					f2 = f1;
					n2 = n1;
					f1 = d;
					n1 = c;
				}
				else if(d < f2) {
					f2 = d;
					n2 = c;
				}
			}
	pick = am_hash(n1 + n2 + 91.0);
	return (sqrt(f2) - sqrt(f1)) * 0.5 * sign(dot(n1 - n2, vec3(1.0, 57.0, 113.0)));
}

vec4 Process(vec4 color) {
	float t = mod(timer, 512.0);
	vec3 c0 = gl_TextureMatrix[7][0].xyz, c1 = gl_TextureMatrix[7][1].xyz, c2 = gl_TextureMatrix[7][2].xyz;
	vec3 x12 = cross(c1, c2), x20 = cross(c2, c0), x01 = cross(c0, c1);
	vec3 w = pixelpos.xyz - gl_TextureMatrix[7][3].xyz;
	vec3 p = vec3(dot(x12, w), dot(x20, w), dot(x01, w)) / dot(c0, x12);
	vec3 a = dFdx(p), b = dFdy(p);

	// the rock: Shrapnel's skin three ways in model space, turned violet-black, lit per facet from above
	vec3 n = normalize(cross(a, b));
	vec3 wt = pow(abs(n), vec3(4.0));
	wt /= wt.x + wt.y + wt.z;
	vec2 sc = vec2(1.0 / TEXSCALE, 2.0 / TEXSCALE);
	vec3 tex = getTexel(fract(p.yz * sc)).rgb * wt.x + getTexel(fract(p.xz * sc)).rgb * wt.y + getTexel(fract(p.xy * sc)).rgb * wt.z;
	float lum = dot(tex, vec3(0.3, 0.59, 0.11));
	vec3 nw = normalize(n.x * x12 + n.y * x20 + n.z * x01);
	nw *= sign(dot(nw, camerapos - pixelpos.xyz));
	// lit by the comet's core at the model's origin: faces turned to it burn magenta, the far sides stay near black
	vec3 tocore = normalize(gl_TextureMatrix[7][3].xyz - pixelpos.xyz);
	float reach = 1.0 / (1.0 + dot(p, p) / 900.0);
	float corelit = max(dot(nw, tocore), 0.0) * reach;
	vec3 rock = vec3(0.07, 0.045, 0.1) * (0.5 + lum) * (0.4 + 0.5 * max(dot(nw, normalize(vec3(-0.35, 1.0, 0.25))), 0.0)) +
		vec3(0.95, 0.3, 0.8) * corelit * (0.6 + 0.6 * lum);

	// cracks: straight walls with a little roughness; along the surface, never under the straight distance
	vec3 q = p + 0.15 * vec3(am_hash(floor(p * 0.5)), am_hash(floor(p * 0.5) + 7.0), am_hash(floor(p * 0.5) + 13.0));
	float pick;
	float sw = am_wall(q / CELL, pick) * CELL;
	float aa = dot(a, a), ab = dot(a, b), bb = dot(b, b), sx = dFdx(sw), sy = dFdy(sw);
	float det = max(aa * bb - ab * ab, 1e-9);
	vec3 g = ((sx * bb - sy * ab) * a + (sy * aa - sx * ab) * b) / det;
	float d = max(abs(sw) / max(length(g), 0.05), abs(sw));
	float taper = smoothstep(0.1, 0.5, am_hash(vec3(floor(dot(q, vec3(0.21, 0.17, 0.13))), pick * 50.0, 5.0)));
	float width = WIDTH * (0.5 + 0.5 * taper) * step(pick, KEEP);
	float crack = 1.0 - smoothstep(width * 0.3, width + 0.001, d);
	float lip = (1.0 - smoothstep(width, width * 2.6 + 0.001, d)) * step(0.001, width);

	// the burn: faces into the fall (model +x) glow, flickering; the cracks pulse with it
	float front = smoothstep(0.45, 0.95, n.x * sign(dot(n, p)));
	float flick = 0.75 + 0.25 * am_hash(vec3(floor(t * 20.0), floor(p.y * 0.3), floor(p.z * 0.3)));
	float heat = crack * (0.8 + 0.3 * flick) + front * 0.35 * flick + lip * 0.2;
	float hot = smoothstep(0.6, 1.3, heat);
	vec3 glow = mix(vec3(0.92, 0.22, 0.78), vec3(1.0, 0.8, 0.95), hot) * min(1.0, heat);

	return vec4(rock * (1.0 - 0.5 * lip) * (1.0 - 0.7 * crack) * (1.0 - 0.4 * front) * mix(color.rgb, vec3(1.0), corelit) + glow, color.a);
}
