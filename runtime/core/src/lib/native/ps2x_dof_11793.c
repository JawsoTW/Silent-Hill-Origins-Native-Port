/* port 11793: CUTSCENE DEPTH OF FIELD (see ps2x_dof_11793.h). Plain C. */
#include "ps2x_dof_11793.h"

#include "ps2x_scenefx_11710.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static volatile int s_dof11793 = 0;
static int s_gaveUp11793 = 0;

int ps2xDof11793Available(void)
{
#if defined(__vita__) || defined(__3DS__) || defined(_3DS)
    return 0;
#else
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_11793_OFF");
        v = e && e[0] == '1' ? 0 : 1;
        fprintf(stderr, "[librw] port 11793: CUTSCENE DEPTH OF FIELD %s\n",
                v ? "available (PC SETTINGS > Graphics; PS2X_11793_OFF=1: never applied)" : "never applied (PS2X_11793_OFF=1)");
    }
    return v;
#endif
}

static int clamp11793(int v) { return v < 0 || v > 2 ? 0 : v; }
static const char *const kIni11793[3] = {"off", "low", "high"}, *const kMenu11793[3] = {"OFF", "LOW", "HIGH"};
int ps2xDof11793Level(void) { return s_dof11793; }
void ps2xDof11793SetLevel(int level) { s_dof11793 = clamp11793(level); }
int ps2xDof11793Parse(const char *t)
{
    if (!t)
        return 0;
    while (*t == ' ' || *t == '\t')
        ++t;
    if (t[0] == '2' || t[0] == 'h' || t[0] == 'H')
        return 2;
    if (t[0] == '1' || t[0] == 'l' || t[0] == 'L')
        return 1;
    return 0;
}
const char *ps2xDof11793IniName(int level) { return kIni11793[clamp11793(level)]; }
const char *ps2xDof11793MenuName(int level) { return kMenu11793[clamp11793(level)]; }
int ps2xDof11793Wanted(void) { return !s_gaveUp11793 && s_dof11793 > 0 && ps2xDof11793Available(); }

/* the focus: the middle of five distances near the picture's middle (the sky = 80 m), followed from the last frame's
   (uK.x of the way), taken as it is on the first frame or at a cut (more than twice / under half the old one) */
static const char *const kFsFocus11793 = PS2X_SFX11710_GLSL
    "uniform sampler2D uNd;\n"
    "uniform sampler2D uPrev;\n"
    "uniform vec4 uK;\n" /* x: how far to follow this frame, y: 1 = no last focus, z: port 12313's subject (0 = none) */
    "float dAt11793(vec2 uv) { float d = textureLod(uNd, uv, 0.0).w; return d <= 0.0 ? 80.0 : d; }\n"
    "void main()\n"
    "{\n"
    "    float a = dAt11793(vec2(0.5, 0.5)), b = dAt11793(vec2(0.44, 0.5)), c = dAt11793(vec2(0.56, 0.5));\n"
    "    float d = dAt11793(vec2(0.5, 0.43)), e = dAt11793(vec2(0.5, 0.57));\n"
    /* the middle of five: max of the mins... (a small sorting net) */
    "    float t;\n"
    "    t = min(a, b); b = max(a, b); a = t;\n"
    "    t = min(d, e); e = max(d, e); d = t;\n"
    "    t = min(a, d); d = max(a, d); a = t;\n"
    "    t = min(b, e); e = max(b, e); b = t;\n"
    "    t = min(b, c); c = max(b, c); b = t;\n"
    "    t = min(c, d); d = max(c, d); c = t;\n"
    "    t = min(b, c); c = max(b, c); b = t;\n"
    "    float m = clamp(uK.z > 0.0 ? uK.z : c, 0.3, 200.0);\n" /* port 12313: the character in the picture first */
    "    float prev = textureLod(uPrev, vec2(0.5, 0.5), 0.0).x;\n"
    "    float F = (uK.y > 0.5 || prev <= 0.0 || m > prev * 2.0 || m < prev * 0.5) ? m : mix(prev, m, uK.x);\n"
    "    finalColor = vec4(F, 0.0, 0.0, 1.0);\n"
    "}\n";

/* the blur: each pixel's blur circle from how far it is from the focus (|1/F - 1/d|), gathered on a turned golden-
   angle disc; a sample nearer than this pixel (in front of it) only counts as far as its own circle reaches */
static const char *const kFsDof11793 = PS2X_SFX11710_GLSL
    "uniform sampler2D uColor;\n"
    "uniform sampler2D uNd;\n"
    "uniform sampler2D uFocus;\n"
    "uniform vec4 uDof;\n" /* x: pixels per 1/m, y: most pixels, z: strength (0..1, the fade), w: samples */
    "float F11793;\n"
    "float dAt11793(vec2 uv) { float d = textureLod(uNd, uv, 0.0).w; return d <= 0.0 ? 80.0 : d; }\n"
    "float cocOf11793(float d) { return min(uDof.x * abs(1.0 / F11793 - 1.0 / d), uDof.y) * uDof.z; }\n"
    "void main()\n"
    "{\n"
    "    vec4 c = textureLod(uColor, vUv, 0.0);\n"
    "    F11793 = max(textureLod(uFocus, vec2(0.5, 0.5), 0.0).x, 0.3);\n"
    "    float dc = dAt11793(vUv);\n"
    "    float cc = cocOf11793(dc);\n"
    "    if (cc < 0.5)\n"
    "    {\n"
    "        finalColor = c;\n"
    "        return;\n"
    "    }\n"
    "    float rot = 6.2831853 * fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715))));\n"
    "    vec3 acc = c.rgb;\n"
    "    float wsum = 1.0;\n"
    "    float n = max(uDof.w, 1.0);\n"
    "    for (int i = 0; i < 16; ++i)\n"
    "    {\n"
    "        if (float(i) < n)\n"
    "        {\n"
    "            float r = sqrt((float(i) + 0.5) / n) * cc;\n"
    "            float ang = float(i) * 2.3999632 + rot;\n"
    "            vec2 uv = vUv + vec2(cos(ang), sin(ang)) * r * uSize.zw;\n"
    "            float ds = dAt11793(uv);\n"
    "            float w = ds < dc * 0.97 ? clamp(cocOf11793(ds) - r + 1.0, 0.0, 1.0) : 1.0;\n"
    "            acc += textureLod(uColor, uv, 0.0).rgb * w;\n"
    "            wsum += w;\n"
    "        }\n"
    "    }\n"
    "    finalColor = vec4(acc / wsum, c.a);\n"
    "}\n";

static struct
{
    int tried, ok;
    GLuint11710 pFocus, pDof;
    GLint11710 fNd, fPrev, fK, uColor, uNd, uFocus, uDof;
    GLuint11710 focusTex[2], focusFbo[2];
    int focusW[2], focusH[2], cur, haveFocus;
    float strength, lastTime;
    unsigned long frames;
} s11793;

static int make11793(void)
{
#define G g_sfxGl11710
    if (s11793.tried)
        return s11793.ok;
    s11793.tried = 1;
    s11793.pFocus = ps2xSfx11710Program(kFsFocus11793, "cutscene focus");
    s11793.pDof = s11793.pFocus ? ps2xSfx11710Program(kFsDof11793, "cutscene depth of field") : 0;
    if (!s11793.pFocus || !s11793.pDof)
        return 0;
    s11793.fNd = G.GetUniformLocation(s11793.pFocus, "uNd");
    s11793.fPrev = G.GetUniformLocation(s11793.pFocus, "uPrev");
    s11793.fK = G.GetUniformLocation(s11793.pFocus, "uK");
    s11793.uColor = G.GetUniformLocation(s11793.pDof, "uColor");
    s11793.uNd = G.GetUniformLocation(s11793.pDof, "uNd");
    s11793.uFocus = G.GetUniformLocation(s11793.pDof, "uFocus");
    s11793.uDof = G.GetUniformLocation(s11793.pDof, "uDof");
    s11793.ok = 1;
    fprintf(stderr, "[librw] port 11793: the depth of field's shaders built\n");
    return 1;
#undef G
}

/* port 12313 (12-25: "Cutscene depth of field needs work, it doesn't highlight the right objects all the
   time"): the focus was only the middle of five distances at the picture's middle (kFsFocus11793), so whatever stood
   there got it (a door frame, a railing, the floor between two people, the far wall past someone at the side) and a
   character off the middle went soft. Now, when a character is in the picture, the focus is the one biggest on screen
   this frame (its posed body's box, its middle's distance ahead); else the old way. PS2X_12313_OFF=1: the old way. */
static float s_subject12313;
static int s_subjLogs12313;
static float s_subjLogged12313 = -1.0f;
static int off12313(void)
{
    static int off = -1;
    if (off < 0)
    {
        const char *e = getenv("PS2X_12313_OFF");
        off = e && *e == '1';
    }
    return off;
}
int ps2xDofSubject12313Wanted(void) { return !off12313() && ps2xDof11793Wanted(); }
void ps2xDofSubject12313Set(const float *boxes, int n, const float view[12], float p0, float p5)
{
    float best = 0.0f, bestSize = 0.0f;
    int i, seen = 0;
    for (i = 0; boxes && view && i < n; ++i)
    {
        const float *b = boxes + 6 * i;
        const float cx = 0.5f * (b[0] + b[3]), cy = 0.5f * (b[1] + b[4]), cz = 0.5f * (b[2] + b[5]);
        const float hx = 0.5f * (b[3] - b[0]), hy = 0.5f * (b[4] - b[1]), hz = 0.5f * (b[5] - b[2]);
        const float x = view[0] * cx + view[1] * cy + view[2] * cz + view[3];
        const float y = view[4] * cx + view[5] * cy + view[6] * cz + view[7];
        const float z = view[8] * cx + view[9] * cy + view[10] * cz + view[11];
        float size;
        if (!(z > 0.3f))
            continue;
        if (fabsf(x * p0 / z) > 1.0f || fabsf(y * p5 / z) > 1.0f) /* its middle outside the picture */
            continue;
        ++seen;
        size = sqrtf(hx * hx + hy * hy + hz * hz) / z;
        if (size > bestSize)
        {
            bestSize = size;
            best = z;
        }
    }
    s_subject12313 = best;
    if (s_subjLogs12313 < 40 && (s_subjLogged12313 < 0.0f ? best > 0.0f : fabsf(best - s_subjLogged12313) > 0.25f * s_subjLogged12313 + 0.1f))
    {
        ++s_subjLogs12313;
        s_subjLogged12313 = best;
        if (best > 0.0f)
            fprintf(stderr, "[librw] port 12313: cutscene focus on the biggest of %d character(s) in the picture, %.2f m ahead\n", seen, best);
        else
            fprintf(stderr, "[librw] port 12313: cutscene focus: no character in the picture (%d box(es)), the picture's middle as before\n", n);
    }
}

int ps2xDof11793Pass(void)
{
#define G g_sfxGl11710
    const Ps2xSfx11710Frame *f = ps2xSfx11710FrameNow();
    const int level = s_dof11793;
    GLuint11710 nd, copy;
    float dt, k;
    int next, i;
    if (!f || !ps2xDof11793Wanted())
    {
        s11793.strength = 0.0f;
        s11793.haveFocus = 0;
        return 0;
    }
    /* the fade: toward 1 in a cutscene, 0 out of one, about a fifth of a second either way */
    dt = f->time - s11793.lastTime;
    s11793.lastTime = f->time;
    if (!(dt > 0.0f) || dt > 0.1f)
        dt = 1.0f / 60.0f;
    s11793.strength += ((f->cutscene ? 1.0f : 0.0f) - s11793.strength) * (dt * 5.0f > 1.0f ? 1.0f : dt * 5.0f);
    if (!f->cutscene && s11793.strength < 0.02f)
    {
        s11793.strength = 0.0f;
        s11793.haveFocus = 0; /* (the next cutscene starts from its own focus) */
        return 0;
    }
    if (!make11793())
    {
        s_gaveUp11793 = 1;
        fprintf(stderr, "[librw] port 11793: the depth of field gave up for this run (see the line above)\n");
        return 0;
    }
    nd = ps2xSfx11710Normals();
    copy = ps2xSfx11710Copy();
    for (i = 0; i < 2; ++i)
        if (nd && !ps2xSfx11710Target(&s11793.focusTex[i], &s11793.focusFbo[i], &s11793.focusW[i], &s11793.focusH[i], 1, 1, 1, 0))
            nd = 0;
    if (!nd || !copy)
    {
        s_gaveUp11793 = 1;
        fprintf(stderr, "[librw] port 11793: the depth of field gave up for this run (no %s)\n", !copy ? "picture copy" : "distance picture or focus target");
        return 0;
    }
    /* the focus, followed over about a quarter second */
    next = s11793.cur ^ 1;
    k = 1.0f - expf(-dt * 8.0f);
    G.UseProgram(s11793.pFocus);
    ps2xSfx11710FrameUniforms(s11793.pFocus);
    G.Uniform4f(s11793.fK, k, s11793.haveFocus ? 0.0f : 1.0f, off12313() ? 0.0f : s_subject12313, 0.0f); /* (port 12313: z) */
    ps2xSfx11710Tex(0, nd, s11793.fNd);
    ps2xSfx11710Tex(1, s11793.focusTex[s11793.cur], s11793.fPrev);
    ps2xSfx11710Draw(s11793.focusFbo[next], 1, 1);
    s11793.cur = next;
    s11793.haveFocus = 1;
    /* the blur */
    G.UseProgram(s11793.pDof);
    ps2xSfx11710FrameUniforms(s11793.pDof);
    {
        const float lines = (float)f->h / 720.0f;
        const float most = (level == 2 ? 10.0f : 5.0f) * lines;
        const float perInv = (level == 2 ? 16.0f : 8.0f) * lines; /* pixels per 1/m from the focus */
        G.Uniform4f(s11793.uDof, perInv, most, s11793.strength, level == 2 ? 16.0f : 10.0f);
    }
    ps2xSfx11710Tex(0, copy, s11793.uColor);
    ps2xSfx11710Tex(1, nd, s11793.uNd);
    ps2xSfx11710Tex(2, s11793.focusTex[s11793.cur], s11793.uFocus);
    ps2xSfx11710Draw(f->fbo, f->w, f->h);
    ps2xSfx11710Changed();
    ++s11793.frames;
    if (s11793.frames == 1u || s11793.frames % 1800u == 0u)
        fprintf(stderr, "[librw] port 11793: CUTSCENE DEPTH OF FIELD %s: %lu cutscene frames\n", kMenu11793[level], s11793.frames);
    return 1;
#undef G
}
