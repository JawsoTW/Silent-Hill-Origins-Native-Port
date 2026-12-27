/* port 11710: SCENE EFFECTS BASE (see ps2x_scenefx_11710.h). Plain C. */
#include "ps2x_scenefx_11710.h"

#include "ps2x_ao_11700.h"
#include "ps2x_ssr_11720.h" /* port 11720 */
#include "ps2x_grade_11730.h" /* port 11730 */
#include "ps2x_volfog_11790.h" /* port 11790 */
#include "ps2x_weather_11791.h" /* port 11791 */
#include "ps2x_dof_11793.h" /* port 11793 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* the OpenGL numbers used here */
#define K_TEXTURE_2D 0x0DE1
#define K_TEXTURE0 0x84C0
#define K_TEXTURE_MIN_FILTER 0x2801
#define K_TEXTURE_MAG_FILTER 0x2800
#define K_TEXTURE_WRAP_S 0x2802
#define K_TEXTURE_WRAP_T 0x2803
#define K_NEAREST 0x2600
#define K_LINEAR 0x2601
#define K_CLAMP_TO_EDGE 0x812F
#define K_RGBA 0x1908
#define K_RGBA8 0x8058
#define K_RGBA16F 0x881A
#define K_FLOAT 0x1406
#define K_HALF_FLOAT 0x140B
#define K_UNSIGNED_BYTE 0x1401
#define K_FRAMEBUFFER 0x8D40
#define K_COLOR_ATTACHMENT0 0x8CE0
#define K_FRAMEBUFFER_COMPLETE 0x8CD5
#define K_FRAMEBUFFER_BINDING 0x8CA6
#define K_VIEWPORT 0x0BA2
#define K_ACTIVE_TEXTURE 0x84E0
#define K_TEXTURE_BINDING_2D 0x8069
#define K_CURRENT_PROGRAM 0x8B8D
#define K_ARRAY_BUFFER 0x8892
#define K_ARRAY_BUFFER_BINDING 0x8894
#define K_VERTEX_ARRAY_BINDING 0x85B5
#define K_STATIC_DRAW 0x88E4
#define K_TRIANGLES 0x0004
#define K_BLEND 0x0BE2
#define K_DEPTH_TEST 0x0B71
#define K_CULL_FACE 0x0B44
#define K_SCISSOR_TEST 0x0C11
#define K_STENCIL_TEST 0x0B90
#define K_DEPTH_WRITEMASK 0x0B72
#define K_COLOR_WRITEMASK 0x0C23
#define K_VERTEX_SHADER 0x8B31
#define K_FRAGMENT_SHADER 0x8B30
#define K_COMPILE_STATUS 0x8B81
#define K_LINK_STATUS 0x8B82

Ps2xSfxGl11710 g_sfxGl11710;
#define G g_sfxGl11710

int ps2xSfx11710Env(const char *name)
{
    const char *e = getenv(name);
    return e && e[0] && e[0] != '0';
}

int ps2xSfx11710Available(void)
{
#if defined(__vita__) || defined(__3DS__) || defined(_3DS)
    return 0; /* (12-24: not on the handhelds) */
#else
    static int v = -1;
    if (v < 0)
    {
        v = ps2xSfx11710Env("PS2X_11710_OFF") ? 0 : 1;
        if (!v)
            fprintf(stderr, "[librw] port 11710: scene effects never drawn (PS2X_11710_OFF=1)\n");
    }
    return v;
#endif
}

static int s_gaveUp11710 = 0;

int ps2xSfx11710Wanted(void)
{
    if (s_gaveUp11710 || !ps2xSfx11710Available())
        return 0;
    return ps2xAo11700Wanted() || ps2xSsr11720Wanted() || ps2xVol11790Wanted() || ps2xWeather11791Wanted() || ps2xDof11793Wanted(); /* (port 11720: + REFLECTIONS; 11790: + the fog volume; 11791: + FALLING ASH, BLOOD RAIN; 11793: + CUTSCENE DEPTH OF FIELD) */
}

/* ---------------------------------------------------------------- OpenGL */
static int s_glOk11710 = 0;

static int s_realGl14600 = 0; /* port 14600 */
int ps2xSfx11710RealGl(void) { return s_realGl14600; }

static int loadGl11710(void *(*getProc)(const char *))
{
    if (s_glOk11710)
        return 1;
    if (!getProc)
        return 0;
#define L11710(field, name)                                                                         \
    do                                                                                              \
    {                                                                                               \
        void *p_ = getProc(name);                                                                   \
        if (!p_)                                                                                    \
        {                                                                                           \
            fprintf(stderr, "[librw] port 11710: no %s -- scene effects off for this run\n", name); \
            return 0;                                                                               \
        }                                                                                           \
        memcpy(&G.field, &p_, sizeof p_);                                                           \
    } while (0)
    L11710(GetIntegerv, "glGetIntegerv");
    L11710(GetBooleanv, "glGetBooleanv");
    L11710(IsEnabled, "glIsEnabled");
    L11710(Enable, "glEnable");
    L11710(Disable, "glDisable");
    L11710(DepthMask, "glDepthMask");
    L11710(ColorMask, "glColorMask");
    L11710(Viewport, "glViewport");
    L11710(GenTextures, "glGenTextures");
    L11710(ActiveTexture, "glActiveTexture");
    L11710(BindTexture, "glBindTexture");
    L11710(TexImage2D, "glTexImage2D");
    L11710(TexParameteri, "glTexParameteri");
    L11710(CopyTexSubImage2D, "glCopyTexSubImage2D");
    L11710(GenFramebuffers, "glGenFramebuffers");
    L11710(BindFramebuffer, "glBindFramebuffer");
    L11710(FramebufferTexture2D, "glFramebufferTexture2D");
    L11710(CheckFramebufferStatus, "glCheckFramebufferStatus");
    L11710(GenBuffers, "glGenBuffers");
    L11710(BindBuffer, "glBindBuffer");
    L11710(BufferData, "glBufferData");
    L11710(GenVertexArrays, "glGenVertexArrays");
    L11710(BindVertexArray, "glBindVertexArray");
    L11710(EnableVertexAttribArray, "glEnableVertexAttribArray");
    L11710(VertexAttribPointer, "glVertexAttribPointer");
    L11710(DrawArrays, "glDrawArrays");
    L11710(CreateShader, "glCreateShader");
    L11710(ShaderSource, "glShaderSource");
    L11710(CompileShader, "glCompileShader");
    L11710(GetShaderiv, "glGetShaderiv");
    L11710(GetShaderInfoLog, "glGetShaderInfoLog");
    L11710(DeleteShader, "glDeleteShader");
    L11710(CreateProgram, "glCreateProgram");
    L11710(AttachShader, "glAttachShader");
    L11710(BindAttribLocation, "glBindAttribLocation");
    L11710(LinkProgram, "glLinkProgram");
    L11710(GetProgramiv, "glGetProgramiv");
    L11710(GetProgramInfoLog, "glGetProgramInfoLog");
    L11710(UseProgram, "glUseProgram");
    L11710(GetUniformLocation, "glGetUniformLocation");
    L11710(Uniform1i, "glUniform1i");
    L11710(Uniform4f, "glUniform4f");
#undef L11710
    { /* port 14600: optional: blending for the weather's cards, and who draws (a real driver or our translation) */
        void *p_ = getProc("glBlendFuncSeparate");
        memcpy(&G.BlendFuncSeparate, &p_, sizeof p_);
        p_ = getProc("glBlendEquationSeparate");
        memcpy(&G.BlendEquationSeparate, &p_, sizeof p_);
        p_ = getProc("glGetString");
        s_realGl14600 = 0;
        if (p_ && G.BlendFuncSeparate && G.BlendEquationSeparate)
        {
            const unsigned char *(CALL11710 * getString)(GLenum11710);
            const char *vendor;
            memcpy(&getString, &p_, sizeof p_);
            vendor = (const char *)getString(0x1F00 /* GL_VENDOR */);
            s_realGl14600 = vendor && strncmp(vendor, "ps2x", 4) != 0;
            fprintf(stderr, "[librw] port 14600: scene effects drawn by %s (%s)\n", vendor ? vendor : "(no vendor)",
                    s_realGl14600 ? "a real OpenGL driver: weather cards allowed" : "the translation: weather cards with port 14601");
        }
    }
    s_glOk11710 = 1;
    return 1;
}

/* ---------------------------------------------------------------- shared shaders */
static const char kVs11710[] =
    "#version 330\n"
    "in vec2 aPos;\n"
    "out vec2 vUv;\n"
    "void main() { vUv = aPos * 0.5 + 0.5; gl_Position = vec4(aPos, 0.0, 1.0); }\n";

/* depth -> (view normal, distance). Distance 0 = nothing there (the far plane: sky, clear colour) */
static const char kFsNormals11710[] = PS2X_SFX11710_GLSL
    "uniform sampler2D uDepth;\n"
    "float distAt(vec2 uv)\n"
    "{\n"
    "    float z = textureLod(uDepth, uv, 0.0).r;\n"
    "    if (z >= 0.99999)\n"
    "        return 0.0;\n"
    "    float ndc = z * 2.0 - 1.0;\n"
    "    return max(uProjA.y / (ndc - uProjA.x * uProjA.z), 1e-4);\n"
    "}\n"
    "void main()\n"
    "{\n"
    "    float d = distAt(vUv);\n"
    "    if (d <= 0.0) { finalColor = vec4(0.0, 0.0, 1.0, 0.0); return; }\n"
    "    vec3 P = viewAt(vUv, d);\n"
    "    vec2 dx = vec2(uSize.z, 0.0), dy = vec2(0.0, uSize.w);\n"
    "    float dr = distAt(vUv + dx), dl = distAt(vUv - dx), du = distAt(vUv + dy), dd = distAt(vUv - dy);\n"
    "    vec3 Pr = dr > 0.0 ? viewAt(vUv + dx, dr) : P;\n"
    "    vec3 Pl = dl > 0.0 ? viewAt(vUv - dx, dl) : P;\n"
    "    vec3 Pu = du > 0.0 ? viewAt(vUv + dy, du) : P;\n"
    "    vec3 Pd = dd > 0.0 ? viewAt(vUv - dy, dd) : P;\n"
    "    // the neighbour on the same surface on each side (the nearer step): no normals bent across an object's edge\n"
    "    vec3 ex = (dr > 0.0 && (dl <= 0.0 || abs(dr - d) <= abs(d - dl))) ? Pr - P : P - Pl;\n"
    "    vec3 ey = (du > 0.0 && (dd <= 0.0 || abs(du - d) <= abs(d - dd))) ? Pu - P : P - Pd;\n"
    "    vec3 N = cross(ex, ey);\n"
    "    float nl = length(N);\n"
    "    N = nl > 1e-12 ? N / nl : -normalize(P);\n"
    "    if (dot(N, P) > 0.0) N = -N; // (towards the camera)\n"
    "    finalColor = vec4(N, d);\n"
    "}\n";

/* the alpha back to 1 (drawn with only alpha written: a clear would ignore the write mask on DIRECTX 9 / VULKAN) */
static const char kFsAlpha11710[] =
    "#version 330\n"
    "in vec2 vUv;\n"
    "out vec4 finalColor;\n"
    "void main() { finalColor = vec4(0.0, 0.0, 0.0, 1.0); }\n";

/* ---------------------------------------------------------------- what is kept */
static struct
{
    int tried, ok;
    GLuint11710 vbo, vao, normals, alpha;
    GLint11710 normalsDepth;
    GLuint11710 ndTex, ndFbo, copyTex;
    int ndW, ndH, copyW, copyH;
    int ndFresh, copyFresh;
    Ps2xSfx11710Frame frame;
    Ps2xSfx11710Source source[kSfx11710Kinds];
    unsigned long frames;
} s11710;

static double nowMs11710(void) { return (double)clock() * 1000.0 / (double)CLOCKS_PER_SEC; }

static GLuint11710 shader11710(GLenum11710 kind, const char *text, const char *what)
{
    GLuint11710 s = G.CreateShader(kind);
    GLint11710 ok = 0;
    if (!s)
        return 0;
    G.ShaderSource(s, 1, &text, NULL);
    G.CompileShader(s);
    G.GetShaderiv(s, K_COMPILE_STATUS, &ok);
    if (!ok)
    {
        char log[1024];
        GLsizei11710 n = 0;
        log[0] = 0;
        G.GetShaderInfoLog(s, (GLsizei11710)sizeof log - 1, &n, log);
        log[n > 0 && n < (GLsizei11710)sizeof log ? n : 0] = 0;
        fprintf(stderr, "[librw] port 11710: the %s shader didn't build: %s\n", what, log);
        G.DeleteShader(s);
        return 0;
    }
    return s;
}

GLuint11710 ps2xSfx11710Program(const char *fs, const char *what)
{
    GLuint11710 v = shader11710(K_VERTEX_SHADER, kVs11710, what), f = v ? shader11710(K_FRAGMENT_SHADER, fs, what) : 0, p;
    GLint11710 ok = 0;
    if (!v || !f)
    {
        if (v)
            G.DeleteShader(v);
        return 0;
    }
    p = G.CreateProgram();
    G.AttachShader(p, v);
    G.AttachShader(p, f);
    G.BindAttribLocation(p, 0, "aPos");
    G.LinkProgram(p);
    G.GetProgramiv(p, K_LINK_STATUS, &ok);
    G.DeleteShader(v);
    G.DeleteShader(f);
    if (!ok)
    {
        char log[1024];
        GLsizei11710 n = 0;
        log[0] = 0;
        G.GetProgramInfoLog(p, (GLsizei11710)sizeof log - 1, &n, log);
        log[n > 0 && n < (GLsizei11710)sizeof log ? n : 0] = 0;
        fprintf(stderr, "[librw] port 11710: the %s program didn't link: %s\n", what, log);
        return 0;
    }
    return p;
}

void ps2xSfx11710FrameUniforms(GLuint11710 p)
{
    const Ps2xSfx11710Frame *f = &s11710.frame;
    const float *m = f->proj;
    const float ws = m[11] < 0.0f ? -1.0f : 1.0f; /* the sign w takes from the view's z */
    G.Uniform4f(G.GetUniformLocation(p, "uProjA"), m[10], m[14], ws, 0.0f);
    G.Uniform4f(G.GetUniformLocation(p, "uProjB"), m[0], m[5], m[8], m[9]);
    G.Uniform4f(G.GetUniformLocation(p, "uSize"), (float)f->w, (float)f->h, 1.0f / (float)f->w, 1.0f / (float)f->h);
    G.Uniform4f(G.GetUniformLocation(p, "uFogSfx"), f->fog[0], f->fog[1], f->fog[2], f->fog[3]);
}

void ps2xSfx11710Tex(int unit, GLuint11710 tex, GLint11710 loc)
{
    G.ActiveTexture(K_TEXTURE0 + (GLenum11710)unit);
    G.BindTexture(K_TEXTURE_2D, tex);
    G.Uniform1i(loc, unit);
}

int ps2xSfx11710Target(GLuint11710 *tex, GLuint11710 *fbo, int *tw, int *th, int w, int h, int half, int linear)
{
    if (*tex && *tw == w && *th == h)
        return 1;
    G.ActiveTexture(K_TEXTURE0);
    if (!*tex)
        G.GenTextures(1, tex);
    G.BindTexture(K_TEXTURE_2D, *tex);
    G.TexImage2D(K_TEXTURE_2D, 0, half ? K_RGBA16F : K_RGBA8, w, h, 0, K_RGBA, half ? K_HALF_FLOAT : K_UNSIGNED_BYTE, NULL);
    G.TexParameteri(K_TEXTURE_2D, K_TEXTURE_MIN_FILTER, linear ? K_LINEAR : K_NEAREST);
    G.TexParameteri(K_TEXTURE_2D, K_TEXTURE_MAG_FILTER, linear ? K_LINEAR : K_NEAREST);
    G.TexParameteri(K_TEXTURE_2D, K_TEXTURE_WRAP_S, K_CLAMP_TO_EDGE);
    G.TexParameteri(K_TEXTURE_2D, K_TEXTURE_WRAP_T, K_CLAMP_TO_EDGE);
    *tw = w;
    *th = h;
    if (fbo)
    {
        if (!*fbo)
            G.GenFramebuffers(1, fbo);
        G.BindFramebuffer(K_FRAMEBUFFER, *fbo);
        G.FramebufferTexture2D(K_FRAMEBUFFER, K_COLOR_ATTACHMENT0, K_TEXTURE_2D, *tex, 0);
        if (G.CheckFramebufferStatus(K_FRAMEBUFFER) != K_FRAMEBUFFER_COMPLETE)
        {
            fprintf(stderr, "[librw] port 11710: a %d x %d target couldn't be made\n", w, h);
            *tw = *th = 0;
            return 0;
        }
    }
    return 1;
}

void ps2xSfx11710Draw(GLuint11710 fbo, int w, int h)
{
    G.BindFramebuffer(K_FRAMEBUFFER, fbo);
    G.Viewport(0, 0, w, h);
    G.BindVertexArray(s11710.vao);
    G.DrawArrays(K_TRIANGLES, 0, 3);
}

const Ps2xSfx11710Frame *ps2xSfx11710FrameNow(void) { return &s11710.frame; }

GLuint11710 ps2xSfx11710Normals(void)
{
    const Ps2xSfx11710Frame *f = &s11710.frame;
    if (s11710.ndFresh)
        return s11710.ndTex;
    if (!ps2xSfx11710Target(&s11710.ndTex, &s11710.ndFbo, &s11710.ndW, &s11710.ndH, f->w, f->h, 1, 0))
        return 0;
    G.UseProgram(s11710.normals);
    ps2xSfx11710FrameUniforms(s11710.normals);
    ps2xSfx11710Tex(0, f->depth, s11710.normalsDepth);
    ps2xSfx11710Draw(s11710.ndFbo, f->w, f->h);
    s11710.ndFresh = 1;
    return s11710.ndTex;
}

GLuint11710 ps2xSfx11710Copy(void)
{
    const Ps2xSfx11710Frame *f = &s11710.frame;
    if (s11710.copyFresh)
        return s11710.copyTex;
    if (!ps2xSfx11710Target(&s11710.copyTex, NULL, &s11710.copyW, &s11710.copyH, f->w, f->h, 0, 0))
        return 0;
    G.BindFramebuffer(K_FRAMEBUFFER, f->fbo);
    G.ActiveTexture(K_TEXTURE0);
    G.BindTexture(K_TEXTURE_2D, s11710.copyTex);
    G.CopyTexSubImage2D(K_TEXTURE_2D, 0, 0, 0, 0, 0, f->w, f->h);
    s11710.copyFresh = 1;
    return s11710.copyTex;
}

void ps2xSfx11710Changed(void) { s11710.copyFresh = 0; }

void ps2xSfx11710SetSource(int kind, Ps2xSfx11710Source fn)
{
    if (kind >= 0 && kind < kSfx11710Kinds)
        s11710.source[kind] = fn;
}

GLuint11710 ps2xSfx11710SourceTex(int kind)
{
    if (kind < 0 || kind >= kSfx11710Kinds || !s11710.source[kind])
        return 0;
    return s11710.source[kind](&s11710.frame, kind);
}

static int make11710(void)
{
    static const float tri[6] = {-1.0f, -1.0f, 3.0f, -1.0f, -1.0f, 3.0f}; /* one triangle over the whole picture */
    double t0;
    if (s11710.tried)
        return s11710.ok;
    s11710.tried = 1;
    t0 = nowMs11710();
    s11710.normals = ps2xSfx11710Program(kFsNormals11710, "normals");
    s11710.alpha = s11710.normals ? ps2xSfx11710Program(kFsAlpha11710, "alpha") : 0;
    if (!s11710.normals || !s11710.alpha)
        return 0;
    s11710.normalsDepth = G.GetUniformLocation(s11710.normals, "uDepth");
    G.GenVertexArrays(1, &s11710.vao);
    G.BindVertexArray(s11710.vao);
    G.GenBuffers(1, &s11710.vbo);
    G.BindBuffer(K_ARRAY_BUFFER, s11710.vbo);
    G.BufferData(K_ARRAY_BUFFER, (GLsizeiptr11710)sizeof tri, tri, K_STATIC_DRAW);
    G.EnableVertexAttribArray(0);
    G.VertexAttribPointer(0, 2, K_FLOAT, 0, 0, NULL);
    s11710.ok = 1;
    fprintf(stderr, "[librw] port 11710: scene effects' shared shaders built in %.0f ms\n", nowMs11710() - t0);
    return 1;
}

int ps2xSfx11710FinalWanted(void)
{
    if (s_gaveUp11710 || !ps2xSfx11710Available())
        return 0;
    return ps2xGrade11730Wanted(); /* (port 11730: COLOR GRADING) */
}

/* stage 0: the scene passes (+ the alpha back to 1); stage 1: the final passes */
static int run11710(const Ps2xSfx11710Frame *f, void *(*getProc)(const char *name), int stage)
{
    GLint11710 fbo = 0, vp[4] = {0, 0, 0, 0}, active = 0, prog = 0, abuf = 0, vao = 0, units[4] = {0, 0, 0, 0};
    GLboolean11710 blend, depthTest, cull, scissor, stencil, depthMask = 1, cmask[4] = {1, 1, 1, 1};
    int i, drew = 0;

    if (!f || !(stage == 0 ? ps2xSfx11710Wanted() : ps2xSfx11710FinalWanted()) || f->w < 16 || f->h < 16 || !f->fbo || !f->color)
        return 0;
    if (stage == 0 && (f->proj[0] == 0.0f || f->proj[5] == 0.0f || f->proj[14] == 0.0f))
        return 0; /* (no perspective camera: nothing to work out) */
    if (stage == 0 && !f->depth)
        return 0;
    if (!loadGl11710(getProc))
    {
        s_gaveUp11710 = 1;
        return 0;
    }
    G.GetIntegerv(K_FRAMEBUFFER_BINDING, &fbo);
    if (stage == 0 && (unsigned)fbo != f->fbo) /* (the final passes bind the 3D picture themselves) */
    {
        static int s_told = 0; /* the 3D picture isn't the one being drawn into right now: left alone */
        if (!s_told)
        {
            s_told = 1;
            fprintf(stderr, "[librw] port 11710: scene effects skipped: drawing into target %d, not the 3D picture %u\n", (int)fbo, f->fbo);
        }
        return 0;
    }

    /* what is set now, to put back */
    G.GetIntegerv(K_VIEWPORT, vp);
    G.GetIntegerv(K_ACTIVE_TEXTURE, &active);
    G.GetIntegerv(K_CURRENT_PROGRAM, &prog);
    G.GetIntegerv(K_ARRAY_BUFFER_BINDING, &abuf);
    G.GetIntegerv(K_VERTEX_ARRAY_BINDING, &vao);
    for (i = 0; i < 4; ++i)
    {
        G.ActiveTexture(K_TEXTURE0 + (GLenum11710)i);
        G.GetIntegerv(K_TEXTURE_BINDING_2D, &units[i]);
    }
    blend = G.IsEnabled(K_BLEND);
    depthTest = G.IsEnabled(K_DEPTH_TEST);
    cull = G.IsEnabled(K_CULL_FACE);
    scissor = G.IsEnabled(K_SCISSOR_TEST);
    stencil = G.IsEnabled(K_STENCIL_TEST);
    G.GetBooleanv(K_DEPTH_WRITEMASK, &depthMask);
    G.GetBooleanv(K_COLOR_WRITEMASK, cmask);

    if (make11710())
    {
        s11710.frame = *f;
        s11710.ndFresh = 0;
        s11710.copyFresh = 0;
        G.Disable(K_BLEND);
        G.Disable(K_DEPTH_TEST);
        G.Disable(K_CULL_FACE);
        G.Disable(K_SCISSOR_TEST);
        G.Disable(K_STENCIL_TEST);
        G.DepthMask(0);
        G.ColorMask(1, 1, 1, 1);

        if (stage == 0)
        {
            /* the passes, in order (each keeps the picture's alpha as it found it) */
            drew |= ps2xAo11700Pass();
            drew |= ps2xSsr11720Pass(); /* port 11720: REFLECTIONS */
            drew |= ps2xVol11790Pass(); /* port 11790: the fog volume (VOLUMETRIC FOG, FOG STYLE, DISTANCE FOG QUALITY) */
            drew |= ps2xWeather11791Pass(); /* port 11791: FALLING ASH, BLOOD RAIN (over the fog: they fade into it themselves) */
            drew |= ps2xDof11793Pass(); /* port 11793: CUTSCENE DEPTH OF FIELD (last: it softens all of the above) */

            /* the alpha back to 1, as the solid meshes left it before these ports */
            G.ColorMask(0, 0, 0, 1);
            G.UseProgram(s11710.alpha);
            ps2xSfx11710Draw(f->fbo, f->w, f->h);
            ++s11710.frames;
            if (s11710.frames == 1u || s11710.frames % 1800u == 0u)
                fprintf(stderr, "[librw] port 11710: scene effects: %lu frames (3D %d x %d)%s\n", s11710.frames, f->w, f->h,
                        drew ? "" : " (no pass drew)");
        }
        else
        {
            /* the final passes, over the 3D and the game's own screen effects, before the 2D */
            drew |= ps2xGrade11730Pass(); /* port 11730: COLOR GRADING */
        }
    }
    else if (!s_gaveUp11710)
    {
        s_gaveUp11710 = 1;
        fprintf(stderr, "[librw] port 11710: scene effects gave up for this run (see the line above)\n");
    }

    /* everything back as it was */
    G.BindFramebuffer(K_FRAMEBUFFER, (GLuint11710)fbo);
    G.Viewport(vp[0], vp[1], vp[2], vp[3]);
    for (i = 3; i >= 0; --i)
    {
        G.ActiveTexture(K_TEXTURE0 + (GLenum11710)i);
        G.BindTexture(K_TEXTURE_2D, (GLuint11710)units[i]);
    }
    G.ActiveTexture((GLenum11710)active);
    G.UseProgram((GLuint11710)prog);
    G.BindVertexArray((GLuint11710)vao);
    G.BindBuffer(K_ARRAY_BUFFER, (GLuint11710)abuf);
    if (blend) G.Enable(K_BLEND); else G.Disable(K_BLEND);
    if (depthTest) G.Enable(K_DEPTH_TEST); else G.Disable(K_DEPTH_TEST);
    if (cull) G.Enable(K_CULL_FACE); else G.Disable(K_CULL_FACE);
    if (scissor) G.Enable(K_SCISSOR_TEST); else G.Disable(K_SCISSOR_TEST);
    if (stencil) G.Enable(K_STENCIL_TEST); else G.Disable(K_STENCIL_TEST);
    G.DepthMask(depthMask);
    G.ColorMask(cmask[0], cmask[1], cmask[2], cmask[3]);
    return 1;
}

int ps2xSfx11710Run(const Ps2xSfx11710Frame *f, void *(*getProc)(const char *name)) { return run11710(f, getProc, 0); }
int ps2xSfx11710RunFinal(const Ps2xSfx11710Frame *f, void *(*getProc)(const char *name)) { return run11710(f, getProc, 1); }
