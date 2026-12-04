// Retribution's hammer (RETHAMR.md3 under RTHAMR: colour left, mask right): steel lit per facet, gilding catching gold
// light, the engraved sunburst glowing with light running out along its rays, and grazing faces rimmed gold.

#ifdef NO_FOG
varying vec4 pixelpos;
uniform vec3 camerapos;
#endif

uniform float timer;

#define TAU 6.2831853

vec4 Process(vec4 color) {
	vec2 uv = gl_TexCoord[0].st;
	float t = mod(timer, 512.0);
	vec3 base = getTexel(uv).rgb;
	vec3 m = getTexel(vec2(uv.x + 0.5, uv.y)).rgb;

	// the facet's normal and the eye, world space (GL order, y up)
	vec3 n = normalize(cross(dFdx(pixelpos.xyz), dFdy(pixelpos.xyz)));
	vec3 v = normalize(camerapos - pixelpos.xyz);
	n *= sign(dot(n, v) + 1e-4);
	float ndv = clamp(dot(n, v), 0.0, 1.0);
	vec3 key = normalize(vec3(0.35, 1.0, 0.25));
	float diff = 0.62 + 0.5 * max(dot(n, key), 0.0);
	float spec = pow(max(dot(n, normalize(v + key)), 0.0), 20.0);

	// holy steel never goes dark: half its light is its own
	vec3 lit = base * diff * mix(color.rgb, vec3(1.0), 0.55);
	vec3 gold = vec3(1.0, 0.78, 0.34);
	lit += m.g * (gold * 0.18 + gold * spec * 0.8) + (1.0 - m.g) * vec3(0.9, 0.92, 1.0) * spec * 0.25;

	// the engraving: gold light running outward from the sun along the rays
	float run = 0.5 + 0.5 * sin(TAU * fract(m.b * 1.6 - t * 0.9));
	vec3 eng = m.r * mix(vec3(1.0, 0.7, 0.25), vec3(1.0, 0.95, 0.75), run * run) * (0.75 + 0.35 * run);

	// the outline of light: faces seen edge-on glow gold
	float rim = pow(1.0 - ndv, 3.0);
	vec3 col = lit * (1.0 - m.r) + eng + gold * rim * 0.75;
	return vec4(min(col, vec3(1.0)), color.a);
}
