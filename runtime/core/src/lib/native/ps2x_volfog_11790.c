/* port 11790: the fog volume: VOLUMETRIC FOG, FOG STYLE, DISTANCE FOG QUALITY (see ps2x_volfog_11790.h). Plain C. */
#include "ps2x_volfog_11790.h"

#include "ps2x_scenefx_11710.h"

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
static const char *const kStyleIni[2] = {"original", "drifting"}, *const kStyleMenu[2] = {"ORIGINAL", "SOFT DRIFTING"};
static const char *const kQIni[2] = {"original", "high"}, *const kQMenu[2] = {"ORIGINAL", "HIGH"};

int ps2xVol11790Level(void) { return s_vol11790; }
void ps2xVol11790SetLevel(int level) { s_vol11790 = clamp11790(level, 3); }
int ps2xVol11790Parse(const char *t) { return parse3(t, 'h', 'l'); }
const char *ps2xVol11790IniName(int level) { return kVolIni[clamp11790(level, 3)]; }
const char *ps2xVol11790MenuName(int level) { return kVolMenu[clamp11790(level, 3)]; }

int ps2xFogStyle11790Level(void) { return s_style11790; }
void ps2xFogStyle11790SetLevel(int level) { s_style11790 = clamp11790(level, 2); }
int ps2xFogStyle11790Parse(const char *t) { return parse3(t, 0, 'd') != 0 || (t && (t[0] == 's' || t[0] == 'S')) ? 1 : 0; }
const char *ps2xFogStyle11790IniName(int level) { return kStyleIni[clamp11790(level, 2)]; }
const char *ps2xFogStyle11790MenuName(int level) { return kStyleMenu[clamp11790(level, 2)]; }

int ps2xFogQ11790Level(void) { return s_q11790; }
void ps2xFogQ11790SetLevel(int level) { s_q11790 = clamp11790(level, 2); }
int ps2xFogQ11790Parse(const char *t) { return parse3(t, 'h', 0) != 0 ? 1 : 0; }
const char *ps2xFogQ11790IniName(int level) { return kQIni[clamp11790(level, 2)]; }
const char *ps2xFogQ11790MenuName(int level) { return kQMenu[clamp11790(level, 2)]; }

int ps2xVol11790Wanted(void)
{
    return !s_gaveUp11790 && (s_vol11790 > 0 || s_style11790 > 0 || s_q11790 > 0) && ps2xVol11790Available();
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
    "    vec3 beam = vec3(0.0);\n"
    "    float n = max(uMode.x, 1.0);\n"
    "    float dt = D / n;\n"
    "    bool torch = uTorchP.w > 0.5 && uTorchC.w > 0.0;\n"
    "    vec3 TD = normalize(uTorchD.xyz + vec3(0.0, 0.0, 1e-6));\n"
    "    for (int i = 0; i < 16; ++i)\n"
    "    {\n"
    "        if (float(i) < n)\n"
    "        {\n"
    "            float t = (float(i) + jit) * dt;\n"
    "            vec3 P = ray * t;\n"
    "            float m = drift11790(P) * height11790(P);\n"
    "            float g = (t >= fStart && t <= fEnd) ? grow * m : 0.0;\n"
    "            if (torch)\n"
    "            {\n"
    "                vec3 L = P - uTorchP.xyz;\n"
    "                float l = length(L);\n"
    "                float cone = smoothstep(uTorchD.w, mix(uTorchD.w, 1.0, 0.35), dot(L / max(l, 1e-4), TD));\n"
    "                float fade = 1.0 / (1.0 + l * l * (1.0 / 36.0));\n"
    "                beam += uTorchC.rgb * (cone * fade * grow * m * dt * (1.0 - clamp(f1, 0.0, 1.0)));\n"
    "            }\n"
    "            float g0 = (t >= fStart && t <= fEnd) ? 1.0 : 0.0;\n"
    "            gm += g0 * m;\n"
    "            g1 += g0;\n"
    "            f1 += g * dt;\n"
    "        }\n"
    "    }\n"
    "    f1 = sky || g1 < 0.5 ? f0 : f0 * gm / g1;\n" /* (the game's amount, moved by the samples' average m: smooth) */
    "    f1 = clamp(f1, 0.0, 1.0);\n"
    "    vec3 F = uFogC.rgb;\n"
    "    float keep = max(1.0 - f0, 0.03);\n"
    "    vec3 o = f1 >= f0 ? c.rgb + (F - c.rgb) * ((f1 - f0) / keep)\n"
    "                      : F + (c.rgb - F) * min((1.0 - f1) / keep, 2.5);\n"
    "    o += beam * uTorchC.w;\n"
    "    if (uMode.z > 0.5)\n"
    "        o += (jit - 0.5) * (1.0 / 255.0);\n"
    "    finalColor = vec4(clamp(o, 0.0, 1.0), c.a);\n"
    "}\n";

static struct
{
    int tried, ok, debug;
    GLuint11710 p;
    GLint11710 uColor, uNd, uVr0, uVr1, uVr2, uTorchP, uTorchD, uTorchC, uFogC, uMode, uUpV;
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
    s11790.ok = 1;
    fprintf(stderr, "[librw] port 11790: the fog volume's shader built\n");
    return 1;
#undef G
}

int ps2xVol11790Pass(void)
{
#define G g_sfxGl11710
    const Ps2xSfx11710Frame *f = ps2xSfx11710FrameNow();
    const int vol = s_vol11790, drift = s_style11790 > 0 && f && f->outdoor, high = s_q11790 > 0;
    GLuint11710 nd, copy;
    float steps;
    if (!f || !ps2xVol11790Wanted())
        return 0;
    if (f->fog[0] < 0.5f) /* (no fog in this room: nothing to move or light) */
        return 0;
    if (!vol && !drift && !high)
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
    G.UseProgram(s11790.p);
    ps2xSfx11710FrameUniforms(s11790.p);
    G.Uniform4f(s11790.uVr0, f->view[0], f->view[1], f->view[2], f->view[3]);
    G.Uniform4f(s11790.uVr1, f->view[4], f->view[5], f->view[6], f->view[7]);
    G.Uniform4f(s11790.uVr2, f->view[8], f->view[9], f->view[10], f->view[11]);
    G.Uniform4f(s11790.uTorchP, f->torchPos[0], f->torchPos[1], f->torchPos[2], f->torchOn ? 1.0f : 0.0f);
    G.Uniform4f(s11790.uTorchD, f->torchDir[0], f->torchDir[1], f->torchDir[2], f->torchCos > 0.3f && f->torchCos < 0.999f ? f->torchCos : 0.866f);
    G.Uniform4f(s11790.uTorchC, f->torchColor[0], f->torchColor[1], f->torchColor[2], vol == 2 ? 1.0f : vol == 1 ? 0.7f : 0.0f);
    G.Uniform4f(s11790.uFogC, f->fogColor[0], f->fogColor[1], f->fogColor[2], drift ? 1.0f : 0.0f);
    G.Uniform4f(s11790.uMode, steps, high ? 1.0f : 0.0f, high ? 1.0f : 0.0f, f->time);
    G.Uniform4f(s11790.uUpV, f->up[0], f->up[1], f->up[2], 0.0f);
    ps2xSfx11710Tex(0, copy, s11790.uColor);
    ps2xSfx11710Tex(1, nd, s11790.uNd);
    ps2xSfx11710Draw(f->fbo, f->w, f->h);
    ps2xSfx11710Changed();
    ++s11790.frames;
    if (s11790.frames == 1u || s11790.frames % 1800u == 0u)
        fprintf(stderr, "[librw] port 11790: fog volume: %lu frames (VOLUMETRIC FOG %s, FOG STYLE %s%s, DISTANCE FOG QUALITY %s; fog %.1f-%.1f, torch %s)\n",
                s11790.frames, kVolMenu[clamp11790(vol, 3)], kStyleMenu[clamp11790(s_style11790, 2)],
                s_style11790 && !f->outdoor ? " (indoors: not here)" : "", kQMenu[high], f->fog[2], f->fog[1], f->torchOn ? "on" : "off");
    return 1;
#undef G
}
