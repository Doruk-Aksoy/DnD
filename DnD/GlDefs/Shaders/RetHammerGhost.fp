// Retribution's hammer on its caster's own screen (RTHAMRG, RTHAMR's copy; drawn additive): one even pale gold, glassy
// faces brighter edge-on, the sunburst glowing, so it reads whole and see-through instead of as loose gold parts.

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

	vec3 n = normalize(cross(dFdx(pixelpos.xyz), dFdy(pixelpos.xyz)));
	vec3 v = normalize(camerapos - pixelpos.xyz);
	float ndv = clamp(abs(dot(n, v)), 0.0, 1.0);
	float lum = dot(base, vec3(0.3, 0.59, 0.11));

	// glass: faces seen edge-on brighter, a hint of the skin's own tone so head, haft and gilding still tell apart
	float edge = 0.28 + 0.72 * pow(1.0 - ndv, 2.0);
	vec3 pale = vec3(1.0, 0.86, 0.55);
	vec3 col = pale * edge * (0.55 + 0.6 * lum);

	float run = 0.5 + 0.5 * sin(TAU * fract(m.b * 1.6 - t * 0.9));
	col += m.r * vec3(1.0, 0.85, 0.5) * (0.7 + 0.4 * run);
	return vec4(min(col, vec3(1.0)), color.a);
}
