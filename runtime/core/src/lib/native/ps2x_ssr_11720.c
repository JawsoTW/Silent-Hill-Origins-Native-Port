/* port 11720: REFLECTIONS (see ps2x_ssr_11720.h). Plain C, plain GLSL 330 (fixed loop counts, no integer or bit
   work: DIRECTX 9's shader model 3 gets it through the shared base's GLSL -> HLSL path). */
#include "ps2x_ssr_11720.h"

#include "ps2x_scenefx_11710.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------------------------------------------------------------- the option */
static int s_level11720 = 0;  /* 0 OFF (the default), 1 LOW, 2 HIGH */
static int s_gaveUp11720 = 0; /* a shader or target couldn't be made: off for the run (logged once) */

int ps2xSsr11720Available(void)
{
#if defined(__vita__) || defined(__3DS__) || defined(_3DS)
    return 0; /* (not on the handhelds) */
#else
    static int v = -1;
    if (v < 0)
    {
        v = ps2xSfx11710Env("PS2X_11720_OFF") ? 0 : 1;
        fprintf(stderr, "[librw] port 11720: REFLECTIONS %s\n",
                v ? "available (PC SETTINGS > Graphics; PS2X_11720_OFF=1: never drawn)" : "never drawn (PS2X_11720_OFF=1)");
    }
    return v && ps2xSfx11710Available();
#endif
}

int ps2xSsr11720Level(void) { return s_level11720; }
void ps2xSsr11720SetLevel(int level) { s_level11720 = level < 0 ? 0 : level > 2 ? 2 : level; }

int ps2xSsr11720Parse(const char *t)
{
    if (!t)
        return 0;
    while (*t == ' ' || *t == '\t')
        ++t;
    if (t[0] == 'h' || t[0] == 'H' || t[0] == '2')
        return 2;
    if (t[0] == 'l' || t[0] == 'L' || t[0] == '1')
        return 1;
    return 0;
}

const char *ps2xSsr11720IniName(int level) { return level == 2 ? "high" : level == 1 ? "low" : "off"; }
const char *ps2xSsr11720MenuName(int level) { return level == 2 ? "HIGH" : level == 1 ? "LOW" : "OFF"; }

int ps2xSsr11720Wanted(void) { return s_level11720 > 0 && !s_gaveUp11720 && ps2xSsr11720Available(); }

/* port 11799 (12-24: "don't make things overly shiny. I know glass should be shiny as well like car
   windshields"): REFLECTIONS kept subtle: strength over the 0.04 head-on 0.6 (LOW) / 0.8 (HIGH), was 1.5 / 2.0, and
   never more than 35% of the picture; and, with 11798 (only the surfaces the game gives an environment map), those
   reflect at any slope but facing down (windows, car glass and bodies that the level draws solid), not only floors.
   See-through glass keeps the game's own shine (its environment map, port 4413): it isn't in the base's distance
   picture, so nothing here can reflect in it. PS2X_11799_OFF=1: as 11720 / 11798. */
static int subtle11799(void)
{
    static int v = -1;
    if (v < 0)
    {
        v = ps2xSfx11710Env("PS2X_11799_OFF") ? 0 : 1;
        fprintf(stderr, "[librw] port 11799: REFLECTIONS subtle (at most 35%%), on the game's shiny surfaces at any slope: %s\n",
                v ? "on (PS2X_11799_OFF=1: as before)" : "off (PS2X_11799_OFF=1)");
    }
    return v;
}
static int shinyOnly11799(void) { return !ps2xSfx11710Env("PS2X_11798_OFF"); } /* (11798's switch) */

/* ---------------------------------------------------------------- the shaders */
/* 1: the reflection: rgb = what the floor shows there, a = how much (0 = nothing). STEPS / REFINE as #defines */
#define SSR11720_MAIN                                                                                                \
    "uniform sampler2D uColor;  // the picture as the solid meshes (and AMBIENT OCCLUSION) left it\n"                \
    "uniform sampler2D uNd;     // the base's distance + normal picture\n"                                          \
    "uniform vec4 uUp;          // the game's up in view space (xyz), strength\n"                                    \
    "uniform vec4 uRay;         // longest ray (m), thickness (share of the distance), first step (m), step growth\n" \
    "uniform vec4 uFace;        // facing up from (cos), 1 / its ramp, 1: at most 0.35 (port 11799), -\n"                                       \
    "void main()\n"                                                                                                  \
    "{\n"                                                                                                            \
    "    finalColor = vec4(0.0);\n"                                                                                  \
    "    vec4 col = textureLod(uColor, vUv, 0.0);\n"                                                                 \
    "    vec4 c = textureLod(uNd, vUv, 0.0);\n"                                                                      \
    "    if (glossOf(col.a) < 0.5 || c.w <= 0.0)\n"                                                                  \
    "        return;\n"                                                                                              \
    "    float upw = clamp((dot(c.xyz, uUp.xyz) - uFace.x) * uFace.y, 0.0, 1.0);\n"                                  \
    "    float keep = fogKeep(c.w);\n"                                                                               \
    "    if (upw <= 0.0 || keep <= 0.0)\n"                                                                           \
    "        return;\n"                                                                                              \
    "    vec3 P = viewAt(vUv, c.w);\n"                                                                               \
    "    vec3 V = normalize(P);\n"                                                                                   \
    "    vec3 N = c.xyz;\n"                                                                                          \
    "    vec3 R = reflect(V, N);\n"                                                                                  \
    "    float cv = clamp(dot(-V, N), 0.0, 1.0);\n"                                                                  \
    "    float f5 = 1.0 - cv;\n"                                                                                     \
    "    float F = 0.04 + 0.96 * f5 * f5 * f5 * f5 * f5; // (Schlick, a wet surface's 0.04 head-on)\n"              \
    "    float n0 = fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715))));\n"               \
    "    vec3 Q0 = P + N * (0.01 + 0.002 * c.w); // (off the surface a little)\n"                                    \
    "    float st = uRay.z, t = uRay.z * (0.5 + n0), tPrev = 0.0;\n"                                                 \
    "    float hit = 0.0;\n"                                                                                         \
    "    vec2 huv = vUv;\n"                                                                                          \
    "    for (int i = 0; i < STEPS; ++i)\n"                                                                          \
    "    {\n"                                                                                                        \
    "        vec3 Q = Q0 + R * t;\n"                                                                                 \
    "        if (Q.z <= 0.05 || t > uRay.x)\n"                                                                       \
    "            break;\n"                                                                                           \
    "        vec3 s = uvAt(Q);\n"                                                                                    \
    "        if (s.x < 0.0 || s.x > 1.0 || s.y < 0.0 || s.y > 1.0)\n"                                                \
    "            break;\n"                                                                                           \
    "        float sd = textureLod(uNd, s.xy, 0.0).w;\n"                                                             \
    "        if (sd > 0.0 && Q.z > sd && Q.z - sd < max(uRay.y * sd, 0.15))\n"                                      \
    "        {\n"                                                                                                    \
    "            hit = 1.0;\n"                                                                                       \
    "            huv = s.xy;\n"                                                                                      \
    "            break;\n"                                                                                           \
    "        }\n"                                                                                                    \
    "        tPrev = t;\n"                                                                                           \
    "        t += st;\n"                                                                                             \
    "        st *= uRay.w;\n"                                                                                        \
    "    }\n"                                                                                                        \
    "    if (hit < 0.5)\n"                                                                                           \
    "        return;\n"                                                                                              \
    "    // the edge between the last miss and the hit, halved REFINE times (HIGH)\n"                               \
    "    float lo = tPrev, hi = t;\n"                                                                                \
    "    for (int k = 0; k < REFINE; ++k)\n"                                                                         \
    "    {\n"                                                                                                        \
    "        float m = 0.5 * (lo + hi);\n"                                                                           \
    "        vec3 s = uvAt(Q0 + R * m);\n"                                                                           \
    "        float sd = textureLod(uNd, s.xy, 0.0).w;\n"                                                             \
    "        if (sd > 0.0 && s.z > sd) { hi = m; huv = s.xy; } else lo = m;\n"                                       \
    "    }\n"                                                                                                        \
    "    vec4 h = textureLod(uNd, huv, 0.0);\n"                                                                      \
    "    if (h.w <= 0.0 || dot(h.xyz, R) > 0.25)\n"                                                                  \
    "        return; // (the back of something: not what the floor would show)\n"                                   \
    "    vec2 e = abs(huv * 2.0 - 1.0);\n"                                                                           \
    "    float edge = 1.0 - smoothstep(0.82, 1.0, max(e.x, e.y));\n"                                                 \
    "    float far = 1.0 - clamp(hi / uRay.x, 0.0, 1.0);\n"                                                          \
    "    float w = clamp(F * uUp.w, 0.0, uFace.z > 0.5 ? 0.35 : 1.0) * upw * edge * far * keep; // (port 11799: at most 0.35)\n"                                          \
    "    finalColor = vec4(textureLod(uColor, huv, 0.0).rgb, w);\n"                                                  \
    "}\n"

static const char kFsSsrLow11720[] = PS2X_SFX11710_GLSL "#define STEPS 16\n#define REFINE 0\n" SSR11720_MAIN;
static const char kFsSsrHigh11720[] = PS2X_SFX11710_GLSL "#define STEPS 32\n#define REFINE 4\n" SSR11720_MAIN;

/* 2: into the picture (only on the marked surfaces; LOW's half size read filtered) */
static const char kFsPut11720[] = PS2X_SFX11710_GLSL
    "uniform sampler2D uColor;\n"
    "uniform sampler2D uRefl;\n"
    "uniform vec4 uMode;        // debug (1: where | the reflection alone), -, -, -\n"
    "void main()\n"
    "{\n"
    "    vec4 col = textureLod(uColor, vUv, 0.0);\n"
    "    vec4 r = textureLod(uRefl, vUv, 0.0);\n"
    "    float w = clamp(r.a, 0.0, 1.0) * glossOf(col.a);\n"
    "    if (uMode.x > 0.5)\n"
    "    {\n"
    "        finalColor = vec4(vUv.x < 0.5 ? vec3(w) : r.rgb * w, col.a);\n"
    "        return;\n"
    "    }\n"
    "    finalColor = vec4(mix(col.rgb, r.rgb, w), col.a); // (alpha kept for the next pass)\n"
    "}\n";

/* ---------------------------------------------------------------- what is kept */
static struct
{
    int tried, ok, debug;
    GLuint11710 low, high, put;
    GLint11710 lColor, lNd, lUp, lRay, lFace, hColor, hNd, hUp, hRay, hFace, pColor, pRefl, pMode;
    GLuint11710 reflTex, reflFbo;
    int reflW, reflH;
    unsigned long frames;
} s11720;

static int make11720(void)
{
#define G g_sfxGl11710
    if (s11720.tried)
        return s11720.ok;
    s11720.tried = 1;
    s11720.debug = ps2xSfx11710Env("PS2X_11720_DEBUG");
    s11720.low = ps2xSfx11710Program(kFsSsrLow11720, "reflections (LOW)");
    s11720.high = s11720.low ? ps2xSfx11710Program(kFsSsrHigh11720, "reflections (HIGH)") : 0;
    s11720.put = s11720.high ? ps2xSfx11710Program(kFsPut11720, "reflections put-in") : 0;
    if (!s11720.put)
        return 0;
    s11720.lColor = G.GetUniformLocation(s11720.low, "uColor");
    s11720.lNd = G.GetUniformLocation(s11720.low, "uNd");
    s11720.lUp = G.GetUniformLocation(s11720.low, "uUp");
    s11720.lRay = G.GetUniformLocation(s11720.low, "uRay");
    s11720.lFace = G.GetUniformLocation(s11720.low, "uFace");
    s11720.hColor = G.GetUniformLocation(s11720.high, "uColor");
    s11720.hNd = G.GetUniformLocation(s11720.high, "uNd");
    s11720.hUp = G.GetUniformLocation(s11720.high, "uUp");
    s11720.hRay = G.GetUniformLocation(s11720.high, "uRay");
    s11720.hFace = G.GetUniformLocation(s11720.high, "uFace");
    s11720.pColor = G.GetUniformLocation(s11720.put, "uColor");
    s11720.pRefl = G.GetUniformLocation(s11720.put, "uRefl");
    s11720.pMode = G.GetUniformLocation(s11720.put, "uMode");
    s11720.ok = 1;
    fprintf(stderr, "[librw] port 11720: REFLECTIONS' shaders built%s\n",
            s11720.debug ? " (PS2X_11720_DEBUG=1: where | the reflection alone shown)" : "");
    return 1;
#undef G
}

int ps2xSsr11720Pass(void)
{
#define G g_sfxGl11710
    const Ps2xSfx11710Frame *f = ps2xSfx11710FrameNow();
    const int level = s_level11720;
    GLuint11710 nd, copy, refl, p;
    int rw, rh;
    float up[3];

    if (!ps2xSsr11720Wanted() || level <= 0)
        return 0;
    if (!make11720())
    {
        s_gaveUp11720 = 1;
        fprintf(stderr, "[librw] port 11720: REFLECTIONS gave up for this run (see the line above)\n");
        return 0;
    }
    rw = level == 2 ? f->w : (f->w + 1) / 2;
    rh = level == 2 ? f->h : (f->h + 1) / 2;
    nd = ps2xSfx11710Normals();
    copy = ps2xSfx11710Copy();
    if (!nd || !copy || !ps2xSfx11710Target(&s11720.reflTex, &s11720.reflFbo, &s11720.reflW, &s11720.reflH, rw, rh, 0, 1))
    {
        s_gaveUp11720 = 1;
        fprintf(stderr, "[librw] port 11720: REFLECTIONS gave up for this run (no %s)\n",
                !nd ? "distance picture" : !copy ? "picture copy" : "reflection target");
        return 0;
    }
    /* the game's up as the passes see it (x, y as the camera's, z ahead: what viewAt gives) */
    up[0] = f->up[0];
    up[1] = f->up[1];
    up[2] = f->up[2];
    if (up[0] * up[0] + up[1] * up[1] + up[2] * up[2] < 0.25f)
        return 0; /* (not known this frame: nothing is "facing up") */

    /* the reflection: from a ray-traced source when one is given (port 11710's plug-in point), else marched */
    refl = ps2xSfx11710SourceTex(kSfx11710Reflections);
    if (!refl)
    {
        /* LOW: 16 steps from 0.15 m growing 1.15x (~8 m); HIGH: 32 from 0.08 m growing 1.1x (~16 m) + 4 to the
           edge. Strength over the 0.04 head-on: 1.5 / 2.0; facing up from cos 0.80, full at 0.95 */
        p = level == 2 ? s11720.high : s11720.low;
        G.UseProgram(p);
        ps2xSfx11710FrameUniforms(p);
        G.Uniform4f(level == 2 ? s11720.hUp : s11720.lUp, up[0], up[1], up[2],
                    subtle11799() ? (level == 2 ? 0.8f : 0.6f) : (level == 2 ? 2.0f : 1.5f)); /* port 11799: 0.6 / 0.8 */
        if (level == 2)
            G.Uniform4f(s11720.hRay, 24.0f, 0.03f, 0.08f, 1.1f);
        else
            G.Uniform4f(s11720.lRay, 16.0f, 0.04f, 0.15f, 1.15f);
        if (subtle11799() && shinyOnly11799()) /* port 11799: the game's shiny surfaces at any slope (not facing down) */
            G.Uniform4f(level == 2 ? s11720.hFace : s11720.lFace, -0.20f, 1.0f / 0.20f, 1.0f, 0.0f);
        else
            G.Uniform4f(level == 2 ? s11720.hFace : s11720.lFace, 0.80f, 1.0f / 0.15f, subtle11799() ? 1.0f : 0.0f, 0.0f);
        ps2xSfx11710Tex(0, copy, level == 2 ? s11720.hColor : s11720.lColor);
        ps2xSfx11710Tex(1, nd, level == 2 ? s11720.hNd : s11720.lNd);
        ps2xSfx11710Draw(s11720.reflFbo, rw, rh);
        refl = s11720.reflTex;
    }

    /* into the picture */
    G.UseProgram(s11720.put);
    ps2xSfx11710FrameUniforms(s11720.put);
    G.Uniform4f(s11720.pMode, s11720.debug ? 1.0f : 0.0f, 0.0f, 0.0f, 0.0f);
    ps2xSfx11710Tex(0, copy, s11720.pColor);
    ps2xSfx11710Tex(1, refl, s11720.pRefl);
    ps2xSfx11710Draw(f->fbo, f->w, f->h);
    ps2xSfx11710Changed();
    ++s11720.frames;
    if (s11720.frames == 1u || s11720.frames % 1800u == 0u)
        fprintf(stderr, "[librw] port 11720: REFLECTIONS %s: %lu frames (3D %d x %d, reflections %d x %d, up %.2f %.2f %.2f)\n",
                ps2xSsr11720MenuName(level), s11720.frames, f->w, f->h, rw, rh, up[0], up[1], up[2]);
    return 1;
#undef G
}
