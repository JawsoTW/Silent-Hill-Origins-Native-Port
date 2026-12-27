/* port 11790: the fog volume: VOLUMETRIC FOG, FOG STYLE, DISTANCE FOG QUALITY (see ps2x_volfog_11790.h). Plain C. */
#include "ps2x_volfog_11790.h"

#include "ps2x_scenefx_11710.h"
#include "ps2x_fog_12304.h" /* ports 12304 / 12305: GROUND FOG, LIGHTS IN FOG drawn here */

#include <stdio.h>
#include <stdlib.h>

static volatile int s_vol11790 = 0, s_style11790 = 0, s_q11790 = 0;
static int s_gaveUp11790 = 0;

int ps2xVol11790Available(void)
{
#if defined(__vita__) || defined(__3DS__) || defined(_3DS)
    return 0;
#else
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_11790_OFF");
        v = e && e[0] == '1' ? 0 : 1;
        fprintf(stderr, "[librw] port 11790: VOLUMETRIC FOG, FOG STYLE, DISTANCE FOG QUALITY %s\n",
                v ? "available (PC SETTINGS > Graphics; PS2X_11790_OFF=1: never applied)" : "never applied (PS2X_11790_OFF=1)");
    }
    return v;
#endif
}

static int clamp11790(int v, int n) { return v < 0 || v >= n ? 0 : v; }
static int parse3(const char *t, char hi, char lo)
{
    if (!t)
        return 0;
    while (*t == ' ' || *t == '\t')
        ++t;
    if (t[0] == '2' || t[0] == hi || t[0] == hi - 32)
        return 2;
    if (t[0] == '1' || (lo && (t[0] == lo || t[0] == lo - 32)))
        return 1;
    return 0;
}

static const char *const kVolIni[3] = {"off", "low", "high"}, *const kVolMenu[3] = {"OFF", "LOW", "HIGH"};
static const char *const kStyleIni[3] = {"original", "drifting", "modern"}, *const kStyleMenu[3] = {"ORIGINAL", "SOFT DRIFTING", "MODERN"}; /* (port 14405: + MODERN) */
/* port 14405: FOG STYLE MODERN (see ps2x_volfog_11790.h); how many styles: 3, 2 with PS2X_14405_OFF=1 */
int ps2xFogStyle14405Count(void)
{
    static int n = -1;
    if (n < 0)
    {
        const char *e = getenv("PS2X_14405_OFF");
        n = e && e[0] == '1' ? 2 : 3;
        fprintf(stderr, "[librw] port 14405: FOG STYLE %s\n", n == 3 ? "ORIGINAL / SOFT DRIFTING / MODERN (PS2X_14405_OFF=1: no MODERN)" : "ORIGINAL / SOFT DRIFTING (PS2X_14405_OFF=1)");
    }
    return n;
}
static const char *const kQIni[4] = {"original", "high", "smooth", "deep"}, *const kQMenu[4] = {"ORIGINAL", "HIGH", "SMOOTH", "DEEP"};
/* port 12303 (12-24: "we can make better fog", a Silent Hill 2 style fog brief): DISTANCE FOG (was DISTANCE FOG
   QUALITY) gets two more curves for the game's own fog, both from its own start, end and colour per area, both ending
   all fog at the game's end: SMOOTH (exponential from half the game's start: a light haze close up, thicker
   steadily, colours and contrast fading in the middle distance first) and DEEP (exponential squared from the game's
   start: clear close up, then thick quickly). PS2X_12303_OFF=1: ORIGINAL / HIGH only */
int ps2xFogQ12303Count(void)
{
    static int n = -1;
    if (n < 0)
    {
        const char *e = getenv("PS2X_12303_OFF");
        n = e && e[0] == '1' ? 2 : 4;
        fprintf(stderr, "[librw] port 12303: DISTANCE FOG %s\n", n == 4 ? "ORIGINAL / HIGH / SMOOTH / DEEP (PS2X_12303_OFF=1: ORIGINAL / HIGH)" : "ORIGINAL / HIGH (PS2X_12303_OFF=1)");
    }
    return n;
}

int ps2xVol11790Level(void) { return s_vol11790; }
void ps2xVol11790SetLevel(int level) { s_vol11790 = clamp11790(level, 3); }
int ps2xVol11790Parse(const char *t) { return parse3(t, 'h', 'l'); }
const char *ps2xVol11790IniName(int level) { return kVolIni[clamp11790(level, 3)]; }
const char *ps2xVol11790MenuName(int level) { return kVolMenu[clamp11790(level, 3)]; }

int ps2xFogStyle11790Level(void) { return s_style11790; }
void ps2xFogStyle11790SetLevel(int level) { s_style11790 = clamp11790(level, ps2xFogStyle14405Count()); } /* (port 14405: 3) */
int ps2xFogStyle11790Parse(const char *t)
{
    if (t)
        while (*t == ' ' || *t == '\t')
            ++t;
    if (t && (t[0] == 'm' || t[0] == 'M' || t[0] == '2')) /* port 14405 */
        return 2;
    return parse3(t, 0, 'd') != 0 || (t && (t[0] == 's' || t[0] == 'S')) ? 1 : 0;
}
const char *ps2xFogStyle11790IniName(int level) { return kStyleIni[clamp11790(level, 3)]; }
const char *ps2xFogStyle11790MenuName(int level) { return kStyleMenu[clamp11790(level, 3)]; }

int ps2xFogQ11790Level(void) { return s_q11790; }
void ps2xFogQ11790SetLevel(int level) { s_q11790 = clamp11790(level, ps2xFogQ12303Count()); } /* (port 12303: 4) */
int ps2xFogQ11790Parse(const char *t)
{
    if (t)
        while (*t == ' ' || *t == '\t')
            ++t;
    if (t && (t[0] == 's' || t[0] == 'S' || t[0] == '2')) /* port 12303 */
        return 2;
    if (t && (t[0] == 'd' || t[0] == 'D' || t[0] == '3')) /* port 12303 */
        return 3;
    return parse3(t, 'h', 0) != 0 ? 1 : 0;
}
const char *ps2xFogQ11790IniName(int level) { return kQIni[clamp11790(level, 4)]; }
const char *ps2xFogQ11790MenuName(int level) { return kQMenu[clamp11790(level, 4)]; }

/* port 12316: the fog effects skip work that adds nothing to the picture (PS2X_12316_OFF=1: as before) */
static int ps2xFogCheaper12316(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_12316_OFF");
        v = !(e && *e == '1');
        fprintf(stderr, "[librw] port 12316: fog effects skip samples and reads that add nothing: %s\n", v ? "on (PS2X_12316_OFF=1: as before)" : "off (PS2X_12316_OFF=1)");
    }
    return v;
}

/* port 15001 (12-26: "Anyway to make an option where the distance fog line is way less visible when walking
   outside?" ... "Yeah replace render distance with it then"): FOG EDGE PS2 / SOFT (ini fog_edge=ps2|soft). The game's
   fog is a straight line from its start to its end (all fog colour at the far plane, where the view stops): it rises at
   the same rate right up to the end and stops there, so the eye sees a sharp edge where the ground and buildings turn
   into flat fog (the "line" that walks with you). SOFT bends the last half of the way: the fog still reaches all fog at
   the game's end, but levels off into it (no change of rate at the end), so there is no edge to see. Close up and in
   the middle the fog is as before (or as DISTANCE FOG / FOG STYLE make it); only more fog near the end, never less.
   Works out per pixel in the fog pass. PS2X_15001_OFF=1: no FOG EDGE line, as before */
static volatile int s_edge15001 = 0;
int ps2xFogEdge15001On(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_15001_OFF");
        v = !(e && e[0] == '1');
    }
    return v;
}
int ps2xFogEdge15001Level(void) { return ps2xFogEdge15001On() ? s_edge15001 : 0; }
void ps2xFogEdge15001SetLevel(int level) { s_edge15001 = level > 0 ? 1 : 0; }
int ps2xFogEdge15001Parse(const char *t)
{
    if (t)
        while (*t == ' ' || *t == '\t')
            ++t;
    return t && (t[0] == 's' || t[0] == 'S' || t[0] == '1') ? 1 : 0;
}
const char *ps2xFogEdge15001IniName(int level) { return level > 0 ? "soft" : "ps2"; }
const char *ps2xFogEdge15001MenuName(int level) { return level > 0 ? "SOFT" : "PS2"; }

int ps2xVol11790Wanted(void)
{
    return !s_gaveUp11790 && (s_vol11790 > 0 || s_style11790 > 0 || s_q11790 > 0 || ps2xFogEdge15001Level() > 0 || /* (port 15001) ports 12304 / 12305: */
                              (ps2xGroundFog12304Level() > 0 && ps2xGroundFog12304Available()) ||
                              (ps2xFogLights12305Level() > 0 && ps2xFogLights12305Available())) && ps2xVol11790Available();
}
int ps2xVol11790FogPerPixel(void) { return ps2xVol11790Wanted() && ps2xSfx11710Available(); }

/* ---------------------------------------------------------------- the pass
   For each pixel: its distance d (the distance picture; none = the sky: the fog's end, no drift), the game's fog
   there f = 1 - fogKeep(d) (what the lit shader put in, per pixel), and along the view from the camera to d, uSteps
   samples (jittered per pixel). The fog there becomes f' = f x the average of m over the samples inside the fog
   (between start and end; the sky keeps f), m being: the drift (outdoors, FOG STYLE: two layers of world-fixed noise on a slow wind, 0.35..1.65, on average 1)
   x the height (DISTANCE FOG QUALITY HIGH: thicker below the camera, thinner above). f' replaces f:
     more fog:  c' = c + (F - c) (f' - f) / (1 - f)
     less fog:  c' = F + (c - F) (1 - f') / (1 - f)     (at most 2.5 x: the fogged colour can't be pulled back further)
   VOLUMETRIC FOG: the torch's light scattered toward the eye from each sample inside its cone (the fog's own
   density, drifted, from the camera on, faded with distance from the torch and by the fog in front of it), added. */
static const char *const kFsVol11790 = PS2X_SFX11710_GLSL
    "uniform sampler2D uColor;\n"
    "uniform sampler2D uNd;\n"
    "uniform vec4 uVr0;\n"     /* world -> camera rows: x y z, t */
    "uniform vec4 uVr1;\n"
    "uniform vec4 uVr2;\n"
    "uniform vec4 uTorchP;\n"  /* camera space, w: on */
    "uniform vec4 uTorchD;\n"  /* camera space, w: the cone's cos */
    "uniform vec4 uTorchC;\n"  /* colour, w: strength (0: no beam) */
    "uniform vec4 uFogC;\n"    /* the fog's colour, w: 1 = drift (outdoors, FOG STYLE) */
    "uniform vec4 uMode;\n"    /* steps, height (0/1), dither (0/1), seconds */
    "uniform vec4 uUpV;\n"     /* the world's up in camera space */
    "uniform vec4 uCurve;\n"   /* port 12303: 0 the game's line / 1 SMOOTH / 2 DEEP, middle-distance colour fade */
    "uniform vec4 uGround;\n"  /* port 12304: density per metre at the ground (0: none), thickness (m) */
    "uniform vec4 uLights;\n"  /* port 12305: glow strength (0: none), reach (share of the picture's height); port 12316: z 1 = skip work that adds nothing */
    "float hash11790(vec3 p)\n"
    "{\n"
    "    p = fract(p * 0.3183099 + vec3(0.71, 0.113, 0.419));\n"
    "    p *= 17.0;\n"
    "    return fract(p.x * p.y * p.z * (p.x + p.y + p.z));\n"
    "}\n"
    "float noise11790(vec3 x)\n"
    "{\n"
    "    vec3 i = floor(x);\n"
    "    vec3 f = x - i;\n"
    "    f = f * f * (3.0 - 2.0 * f);\n"
    "    return mix(mix(mix(hash11790(i), hash11790(i + vec3(1, 0, 0)), f.x),\n"
    "                   mix(hash11790(i + vec3(0, 1, 0)), hash11790(i + vec3(1, 1, 0)), f.x), f.y),\n"
    "               mix(mix(hash11790(i + vec3(0, 0, 1)), hash11790(i + vec3(1, 0, 1)), f.x),\n"
    "                   mix(hash11790(i + vec3(0, 1, 1)), hash11790(i + vec3(1, 1, 1)), f.x), f.y), f.z);\n"
    "}\n"
    "vec3 world11790(vec3 P)\n"
    "{\n"
    "    vec3 q = P - vec3(uVr0.w, uVr1.w, uVr2.w);\n"
    "    return q.x * uVr0.xyz + q.y * uVr1.xyz + q.z * uVr2.xyz;\n"
    "}\n"
    "float drift11790(vec3 P)\n"
    "{\n"
    "    if (uFogC.w < 0.5)\n"
    "        return 1.0;\n"
    "    vec3 W = world11790(P);\n"
    "    vec3 wind = vec3(0.55, 0.04, 0.22) * uMode.w;\n"
    "    float n = 0.65 * noise11790((W + wind) * (1.0 / 9.0)) + 0.35 * noise11790((W + wind * 1.7) * (1.0 / 3.5) + vec3(5.2, 1.3, 7.7));\n"
    "    return 0.35 + 1.3 * clamp((n - 0.5) * 1.6 + 0.5, 0.0, 1.0);\n"
    "}\n"
    "float height11790(vec3 P)\n"
    "{\n"
    "    if (uMode.y < 0.5 || dot(uUpV.xyz, uUpV.xyz) < 0.25)\n"
    "        return 1.0;\n"
    "    return clamp(exp(-0.08 * dot(P, uUpV.xyz)), 0.45, 1.8);\n"
    "}\n"
    /* port 12303: the fog's amount at distance d by the chosen curve (the game's: its line) */
    "float curve12303(float d, float f0, float fs, float fe)\n"
    "{\n"
    "    if (uCurve.x > 1.5)\n"
    "    {\n"
    "        float x = max(d - fs, 0.0) / max(fe - fs, 1e-3);\n"
    "        return d >= fe ? 1.0 : 1.0 - exp(-4.2 * x * x);\n"
    "    }\n"
    "    if (uCurve.x > 0.5)\n"
    "    {\n"
    "        float s0 = 0.5 * fs;\n"
    "        return d >= fe ? 1.0 : 1.0 - exp(-4.2 * max(d - s0, 0.0) / max(fe - s0, 1e-3));\n"
    "    }\n"
    "    return f0;\n"
    "}\n"
    /* port 14405: FOG STYLE MODERN: the fog from the air the view passes through, tau = the integral of a density that
       falls off with height (uCurve.w a metre, measured from the camera along up) from 0.6 of the game's start to the
       pixel, worked out exactly (no samples); 1 - exp(-tau). The density is set so a level view reaches tau 3 (95 %)
       at the game's end; past the end all fog, as the game */
    "float modern14405(float d, vec3 ray, float fs, float fe)\n"
    "{\n"
    "    if (d >= fe)\n"
    "        return 1.0;\n"
    "    float s0 = 0.6 * fs;\n"
    "    if (d <= s0)\n"
    "        return 0.0;\n"
    "    float rho = 3.0 / max(fe - s0, 1e-3);\n"
    "    float hu = dot(uUpV.xyz, uUpV.xyz) > 0.25 ? dot(normalize(ray), uUpV.xyz) : 0.0;\n"
    "    float a = uCurve.w * hu;\n"
    "    float e0 = clamp(a * s0, -3.0, 3.0), e1 = clamp(a * d, -3.0, 3.0);\n"
    "    float tau = abs(a) < 1e-4 ? rho * (d - s0) * exp(-0.5 * (e0 + e1)) : rho * (exp(-e0) - exp(-e1)) / a;\n"
    "    if (abs(a) >= 1e-4 && (abs(a * s0) > 3.0 || abs(a * d) > 3.0))\n" /* (past the clamp: the rest at that density) */
    "        tau = rho * (d - s0) * exp(-0.5 * (e0 + e1));\n"
    "    return 1.0 - exp(-max(tau, 0.0));\n"
    "}\n"
    /* port 12304: the ground's height (along up, from the camera): the lowest upward-facing surface the camera sees at
       nine places low on the screen (the same for every pixel); none seen: 1.7 m under the camera */
    "float ground12304()\n"
    "{\n"
    "    float g = 1e9;\n"
    "    for (int i = 0; i < 9; ++i)\n"
    "    {\n"
    "        vec2 q = vec2(0.1 + 0.1 * float(i), fract(float(i) * 0.5) < 0.25 ? 0.12 : 0.28);\n"
    "        vec4 nd = textureLod(uNd, q, 0.0);\n"
    "        if (nd.w > 0.0 && dot(nd.xyz, uUpV.xyz) > 0.7)\n"
    "            g = min(g, dot(viewAt(q, nd.w), uUpV.xyz));\n"
    "    }\n"
    "    return g < 1e8 ? g : -1.7;\n"
    "}\n"
    "void main()\n"
    "{\n"
    "    vec4 c = textureLod(uColor, vUv, 0.0);\n"
    "    if (uFogSfx.x < 0.5)\n"
    "    {\n"
    "        finalColor = c;\n"
    "        return;\n"
    "    }\n"
    "    float dPic = textureLod(uNd, vUv, 0.0).w;\n"
    "    bool sky = dPic <= 0.0;\n"
    "    float fEnd = uFogSfx.y, fStart = min(uFogSfx.z, uFogSfx.y - 1e-3);\n"
    "    float D = sky ? fEnd : min(dPic, fEnd * 1.25);\n"
    "    float grow = 1.0 / max(fEnd - fStart, 1e-3);\n"
    "    float jit = fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715))));\n"
    "    vec3 ray = viewAt(vUv, 1.0);\n"
    "    float f0 = 1.0 - fogKeep(sky ? fEnd : dPic);\n"
    "    float f1 = 0.0, gm = 0.0, g1 = 0.0;\n"
    "    float tauG = 0.0;\n" /* port 12304 */
    "    bool gOn = uGround.x > 0.0 && dot(uUpV.xyz, uUpV.xyz) > 0.25;\n"
    "    float gH = gOn ? ground12304() : 0.0;\n"
    "    vec3 beam = vec3(0.0);\n"
    "    float n = max(uMode.x, 1.0);\n"
    "    float dt = D / n;\n"
    "    bool torch = uTorchP.w > 0.5 && uTorchC.w > 0.0;\n"
    "    vec3 TD = normalize(uTorchD.xyz + vec3(0.0, 0.0, 1e-6));\n"
    "    for (int i = 0; i < 16; ++i)\n"
    "    {\n"
    /* port 12316 (12-25: "can you make the new fog effects cheaper as well?"): with uLights.z on, a sample works
       the drifting noise out only where something uses it: inside the game's fog, inside the torch's cone, or where the
       ground layer is still there (over 0.002 of its thickness); a sky pixel walks no samples unless the beam or the
       ground layer needs them. The same picture (measured offline: no pixel changes) */
    "        if (float(i) < n && (uLights.z < 0.5 || !sky || torch || gOn))\n"
    "        {\n"
    "            float t = (float(i) + jit) * dt;\n"
    "            vec3 P = ray * t;\n"
    "            bool inFog = t >= fStart && t <= fEnd;\n"
    "            vec3 L = P - uTorchP.xyz;\n"
    "            float l = length(L);\n"
    "            float cone = torch ? smoothstep(uTorchD.w, mix(uTorchD.w, 1.0, 0.35), dot(L / max(l, 1e-4), TD)) : 0.0;\n"
    "            float ge = gOn ? exp(-max(dot(P, uUpV.xyz) - gH, 0.0) / uGround.y) : 0.0;\n"
    "            float m = uLights.z < 0.5 || inFog || cone > 0.0 || ge > 0.002 ? drift11790(P) * height11790(P) : 1.0;\n"
    "            float g = inFog ? grow * m : 0.0;\n"
    "            if (torch)\n"
    "            {\n"
    "                float fade = 1.0 / (1.0 + l * l * (1.0 / 36.0));\n"
    "                beam += uTorchC.rgb * (cone * fade * grow * m * dt * (1.0 - clamp(f1, 0.0, 1.0)));\n"
    "            }\n"
    "            float g0 = inFog ? 1.0 : 0.0;\n"
    "            if (gOn)\n" /* port 12304: the ground layer, drifting with the rest */
    "                tauG += uGround.x * ge * m * dt;\n"
    "            gm += g0 * m;\n"
    "            g1 += g0;\n"
    "            f1 += g * dt;\n"
    "        }\n"
    "    }\n"
    "    float fc = sky ? f0 : uCurve.z > 0.5 ? modern14405(dPic, ray, fStart, fEnd) : curve12303(dPic, f0, fStart, fEnd);\n" /* port 12303 (port 14405: MODERN) */
    "    f1 = sky || g1 < 0.5 ? fc : fc * gm / g1;\n" /* (the game's amount, moved by the samples' average m: smooth) */
    "    f1 = clamp(f1, 0.0, 1.0);\n"
    "    if (uLights.w > 0.5 && !sky)\n" /* port 15001: FOG EDGE SOFT: the last half levels off into all fog at the end */
    "        f1 = 1.0 - (1.0 - f1) * (1.0 - smoothstep(mix(fStart, fEnd, 0.5), fEnd, dPic));\n"
    "    if (gOn)\n"
    "        f1 = 1.0 - (1.0 - f1) * exp(-tauG);\n" /* port 12304 */
    "    vec3 F = uFogC.rgb;\n"
    "    float keep = max(1.0 - f0, 0.03);\n"
    "    vec3 o = f1 >= f0 ? c.rgb + (F - c.rgb) * ((f1 - f0) / keep)\n"
    "                      : F + (c.rgb - F) * min((1.0 - f1) / keep, 2.5);\n"
    "    if (uCurve.y > 0.0 && !sky)\n" /* port 12303: colour and contrast go first in the middle distance */
    "    {\n"
    "        float l = dot(o, vec3(0.299, 0.587, 0.114));\n"
    "        o = mix(o, mix(vec3(l), F, 0.35), uCurve.y * 4.0 * f1 * (1.0 - f1));\n"
    "    }\n"
    "    o += beam * uTorchC.w;\n"
    /* port 12305: LIGHTS IN FOG: the bright places around (12 taps on a turned spiral out to uLights.y of the
       picture's height), each by how bright it is over 0.72 and by the fog between it and the camera, glowing in */
    "    if (uLights.x > 0.0)\n"
    "    {\n"
    "        vec3 glow = vec3(0.0);\n"
    "        float rot = 6.2831853 * jit;\n"
    "        for (int i = 0; i < 12; ++i)\n"
    "        {\n"
    "            float k = (float(i) + 0.5) / 12.0;\n"
    "            float a = rot + float(i) * 2.3999632;\n"
    "            vec2 q = vUv + vec2(cos(a), sin(a)) * (uLights.y * sqrt(k)) * vec2(uSize.y * uSize.z, 1.0);\n"
    "            vec3 s = textureLod(uColor, q, 0.0).rgb;\n"
    "            float b = max(dot(s, vec3(0.299, 0.587, 0.114)) - 0.72, 0.0) / 0.28;\n"
    "            if (uLights.z < 0.5 || b > 0.0)\n" /* port 12316: a tap that isn't bright adds nothing: no distance read */
    "            {\n"
    "                float ds = textureLod(uNd, q, 0.0).w;\n"
    "                float fs = ds > 0.0 ? 1.0 - fogKeep(ds) : 0.0;\n"
    "                glow += s * (b * fs * (1.0 - k));\n"
    "            }\n"
    "        }\n"
    "        o += glow * (uLights.x / 6.0) * (0.5 + 0.5 * f1);\n"
    "    }\n"
    "    if (uMode.z > 0.5)\n"
    "        o += (jit - 0.5) * (1.0 / 255.0);\n"
    "    finalColor = vec4(clamp(o, 0.0, 1.0), c.a);\n"
    "}\n";

static struct
{
    int tried, ok, debug;
    GLuint11710 p;
    GLint11710 uColor, uNd, uVr0, uVr1, uVr2, uTorchP, uTorchD, uTorchC, uFogC, uMode, uUpV, uCurve, uGround, uLights;
    unsigned long frames;
} s11790;

static int make11790(void)
{
#define G g_sfxGl11710
    if (s11790.tried)
        return s11790.ok;
    s11790.tried = 1;
    s11790.p = ps2xSfx11710Program(kFsVol11790, "fog volume");
    if (!s11790.p)
        return 0;
    s11790.uColor = G.GetUniformLocation(s11790.p, "uColor");
    s11790.uNd = G.GetUniformLocation(s11790.p, "uNd");
    s11790.uVr0 = G.GetUniformLocation(s11790.p, "uVr0");
    s11790.uVr1 = G.GetUniformLocation(s11790.p, "uVr1");
    s11790.uVr2 = G.GetUniformLocation(s11790.p, "uVr2");
    s11790.uTorchP = G.GetUniformLocation(s11790.p, "uTorchP");
    s11790.uTorchD = G.GetUniformLocation(s11790.p, "uTorchD");
    s11790.uTorchC = G.GetUniformLocation(s11790.p, "uTorchC");
    s11790.uFogC = G.GetUniformLocation(s11790.p, "uFogC");
    s11790.uMode = G.GetUniformLocation(s11790.p, "uMode");
    s11790.uUpV = G.GetUniformLocation(s11790.p, "uUpV");
    s11790.uCurve = G.GetUniformLocation(s11790.p, "uCurve"); /* port 12303 */
    s11790.uGround = G.GetUniformLocation(s11790.p, "uGround"); /* port 12304 */
    s11790.uLights = G.GetUniformLocation(s11790.p, "uLights"); /* port 12305 */
    s11790.ok = 1;
    fprintf(stderr, "[librw] port 11790: the fog volume's shader built\n");
    return 1;
#undef G
}

int ps2xVol11790Pass(void)
{
#define G g_sfxGl11710
    const Ps2xSfx11710Frame *f = ps2xSfx11710FrameNow();
    const int vol = s_vol11790, drift = s_style11790 == 1 && f && f->outdoor, high = s_q11790 > 0; /* (port 14405: SOFT DRIFTING only) */
    const int modern = s_style11790 == 2; /* port 14405: MODERN, indoors and out */
    const int ground = f && f->outdoor && ps2xGroundFog12304Available() ? ps2xGroundFog12304Level() : 0; /* port 12304: outdoors */
    const int lights = ps2xFogLights12305Available() ? ps2xFogLights12305Level() : 0; /* port 12305 */
    GLuint11710 nd, copy;
    float steps;
    if (!f || !ps2xVol11790Wanted())
        return 0;
    if (f->fog[0] < 0.5f) /* (no fog in this room: nothing to move or light) */
        return 0;
    if (!vol && !drift && !high && !ground && !lights && !modern && !ps2xFogEdge15001Level()) /* (port 15001: + FOG EDGE SOFT) */
        return 0;
    if (!make11790())
    {
        s_gaveUp11790 = 1;
        fprintf(stderr, "[librw] port 11790: the fog volume gave up for this run (see the line above)\n");
        return 0;
    }
    nd = ps2xSfx11710Normals();
    copy = ps2xSfx11710Copy();
    if (!nd || !copy)
    {
        s_gaveUp11790 = 1;
        fprintf(stderr, "[librw] port 11790: the fog volume gave up for this run (no %s)\n", !nd ? "distance picture" : "picture copy");
        return 0;
    }
    steps = vol == 2 ? 16.0f : vol == 1 ? 8.0f : 6.0f;
    if (ground && steps < 12.0f) /* port 12304: the layer needs a few more */
        steps = 12.0f;
    G.UseProgram(s11790.p);
    ps2xSfx11710FrameUniforms(s11790.p);
    G.Uniform4f(s11790.uVr0, f->view[0], f->view[1], f->view[2], f->view[3]);
    G.Uniform4f(s11790.uVr1, f->view[4], f->view[5], f->view[6], f->view[7]);
    G.Uniform4f(s11790.uVr2, f->view[8], f->view[9], f->view[10], f->view[11]);
    G.Uniform4f(s11790.uTorchP, f->torchPos[0], f->torchPos[1], f->torchPos[2], f->torchOn ? 1.0f : 0.0f);
    G.Uniform4f(s11790.uTorchD, f->torchDir[0], f->torchDir[1], f->torchDir[2], f->torchCos > 0.3f && f->torchCos < 0.999f ? f->torchCos : 0.866f);
    G.Uniform4f(s11790.uTorchC, f->torchColor[0], f->torchColor[1], f->torchColor[2], vol == 2 ? 1.0f : vol == 1 ? 0.7f : 0.0f);
    G.Uniform4f(s11790.uFogC, f->fogColor[0], f->fogColor[1], f->fogColor[2], drift ? 1.0f : 0.0f);
    G.Uniform4f(s11790.uMode, steps, high ? 1.0f : 0.0f, high || modern ? 1.0f : 0.0f, f->time); /* (port 14405: MODERN dithered) */
    G.Uniform4f(s11790.uUpV, f->up[0], f->up[1], f->up[2], 0.0f);
    G.Uniform4f(s11790.uGround, ground == 2 ? 0.22f : ground == 1 ? 0.10f : 0.0f, ground == 2 ? 1.0f : 0.6f, 0.0f, 0.0f); /* port 12304 */
    G.Uniform4f(s11790.uLights, lights ? 1.0f : 0.0f, 0.06f, ps2xFogCheaper12316() ? 1.0f : 0.0f,
                ps2xFogEdge15001Level() > 0 ? 1.0f : 0.0f); /* port 12305 (port 12316: z; port 15001: w FOG EDGE SOFT) */
    G.Uniform4f(s11790.uCurve, s_q11790 == 3 ? 2.0f : s_q11790 == 2 ? 1.0f : 0.0f, s_q11790 == 2 ? 0.45f : s_q11790 == 3 ? 0.25f : modern ? 0.35f : 0.0f,
                modern ? 1.0f : 0.0f, f->outdoor ? 0.09f : 0.22f); /* port 12303 (port 14405: z MODERN, w its height falloff a metre: outdoors 0.09, indoors 0.22) */
    ps2xSfx11710Tex(0, copy, s11790.uColor);
    ps2xSfx11710Tex(1, nd, s11790.uNd);
    ps2xSfx11710Draw(f->fbo, f->w, f->h);
    ps2xSfx11710Changed();
    ++s11790.frames;
    if (s11790.frames == 1u || s11790.frames % 1800u == 0u)
        fprintf(stderr, "[librw] port 11790: fog volume: %lu frames (VOLUMETRIC FOG %s, FOG STYLE %s%s, DISTANCE FOG QUALITY %s; fog %.1f-%.1f, torch %s)\n",
                s11790.frames, kVolMenu[clamp11790(vol, 3)], kStyleMenu[clamp11790(s_style11790, 3)],
                s_style11790 == 1 && !f->outdoor ? " (indoors: not here)" : "", kQMenu[clamp11790(s_q11790, 4)], f->fog[2], f->fog[1], f->torchOn ? "on" : "off");
    return 1;
#undef G
}
