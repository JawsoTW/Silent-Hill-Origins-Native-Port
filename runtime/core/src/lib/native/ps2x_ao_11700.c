/* port 11700: AMBIENT OCCLUSION (see ps2x_ao_11700.h). Plain C.
   GTAO after Intel's XeGTAO, https://github.com/GameTechDev/XeGTAO -- MIT licence:
     Copyright (C) 2016-2021, Intel Corporation
     Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
     documentation files (the "Software"), to deal in the Software without restriction, including without limitation
     the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and
     to permit persons to whom the Software is furnished to do so, subject to the following conditions: The above
     copyright notice and this permission notice shall be included in all copies or substantial portions of the
     Software. THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT
     LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT
     SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION
     OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
     DEALINGS IN THE SOFTWARE.
   Written for this game in GLSL 330 (no compute, no integer or bit work, fixed loop counts: DIRECTX 9's shader model
   3 gets it through the shared base's GLSL -> HLSL path).
   Port 11710: runs as the first pass of the scene effects base (ps2x_scenefx_11710.c), which owns the OpenGL
   calls, the distance + normal picture, the picture copy and putting the alpha back. */
#include "ps2x_ao_11700.h"
#include "ps2x_scenefx_11710.h" /* port 11710: the shared base it runs on */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------------------------------------------------------------- the option */
static int s_level11700 = 0;   /* 0 OFF (the default), 1 LOW, 2 HIGH */
static int s_gaveUp11700 = 0;  /* a shader or target couldn't be made: off for the run (logged once) */

static int envOn11700(const char *name)
{
    const char *e = getenv(name);
    return e && e[0] && e[0] != '0';
}

int ps2xAo11700Available(void)
{
#if defined(__vita__) || defined(__3DS__) || defined(_3DS)
    return 0; /* (12-24: not on the handhelds) */
#else
    static int v = -1;
    if (v < 0)
    {
        v = envOn11700("PS2X_11700_OFF") ? 0 : 1;
        fprintf(stderr, "[librw] port 11700: AMBIENT OCCLUSION %s\n",
                v ? "available (PC SETTINGS > Graphics; PS2X_11700_OFF=1: never drawn)" : "never drawn (PS2X_11700_OFF=1)");
    }
    return v;
#endif
}

int ps2xAo11700Level(void) { return s_level11700; }

void ps2xAo11700SetLevel(int level)
{
    s_level11700 = level < 0 ? 0 : level > 2 ? 2 : level;
}

int ps2xAo11700Parse(const char *t)
{
    if (!t)
        return 0;
    while (*t == ' ' || *t == '\t')
        ++t;
    if ((t[0] == 'h' || t[0] == 'H') || t[0] == '2')
        return 2;
    if ((t[0] == 'l' || t[0] == 'L') || t[0] == '1')
        return 1;
    return 0;
}

const char *ps2xAo11700IniName(int level) { return level == 2 ? "high" : level == 1 ? "low" : "off"; }
/* port 12300 (12-24: "can you just say what the AO is instead of low and high?"): the menu names the
   method, GTAO (ground-truth ambient occlusion), and the size it is worked out at; the ini keeps low / high.
   PS2X_12300_OFF=1: LOW / HIGH */
const char *ps2xAo11700MenuName(int level)
{
    static int names = -1;
    if (names < 0)
        names = ps2xSfx11710Env("PS2X_12300_OFF") ? 0 : 1;
    if (names)
        return level == 2 ? "GTAO FULL" : level == 1 ? "GTAO HALF" : "OFF";
    return level == 2 ? "HIGH" : level == 1 ? "LOW" : "OFF";
}

int ps2xAo11700Wanted(void)
{
    return s_level11700 > 0 && !s_gaveUp11700 && ps2xAo11700Available() && ps2xSfx11710Available();
}

/* ---------------------------------------------------------------- the shaders */
/* 2: the occlusion (GTAO). SLICES / STEPS / the radius come in as #defines (LOW / HIGH) */
#define AO11700_MAIN                                                                                                 \
    "uniform sampler2D uNd;   // pass 1's picture\n"                                                                 \
    "uniform vec4 uAo;        // radius (m), crease allowance (rad), final power, largest radius on screen (px)\n"   \
    "uniform vec4 uAoSize;    // this pass's picture: w, h, 1 / w, 1 / h\n"                                         \
    "const float PI = 3.14159265;\n"                                                                                 \
    "float fastAcos(float x)\n"                                                                                      \
    "{\n"                                                                                                            \
    "    float ax = abs(x);\n"                                                                                       \
    "    float r = (-0.0187293 * ax + 0.0742610) * ax - 0.2121144;\n"                                                \
    "    r = (r * ax + 1.5707288) * sqrt(max(1.0 - ax, 0.0));\n"                                                     \
    "    return x >= 0.0 ? r : PI - r;\n"                                                                            \
    "}\n"                                                                                                            \
    "void main()\n"                                                                                                  \
    "{\n"                                                                                                            \
    "    vec4 c = textureLod(uNd, vUv, 0.0);\n"                                                                      \
    "    if (c.w <= 0.0) { finalColor = vec4(1.0); return; }\n"                                                     \
    "    vec3 P = viewAt(vUv, c.w);\n"                                                                               \
    "    vec3 V = -normalize(P);\n"                                                                                  \
    "    // the normal smoothed over gentle folds (a low-poly model's panels; Homecoming's barrel stripes): the\n"   \
    "    // neighbours 3 pixels away that face within ~35 degrees and lie on the same surface\n"                      \
    "    vec3 N = c.xyz;\n"                                                                                          \
    "    {\n"                                                                                                        \
    "        vec3 sum = c.xyz;\n"                                                                                    \
    "        for (int j = -1; j <= 1; ++j)\n"                                                                        \
    "            for (int i = -1; i <= 1; ++i)\n"                                                                    \
    "            {\n"                                                                                                \
    "                vec4 s = textureLod(uNd, vUv + vec2(float(i), float(j)) * 3.0 * uSize.zw, 0.0);\n"            \
    "                float w = (s.w > 0.0 && dot(s.xyz, c.xyz) > 0.82 && abs(s.w - c.w) < 0.04 * c.w + 0.03) ? 1.0 : 0.0;\n" \
    "                sum += s.xyz * w;\n"                                                                            \
    "            }\n"                                                                                                \
    "        N = normalize(sum);\n"                                                                                  \
    "    }\n"                                                                                                        \
    "    // how far the radius reaches on the screen, in this pass's pixels\n"                                       \
    "    float pxPerM = 0.5 * uAoSize.y * abs(uProjB.y) / c.w;\n"                                                    \
    "    float scrR = min(uAo.x * pxPerM, uAo.w);\n"                                                                 \
    "    if (scrR < 1.5) { finalColor = vec4(1.0); return; }\n"                                                      \
    "    float falloffRange = 0.615 * uAo.x;\n"                                                                      \
    "    float falloffMul = -1.0 / falloffRange;\n"                                                                  \
    "    float falloffAdd = (uAo.x - falloffRange) / falloffRange + 1.0;\n"                                          \
    "    // noise per pixel (interleaved gradient noise), smoothed away by pass 3's 4 x 4\n"                          \
    "    float n0 = fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715))));\n"               \
    "    float n1 = fract(52.9829189 * fract(dot(gl_FragCoord.xy + vec2(5.0, 11.0), vec2(0.06711056, 0.00583715))));\n" \
    "    float vis = 0.0, open = 0.0;\n"                                                                             \
    "    for (int s = 0; s < SLICES; ++s)\n"                                                                         \
    "    {\n"                                                                                                        \
    "        float phi = (float(s) + n0) * (PI / float(SLICES));\n"                                                  \
    "        vec2 sdir = vec2(cos(phi), sin(phi));\n"                                                                \
    "        // the same screen direction in view space (whatever way the projection turns x and y)\n"              \
    "        vec3 dirV = normalize(vec3(sdir.x / uProjB.x, sdir.y / uProjB.y, 0.0));\n"                              \
    "        vec3 ortho = dirV - V * dot(dirV, V);\n"                                                                \
    "        vec3 axis = normalize(cross(ortho, V));\n"                                                              \
    "        vec3 pn = N - axis * dot(N, axis);\n"                                                                   \
    "        float projLen = length(pn);\n"                                                                          \
    "        float cosN = clamp(dot(pn, V) / max(projLen, 1e-5), -1.0, 1.0);\n"                                      \
    "        float n = (dot(ortho, pn) < 0.0 ? -1.0 : 1.0) * fastAcos(cosN);\n"                                      \
    "        float low0 = cos(n + PI * 0.5), low1 = cos(n - PI * 0.5);\n"                                            \
    "        float hc0 = low0, hc1 = low1;\n"                                                                        \
    "        for (int j = 0; j < STEPS; ++j)\n"                                                                      \
    "        {\n"                                                                                                    \
    "            float t = (float(j) + n1) / float(STEPS);\n"                                                        \
    "            t = t * t;\n"                                                                                       \
    "            vec2 off = sdir * max(t * scrR, 1.0 + float(j));\n"                                                 \
    "            off = floor(off + 0.5) * uAoSize.zw;\n"                                                             \
    "            vec4 a = textureLod(uNd, vUv + off, 0.0);\n"                                                        \
    "            vec4 b = textureLod(uNd, vUv - off, 0.0);\n"                                                        \
    "            if (a.w > 0.0)\n"                                                                                   \
    "            {\n"                                                                                                \
    "                vec3 d0 = viewAt(vUv + off, a.w) - P;\n"                                                        \
    "                float l0 = length(d0);\n"                                                                       \
    "                float w0 = clamp(l0 * falloffMul + falloffAdd, 0.0, 1.0);\n"                                    \
    "                hc0 = max(hc0, mix(low0, dot(d0 / max(l0, 1e-5), V), w0));\n"                                   \
    "            }\n"                                                                                                \
    "            if (b.w > 0.0)\n"                                                                                   \
    "            {\n"                                                                                                \
    "                vec3 d1 = viewAt(vUv - off, b.w) - P;\n"                                                        \
    "                float l1 = length(d1);\n"                                                                       \
    "                float w1 = clamp(l1 * falloffMul + falloffAdd, 0.0, 1.0);\n"                                    \
    "                hc1 = max(hc1, mix(low1, dot(d1 / max(l1, 1e-5), V), w1));\n"                                   \
    "            }\n"                                                                                                \
    "        }\n"                                                                                                    \
    "        // the crease allowance: what rises less than it above the surface doesn't shade (panels, folds)\n"      \
    "        float h0 = -fastAcos(hc1) - uAo.y;\n"                                                                   \
    "        float h1 = fastAcos(hc0) + uAo.y;\n"                                                                    \
    "        h0 = n + clamp(h0 - n, -PI * 0.5, PI * 0.5);\n"                                                         \
    "        h1 = n + clamp(h1 - n, -PI * 0.5, PI * 0.5);\n"                                                         \
    "        float sn = sin(n);\n"                                                                                   \
    "        float iarc0 = (cosN + 2.0 * h0 * sn - cos(2.0 * h0 - n)) * 0.25;\n"                                     \
    "        float iarc1 = (cosN + 2.0 * h1 * sn - cos(2.0 * h1 - n)) * 0.25;\n"                                     \
    "        vis += projLen * (iarc0 + iarc1);\n"                                                                    \
    "        open += projLen * (cosN + n * sn); // (the same slice with nothing in the way)\n"                          \
    "    }\n"                                                                                                        \
    "    // measured against the same slices with nothing in the way, so open floors and walls seen at a slant stay\n" \
    "    // at 1 (with only a few screen directions their sum isn't 1 there)\n"                                      \
    "    vis = clamp(vis / max(open, 1e-4), 0.0, 1.0);\n"                                                            \
    "    finalColor = vec4(vec3(pow(vis, uAo.z)), 1.0);\n"                                                           \
    "}\n"

static const char kFsAoLow11700[] = PS2X_SFX11710_GLSL "#define SLICES 2\n#define STEPS 4\n" AO11700_MAIN;
static const char kFsAoHigh11700[] = PS2X_SFX11710_GLSL "#define SLICES 3\n#define STEPS 6\n" AO11700_MAIN;

/* 3: blurred (4 x 4 at the occlusion's size, edge-aware by distance) and put into the picture's ambient share */
static const char kFsApply11700[] = PS2X_SFX11710_GLSL
    "uniform sampler2D uColor;  // the picture as the solid meshes left it (alpha: 1 - its ambient share)\n"
    "uniform sampler2D uOcc;    // pass 2\n"
    "uniform sampler2D uNd;     // pass 1\n"
    "uniform vec4 uAoSize;      // pass 2's picture: w, h, 1 / w, 1 / h\n"
    "uniform vec4 uMode;        // debug (1: occlusion | distance), -, -, -\n"
    "void main()\n"
    "{\n"
    "    vec4 col = textureLod(uColor, vUv, 0.0);\n"
    "    float dc = textureLod(uNd, vUv, 0.0).w;\n"
    "    float occ = 1.0;\n"
    "    if (dc > 0.0)\n"
    "    {\n"
    "        vec2 base = (floor(vUv * uAoSize.xy - 1.5) + 0.5) * uAoSize.zw;\n"
    "        float sum = 0.0, wsum = 0.0;\n"
    "        for (int j = 0; j < 4; ++j)\n"
    "            for (int i = 0; i < 4; ++i)\n"
    "            {\n"
    "                vec2 uv = base + vec2(float(i), float(j)) * uAoSize.zw;\n"
    "                float ds = textureLod(uNd, uv, 0.0).w;\n"
    "                float w = ds > 0.0 ? clamp(1.0 - abs(ds - dc) / (0.03 * dc + 0.02), 0.0, 1.0) : 0.0;\n"
    "                sum += textureLod(uOcc, uv, 0.0).r * w;\n"
    "                wsum += w;\n"
    "            }\n"
    "        occ = wsum > 1e-3 ? sum / wsum : 1.0;\n"
    "    }\n"
    "    if (uMode.x > 0.5)\n"
    "    {\n"
    "        if (vUv.x < 0.5) { finalColor = vec4(vec3(occ), col.a); return; }\n"
    "        finalColor = vec4(vec3(dc > 0.0 ? clamp(dc / 30.0, 0.0, 1.0) : 1.0), col.a);\n"
    "        return;\n"
    "    }\n"
    "    float share = shareOf(col.a); // (the ambient part of the finished pixel, fog already in it; port 11710's alpha)\n"
    "    finalColor = vec4(col.rgb * (1.0 - (1.0 - occ) * share), col.a); // (alpha kept for the next pass)\n"
    "}\n";

/* ---------------------------------------------------------------- what is kept */
static struct
{
    int tried, ok, debug;
    GLuint11710 aoLow, aoHigh, apply;
    GLint11710 lowNd, lowAo, lowAoSize, highNd, highAo, highAoSize;
    GLint11710 apColor, apOcc, apNd, apAoSize, apMode;
    GLuint11710 occTex, occFbo;
    int occW, occH;
    unsigned long frames;
} s11700;

static int make11700(void)
{
#define G g_sfxGl11710
    if (s11700.tried)
        return s11700.ok;
    s11700.tried = 1;
    s11700.debug = ps2xSfx11710Env("PS2X_11700_DEBUG");
    s11700.aoLow = ps2xSfx11710Program(kFsAoLow11700, "occlusion (LOW)");
    s11700.aoHigh = s11700.aoLow ? ps2xSfx11710Program(kFsAoHigh11700, "occlusion (HIGH)") : 0;
    s11700.apply = s11700.aoHigh ? ps2xSfx11710Program(kFsApply11700, "occlusion put-in") : 0;
    if (!s11700.apply)
        return 0;
    s11700.lowNd = G.GetUniformLocation(s11700.aoLow, "uNd");
    s11700.lowAo = G.GetUniformLocation(s11700.aoLow, "uAo");
    s11700.lowAoSize = G.GetUniformLocation(s11700.aoLow, "uAoSize");
    s11700.highNd = G.GetUniformLocation(s11700.aoHigh, "uNd");
    s11700.highAo = G.GetUniformLocation(s11700.aoHigh, "uAo");
    s11700.highAoSize = G.GetUniformLocation(s11700.aoHigh, "uAoSize");
    s11700.apColor = G.GetUniformLocation(s11700.apply, "uColor");
    s11700.apOcc = G.GetUniformLocation(s11700.apply, "uOcc");
    s11700.apNd = G.GetUniformLocation(s11700.apply, "uNd");
    s11700.apAoSize = G.GetUniformLocation(s11700.apply, "uAoSize");
    s11700.apMode = G.GetUniformLocation(s11700.apply, "uMode");
    s11700.ok = 1;
    fprintf(stderr, "[librw] port 11700: AMBIENT OCCLUSION's shaders built%s\n",
            s11700.debug ? " (PS2X_11700_DEBUG=1: occlusion | distance shown)" : "");
    return 1;
}

int ps2xAo11700Pass(void)
{
    const Ps2xSfx11710Frame *f = ps2xSfx11710FrameNow();
    const int level = s_level11700;
    GLuint11710 nd, copy, occ, ao;
    int occW, occH;
    float radius, crease, power, maxPx;

    if (!ps2xAo11700Wanted() || level <= 0)
        return 0;
    if (!make11700())
    {
        s_gaveUp11700 = 1;
        fprintf(stderr, "[librw] port 11700: AMBIENT OCCLUSION gave up for this run (see the line above)\n");
        return 0;
    }
    occW = level == 2 ? f->w : (f->w + 1) / 2;
    occH = level == 2 ? f->h : (f->h + 1) / 2;
    nd = ps2xSfx11710Normals();
    copy = ps2xSfx11710Copy();
    if (!nd || !copy || !ps2xSfx11710Target(&s11700.occTex, &s11700.occFbo, &s11700.occW, &s11700.occH, occW, occH, 0, 0))
    {
        s_gaveUp11700 = 1;
        fprintf(stderr, "[librw] port 11700: AMBIENT OCCLUSION gave up for this run (no %s)\n",
                !nd ? "distance picture" : !copy ? "picture copy" : "occlusion target");
        return 0;
    }

    /* the occlusion: from a ray-traced source when one is given (port 11710's plug-in point), else GTAO */
    occ = ps2xSfx11710SourceTex(kSfx11710Occlusion);
    if (occ)
    {
        occW = f->w;
        occH = f->h;
    }
    else
    {
        /* LOW: half size, 0.7 m, power 1.6; HIGH: full size, 0.8 m, power 2.0 (the tester on Homecoming: "make it a
           stronger effect"). The crease allowance 0.30 rad (~17 degrees) */
        radius = level == 2 ? 0.8f : 0.7f;
        crease = 0.30f;
        power = level == 2 ? 2.0f : 1.6f;
        maxPx = level == 2 ? 96.0f : 48.0f;
        /* port 12302 (12-24: "I could see it in the daylight parts of the hospital, still very subtle"; outside
           "I couldn't tell it was there"): stronger and wider: 1.2 m (HALF 1.0 m), power 3.4 (HALF 2.8), the crease
           allowance 0.15 rad, up to 160 / 80 pixels across. PS2X_12302_OFF=1: as 11700 */
        if (!ps2xSfx11710Env("PS2X_12302_OFF"))
        {
            radius = level == 2 ? 1.2f : 1.0f;
            crease = 0.15f;
            power = level == 2 ? 3.4f : 2.8f;
            maxPx = level == 2 ? 160.0f : 80.0f;
        }
        ao = level == 2 ? s11700.aoHigh : s11700.aoLow;
        G.UseProgram(ao);
        ps2xSfx11710FrameUniforms(ao);
        G.Uniform4f(level == 2 ? s11700.highAo : s11700.lowAo, radius, crease, power, maxPx);
        G.Uniform4f(level == 2 ? s11700.highAoSize : s11700.lowAoSize, (float)occW, (float)occH, 1.0f / (float)occW, 1.0f / (float)occH);
        ps2xSfx11710Tex(0, nd, level == 2 ? s11700.highNd : s11700.lowNd);
        ps2xSfx11710Draw(s11700.occFbo, occW, occH);
        occ = s11700.occTex;
    }

    /* into the picture's ambient share */
    G.UseProgram(s11700.apply);
    ps2xSfx11710FrameUniforms(s11700.apply);
    G.Uniform4f(s11700.apAoSize, (float)occW, (float)occH, 1.0f / (float)occW, 1.0f / (float)occH);
    G.Uniform4f(s11700.apMode, s11700.debug ? 1.0f : 0.0f, 0.0f, 0.0f, 0.0f);
    ps2xSfx11710Tex(0, copy, s11700.apColor);
    ps2xSfx11710Tex(1, occ, s11700.apOcc);
    ps2xSfx11710Tex(2, nd, s11700.apNd);
    ps2xSfx11710Draw(f->fbo, f->w, f->h);
    ps2xSfx11710Changed();
    ++s11700.frames;
    if (s11700.frames == 1u || s11700.frames % 1800u == 0u)
        fprintf(stderr, "[librw] port 11700: AMBIENT OCCLUSION %s: %lu frames (3D %d x %d, occlusion %d x %d)\n",
                ps2xAo11700MenuName(level), s11700.frames, f->w, f->h, occW, occH);
    return 1;
#undef G
}
