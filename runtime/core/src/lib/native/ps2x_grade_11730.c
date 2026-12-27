/* port 11730: COLOR GRADING (see ps2x_grade_11730.h). Plain C. */
#include "ps2x_grade_11730.h"

#include "ps2x_scenefx_11710.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N11730 32 /* the table's size per colour */

static int s_level11730 = 0;
static int s_gaveUp11730 = 0;

int ps2xGrade11730Available(void)
{
#if defined(__vita__) || defined(__3DS__) || defined(_3DS)
    return 0;
#else
    static int v = -1;
    if (v < 0)
    {
        v = ps2xSfx11710Env("PS2X_11730_OFF") ? 0 : 1;
        fprintf(stderr, "[librw] port 11730: COLOR GRADING %s\n",
                v ? "available (PC SETTINGS > Graphics; PS2X_11730_OFF=1: never drawn)" : "never drawn (PS2X_11730_OFF=1)");
    }
    return v && ps2xSfx11710Available();
#endif
}

int ps2xGrade14404On(void)
{
    static int v = -1;
    if (v < 0)
    {
        v = ps2xSfx11710Env("PS2X_14404_OFF") ? 0 : 1;
        fprintf(stderr, "[librw] port 14404: COLOR GRADING %s\n", v ? "OFF / ENHANCED (PS2X_14404_OFF=1: the five looks)" : "the five looks, as before (PS2X_14404_OFF=1)");
    }
    return v;
}
int ps2xGrade11730Level(void) { return s_level11730; }
void ps2xGrade11730SetLevel(int level)
{
    s_level11730 = level < 0 || level >= kGrade11730Count ? 0 : level;
    if (ps2xGrade14404On() && s_level11730 != kGrade11730Off) /* port 14404: any look is ENHANCED */
        s_level11730 = kGrade11730Enhanced;
    else if (!ps2xGrade14404On() && s_level11730 == kGrade11730Enhanced) /* (off: the five looks only) */
        s_level11730 = kGrade11730Off;
}
int ps2xGrade11730Wanted(void) { return s_level11730 > 0 && !s_gaveUp11730 && ps2xGrade11730Available(); }

static const char *const kIni11730[kGrade11730Count] = {"off", "ps2tv", "film", "cold", "warm", "enhanced"}; /* (port 14404: + enhanced) */
static const char *const kMenu11730[kGrade11730Count] = {"OFF", "PS2 TV", "FILM", "COLD", "WARM", "ENHANCED"};

const char *ps2xGrade11730IniName(int level) { return kIni11730[level < 0 || level >= kGrade11730Count ? 0 : level]; }
const char *ps2xGrade11730MenuName(int level) { return kMenu11730[level < 0 || level >= kGrade11730Count ? 0 : level]; }

int ps2xGrade11730Parse(const char *t)
{
    int i;
    char w[16];
    size_t n = 0;
    if (!t)
        return 0;
    while (*t == ' ' || *t == '\t')
        ++t;
    if (t[0] >= '0' && t[0] <= '9')
        return atoi(t) >= 0 && atoi(t) < kGrade11730Count ? atoi(t) : 0;
    for (; *t && n + 1 < sizeof w; ++t) /* (letters only, small: "PS2 TV" = "ps2tv") */
        if ((*t >= 'a' && *t <= 'z') || (*t >= '0' && *t <= '9'))
            w[n++] = *t;
        else if (*t >= 'A' && *t <= 'Z')
            w[n++] = (char)(*t - 'A' + 'a');
    w[n] = 0;
    for (i = 0; i < kGrade11730Count; ++i)
        if (strcmp(w, kIni11730[i]) == 0)
            return i;
    return 0;
}

/* ---------------------------------------------------------------- the looks */
static float clamp01(float x) { return x < 0.0f ? 0.0f : x > 1.0f ? 1.0f : x; }
static float luma(const float c[3]) { return 0.2126f * c[0] + 0.7152f * c[1] + 0.0722f * c[2]; }

static void saturate(float c[3], float s)
{
    const float l = luma(c);
    int i;
    for (i = 0; i < 3; ++i)
        c[i] = l + (c[i] - l) * s;
}

/* a soft S around the middle: k 0 = none, 1 = a full smoothstep */
static float scurve(float x, float k)
{
    const float s = x * x * (3.0f - 2.0f * x);
    return x + (s - x) * k;
}

void ps2xGrade11730Look(int level, float c[3])
{
    int i;
    float l, sh, hi;
    for (i = 0; i < 3; ++i)
        c[i] = clamp01(c[i]);
    switch (level)
    {
    case kGrade11730Ps2Tv:
        /* a CRT's gamma (~2.4) on the PS2's picture made for it, against a PC screen's 2.2: mid-tones deeper */
        for (i = 0; i < 3; ++i)
            c[i] = powf(c[i], 2.4f / 2.2f);
        saturate(c, 1.10f);
        for (i = 0; i < 3; ++i) /* (the last 1 % of black crushed, as a TV's black level) */
            c[i] = (c[i] - 0.01f) / 0.99f;
        break;
    case kGrade11730Film:
        for (i = 0; i < 3; ++i)
            c[i] = scurve(c[i], 0.35f);
        l = luma(c);
        sh = (1.0f - l) * (1.0f - l); /* shadows blue-green, highlights warm */
        hi = l * l;
        c[0] += -0.025f * sh + 0.030f * hi;
        c[1] += 0.010f * sh + 0.010f * hi;
        c[2] += 0.030f * sh - 0.030f * hi;
        saturate(c, 0.92f);
        break;
    case kGrade11730Cold:
        saturate(c, 0.72f);
        l = luma(c);
        sh = 4.0f * l * (1.0f - l); /* the cast mostly in the mid-tones */
        c[0] *= 1.0f - 0.06f * sh;
        c[1] *= 1.0f + 0.01f * sh;
        c[2] *= 1.0f + 0.06f * sh;
        for (i = 0; i < 3; ++i)
            c[i] = scurve(c[i], 0.15f);
        break;
    case kGrade11730Enhanced:
        /* port 14404: a vibrance: each pixel's colour pushed out from its own grey by an amount that is 0 for
           nearly grey pixels (saturation under 0.04, full from 0.16), most for the mid-saturated ones and less for
           the strong ones (1 - saturation), at most +45 %; then a gentle S for a little more contrast, the middle
           grey staying where it is */
        {
            float mx = c[0] > c[1] ? (c[0] > c[2] ? c[0] : c[2]) : (c[1] > c[2] ? c[1] : c[2]);
            float mn = c[0] < c[1] ? (c[0] < c[2] ? c[0] : c[2]) : (c[1] < c[2] ? c[1] : c[2]);
            float sat = mx > 1e-4f ? (mx - mn) / mx : 0.0f;
            float t = clamp01((sat - 0.04f) / 0.12f);
            t = t * t * (3.0f - 2.0f * t);
            saturate(c, 1.0f + 0.45f * t * (1.0f - 0.5f * sat));
            for (i = 0; i < 3; ++i)
                c[i] = scurve(clamp01(c[i]), 0.12f);
        }
        break;
    case kGrade11730Warm:
        l = luma(c);
        sh = 4.0f * l * (1.0f - l);
        c[0] *= 1.0f + 0.07f * sh;
        c[1] *= 1.0f + 0.02f * sh;
        c[2] *= 1.0f - 0.10f * sh;
        saturate(c, 0.90f);
        for (i = 0; i < 3; ++i)
            c[i] = 0.02f + c[i] * 0.97f; /* (soft: blacks lifted a little, whites a little lower) */
        break;
    default:
        break;
    }
    for (i = 0; i < 3; ++i)
        c[i] = clamp01(c[i]);
}

/* ---------------------------------------------------------------- the shader */
static const char kFsGrade11730[] = PS2X_SFX11710_GLSL
    "uniform sampler2D uColor;  // the picture now\n"
    "uniform sampler2D uLut;    // 32 slices of 32 x 32 side by side (red across, green down, blue the slice)\n"
    "uniform vec4 uMode;        // debug (1: only the left half), -, -, -\n"
    "vec3 lut(vec3 c)\n"
    "{\n"
    "    c = clamp(c, 0.0, 1.0);\n"
    "    float b = c.b * 31.0;\n"
    "    float b0 = floor(b);\n"
    "    float b1 = min(b0 + 1.0, 31.0);\n"
    "    vec2 rg = (c.rg * 31.0 + 0.5) / vec2(1024.0, 32.0);\n"
    "    vec3 s0 = textureLod(uLut, vec2(rg.x + b0 / 32.0, rg.y), 0.0).rgb;\n"
    "    vec3 s1 = textureLod(uLut, vec2(rg.x + b1 / 32.0, rg.y), 0.0).rgb;\n"
    "    return mix(s0, s1, b - b0);\n"
    "}\n"
    "void main()\n"
    "{\n"
    "    vec4 col = textureLod(uColor, vUv, 0.0);\n"
    "    if (uMode.x > 0.5 && vUv.x >= 0.5) { finalColor = col; return; }\n"
    "    finalColor = vec4(lut(col.rgb), col.a);\n"
    "}\n";

#define K_TEXTURE_2D 0x0DE1
#define K_RGBA 0x1908
#define K_UNSIGNED_BYTE 0x1401

static struct
{
    int tried, ok, debug;
    GLuint11710 prog, lutTex, lutFbo;
    GLint11710 pColor, pLut, pMode;
    int lutW, lutH, lutLevel;
    unsigned long frames;
} s11730;

static int make11730(void)
{
#define G g_sfxGl11710
    if (s11730.tried)
        return s11730.ok;
    s11730.tried = 1;
    s11730.debug = ps2xSfx11710Env("PS2X_11730_DEBUG");
    s11730.prog = ps2xSfx11710Program(kFsGrade11730, "color grading");
    if (!s11730.prog)
        return 0;
    s11730.pColor = G.GetUniformLocation(s11730.prog, "uColor");
    s11730.pLut = G.GetUniformLocation(s11730.prog, "uLut");
    s11730.pMode = G.GetUniformLocation(s11730.prog, "uMode");
    s11730.lutLevel = -1;
    s11730.ok = 1;
    fprintf(stderr, "[librw] port 11730: COLOR GRADING's shader built%s\n",
            s11730.debug ? " (PS2X_11730_DEBUG=1: only the left half graded)" : "");
    return 1;
#undef G
}

/* the table for this look (made again when the look changes) */
static int lut11730(int level)
{
#define G g_sfxGl11710
    static unsigned char px[N11730 * N11730 * N11730 * 4];
    int r, g, b;
    if (s11730.lutLevel == level && s11730.lutTex)
        return 1;
    if (!ps2xSfx11710Target(&s11730.lutTex, NULL, &s11730.lutW, &s11730.lutH, N11730 * N11730, N11730, 0, 1))
        return 0;
    for (b = 0; b < N11730; ++b)
        for (g = 0; g < N11730; ++g)
            for (r = 0; r < N11730; ++r)
            {
                float c[3];
                unsigned char *p = px + 4 * ((size_t)g * N11730 * N11730 + (size_t)b * N11730 + (size_t)r);
                c[0] = (float)r / (N11730 - 1);
                c[1] = (float)g / (N11730 - 1);
                c[2] = (float)b / (N11730 - 1);
                ps2xGrade11730Look(level, c);
                p[0] = (unsigned char)(c[0] * 255.0f + 0.5f);
                p[1] = (unsigned char)(c[1] * 255.0f + 0.5f);
                p[2] = (unsigned char)(c[2] * 255.0f + 0.5f);
                p[3] = 255;
            }
    G.BindTexture(K_TEXTURE_2D, s11730.lutTex);
    G.TexImage2D(K_TEXTURE_2D, 0, 0x8058 /* RGBA8 */, N11730 * N11730, N11730, 0, K_RGBA, K_UNSIGNED_BYTE, px);
    s11730.lutLevel = level;
    fprintf(stderr, "[librw] port 11730: COLOR GRADING table made for %s\n", ps2xGrade11730MenuName(level));
    return 1;
#undef G
}

int ps2xGrade11730Pass(void)
{
#define G g_sfxGl11710
    const Ps2xSfx11710Frame *f = ps2xSfx11710FrameNow();
    const int level = s_level11730;
    GLuint11710 copy;
    if (!ps2xGrade11730Wanted())
        return 0;
    if (!make11730() || !lut11730(level))
    {
        s_gaveUp11730 = 1;
        fprintf(stderr, "[librw] port 11730: COLOR GRADING gave up for this run (see the line above)\n");
        return 0;
    }
    copy = ps2xSfx11710Copy();
    if (!copy)
        return 0;
    G.UseProgram(s11730.prog);
    ps2xSfx11710FrameUniforms(s11730.prog);
    G.Uniform4f(s11730.pMode, s11730.debug ? 1.0f : 0.0f, 0.0f, 0.0f, 0.0f);
    ps2xSfx11710Tex(0, copy, s11730.pColor);
    ps2xSfx11710Tex(1, s11730.lutTex, s11730.pLut);
    ps2xSfx11710Draw(f->fbo, f->w, f->h);
    ps2xSfx11710Changed();
    ++s11730.frames;
    if (s11730.frames == 1u || s11730.frames % 1800u == 0u)
        fprintf(stderr, "[librw] port 11730: COLOR GRADING %s: %lu frames (%d x %d)\n", ps2xGrade11730MenuName(level),
                s11730.frames, f->w, f->h);
    return 1;
#undef G
}
