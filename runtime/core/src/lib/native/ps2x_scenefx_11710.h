/* port 11710: SCENE EFFECTS BASE, the one place the screen-space 3D effects run (12-24: "we could add ray
   tracing for the vulkan path if possible. but for non-raytracing we could add screen space reflections and
   corrective color passes and such"). Plain C.

   Once a frame, after the solid meshes are in the 3D picture and its depth and before the see-through ones (smoke,
   glows, the torch's beam, glass) and the 2D, ps2xSfx11710Run runs the scene passes in order:
     1 AMBIENT OCCLUSION (port 11700)
     2 REFLECTIONS (port 11720)
   and then puts the picture's alpha back to 1 (what the solid meshes always left there before these ports).
   Later, over the finished 3D and the game's own screen effects and before the 2D, ps2xSfx11710RunFinal runs the
   final passes (3 COLOR GRADING, port 11730).
   It owns what the passes share, so each is made once a frame and every renderer gets the same (plain GLSL 330
   through the game's OpenGL front end: OPENGL, VULKAN and DIRECTX 9):
     - the OpenGL calls (from the drawing layer's loader), every value they change put back as it was
     - one full-screen triangle, the shader builder, targets that follow the picture's size
     - the distance + view-space normal picture made from the depth (from the frame's own projection)
     - a copy of the picture as it is now (made again after a pass draws into it)
     - the picture's alpha as the lit shader writes it when a pass wants it (ps2xSfx11710Wanted):
         alpha in [0.5, 1]  : a plain surface,  ambient share s = (1 - alpha) * 2   (1 = none of it: the old 1.0)
         alpha in [0, 0.49] : a glossy level surface (port 11720), s = 1 - alpha / 0.49
       (s = how much of the finished pixel is the ambient / baked light, fog already in it)
     - the game's fog for the frame (on, end, start), so every pass fades with it
   RAY TRACING later (Vulkan's ray query): a "source" can be given per kind (occlusion, reflections); a pass that
   finds one uses its picture in place of its own screen-space one (ps2xSfx11710SetSource), so ray-traced occlusion
   or reflections plug in here without touching the passes' put-in steps.
   Not on PS Vita / 3DS builds. PS2X_11710_OFF=1: none of the scene passes run (the options stay as set).
   Log lines "[librw] port 11710:". */
#ifndef PS2X_SCENEFX_11710_H
#define PS2X_SCENEFX_11710_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* the frame's 3D picture: its target (OpenGL framebuffer name), colour and depth textures, size, the camera's
   projection (camera space -> clip space, column by column: the scene's own, its view is in the meshes' matrices),
   the world's up in camera space (x along the camera's right, y its up, z ahead; 0 0 0 = not known) and the game's
   fog (x: on > 0.5, y: all fog at this distance, z: fog starts at this distance; as the lit shader's uFog) */
typedef struct Ps2xSfx11710Frame
{
    unsigned fbo, color, depth;
    int w, h;
    float proj[16];
    float up[3];
    float fog[4];
    /* port 11790: the fog volume's: world -> camera space (3 rows of x y z t: the camera space above), the torch in
       camera space (on, its place, where it points, its cone's cos, its colour), the fog's colour, 1 = an outdoor
       area (the zone's kind 3), seconds since the start */
    float view[12];
    int torchOn;
    float torchPos[3], torchDir[3], torchCos, torchColor[3];
    float fogColor[3];
    int outdoor;
    float time;
    /* port 11791: this room's weather (ps2x_weather_11791.h: 0 none, 1 ash, 2 rain) */
    int weather;
    /* port 11793: 1 = an in-game cutscene's camera runs (CUTSCENE DEPTH OF FIELD) */
    int cutscene;
} Ps2xSfx11710Frame;

/* 1 = some scene pass is on this frame (the lit shader should write its alpha as above; the frame's picture is
   wanted). 0 on PS Vita / 3DS and with PS2X_11710_OFF=1 */
int ps2xSfx11710Wanted(void);
/* 1 = the scene passes may run in this build and run */
int ps2xSfx11710Available(void);
/* Runs the scene passes into f->fbo (which must be the bound target, else nothing is drawn). getProc: the OpenGL
   loader the drawing layer uses. Returns 1 when it changed OpenGL state (all put back; librw must still be told to
   set its own again: ps2xForgetGlState) */
int ps2xSfx11710Run(const Ps2xSfx11710Frame *f, void *(*getProc)(const char *name));

/* the final passes (port 11730: COLOR GRADING), once a frame over the 3D and the game's own screen effects (bloom,
   motion blur...), before the item viewer and the 2D. f->depth and the camera aren't needed (may be 0) */
int ps2xSfx11710FinalWanted(void);
int ps2xSfx11710RunFinal(const Ps2xSfx11710Frame *f, void *(*getProc)(const char *name));

/* ---------------------------------------------------------------- for the passes (inside ps2xSfx11710Run only) */
typedef unsigned int GLenum11710;
typedef unsigned int GLuint11710;
typedef int GLint11710;
typedef int GLsizei11710;
typedef unsigned char GLboolean11710;
typedef float GLfloat11710;
typedef char GLchar11710;
typedef ptrdiff_t GLsizeiptr11710;
#if defined(_WIN32) && !defined(_WIN64)
#define CALL11710 __stdcall
#else
#define CALL11710
#endif
typedef struct Ps2xSfxGl11710
{
    void(CALL11710 *GetIntegerv)(GLenum11710, GLint11710 *);
    void(CALL11710 *GetBooleanv)(GLenum11710, GLboolean11710 *);
    GLboolean11710(CALL11710 *IsEnabled)(GLenum11710);
    void(CALL11710 *Enable)(GLenum11710);
    void(CALL11710 *Disable)(GLenum11710);
    void(CALL11710 *DepthMask)(GLboolean11710);
    void(CALL11710 *ColorMask)(GLboolean11710, GLboolean11710, GLboolean11710, GLboolean11710);
    void(CALL11710 *Viewport)(GLint11710, GLint11710, GLsizei11710, GLsizei11710);
    void(CALL11710 *GenTextures)(GLsizei11710, GLuint11710 *);
    void(CALL11710 *ActiveTexture)(GLenum11710);
    void(CALL11710 *BindTexture)(GLenum11710, GLuint11710);
    void(CALL11710 *TexImage2D)(GLenum11710, GLint11710, GLint11710, GLsizei11710, GLsizei11710, GLint11710, GLenum11710, GLenum11710, const void *);
    void(CALL11710 *TexParameteri)(GLenum11710, GLenum11710, GLint11710);
    void(CALL11710 *CopyTexSubImage2D)(GLenum11710, GLint11710, GLint11710, GLint11710, GLint11710, GLint11710, GLsizei11710, GLsizei11710);
    void(CALL11710 *GenFramebuffers)(GLsizei11710, GLuint11710 *);
    void(CALL11710 *BindFramebuffer)(GLenum11710, GLuint11710);
    void(CALL11710 *FramebufferTexture2D)(GLenum11710, GLenum11710, GLenum11710, GLuint11710, GLint11710);
    GLenum11710(CALL11710 *CheckFramebufferStatus)(GLenum11710);
    void(CALL11710 *GenBuffers)(GLsizei11710, GLuint11710 *);
    void(CALL11710 *BindBuffer)(GLenum11710, GLuint11710);
    void(CALL11710 *BufferData)(GLenum11710, GLsizeiptr11710, const void *, GLenum11710);
    void(CALL11710 *GenVertexArrays)(GLsizei11710, GLuint11710 *);
    void(CALL11710 *BindVertexArray)(GLuint11710);
    void(CALL11710 *EnableVertexAttribArray)(GLuint11710);
    void(CALL11710 *VertexAttribPointer)(GLuint11710, GLint11710, GLenum11710, GLboolean11710, GLsizei11710, const void *);
    void(CALL11710 *DrawArrays)(GLenum11710, GLint11710, GLsizei11710);
    GLuint11710(CALL11710 *CreateShader)(GLenum11710);
    void(CALL11710 *ShaderSource)(GLuint11710, GLsizei11710, const GLchar11710 *const *, const GLint11710 *);
    void(CALL11710 *CompileShader)(GLuint11710);
    void(CALL11710 *GetShaderiv)(GLuint11710, GLenum11710, GLint11710 *);
    void(CALL11710 *GetShaderInfoLog)(GLuint11710, GLsizei11710, GLsizei11710 *, GLchar11710 *);
    void(CALL11710 *DeleteShader)(GLuint11710);
    GLuint11710(CALL11710 *CreateProgram)(void);
    void(CALL11710 *AttachShader)(GLuint11710, GLuint11710);
    void(CALL11710 *BindAttribLocation)(GLuint11710, GLuint11710, const GLchar11710 *);
    void(CALL11710 *LinkProgram)(GLuint11710);
    void(CALL11710 *GetProgramiv)(GLuint11710, GLenum11710, GLint11710 *);
    void(CALL11710 *GetProgramInfoLog)(GLuint11710, GLsizei11710, GLsizei11710 *, GLchar11710 *);
    void(CALL11710 *UseProgram)(GLuint11710);
    GLint11710(CALL11710 *GetUniformLocation)(GLuint11710, const GLchar11710 *);
    void(CALL11710 *Uniform1i)(GLint11710, GLint11710);
    void(CALL11710 *Uniform4f)(GLint11710, GLfloat11710, GLfloat11710, GLfloat11710, GLfloat11710);
    /* port 14600: looked up but not required (NULL when the driver has none; the weather then draws as before) */
    void(CALL11710 *BlendFuncSeparate)(GLenum11710, GLenum11710, GLenum11710, GLenum11710);
    void(CALL11710 *BlendEquationSeparate)(GLenum11710, GLenum11710);
} Ps2xSfxGl11710;
extern Ps2xSfxGl11710 g_sfxGl11710; /* (filled before any pass runs) */

/* the shared top of every pass's fragment shader: vUv, finalColor, the frame's projection (uProjA = m10, m14, the
   w sign, -; uProjB = m0, m5, m8, m9), uSize (w, h, 1/w, 1/h), uFogSfx (the frame's fog), and:
     vec3 viewAt(vec2 uv, float d)    the view-space point at uv, distance d (d > 0 ahead)
     vec3 uvAt(vec3 P)                where view point P lands: xy = uv, z = its distance
     float shareOf(float a)           the ambient share from the picture's alpha (above)
     float glossOf(float a)           1 = a glossy level surface
     float fogKeep(float d)           1 = no fog at distance d, 0 = all fog */
#define PS2X_SFX11710_GLSL                                                                                           \
    "#version 330\n"                                                                                                 \
    "in vec2 vUv;\n"                                                                                                 \
    "out vec4 finalColor;\n"                                                                                         \
    "uniform vec4 uProjA;\n"                                                                                         \
    "uniform vec4 uProjB;\n"                                                                                         \
    "uniform vec4 uSize;\n"                                                                                          \
    "uniform vec4 uFogSfx;\n"                                                                                        \
    "vec3 viewAt(vec2 uv, float d)\n"                                                                                \
    "{\n"                                                                                                            \
    "    vec2 ndc = uv * 2.0 - 1.0;\n"                                                                               \
    "    return vec3(d * (ndc.x - uProjB.z * uProjA.z) / uProjB.x, d * (ndc.y - uProjB.w * uProjA.z) / uProjB.y, d);\n" \
    "}\n"                                                                                                            \
    "vec3 uvAt(vec3 P)\n"                                                                                            \
    "{\n"                                                                                                            \
    "    vec2 ndc = vec2(P.x * uProjB.x / P.z + uProjB.z * uProjA.z, P.y * uProjB.y / P.z + uProjB.w * uProjA.z);\n"  \
    "    return vec3(ndc * 0.5 + 0.5, P.z);\n"                                                                       \
    "}\n"                                                                                                            \
    "float shareOf(float a) { return a < 0.495 ? clamp(1.0 - a / 0.49, 0.0, 1.0) : clamp((1.0 - a) * 2.0, 0.0, 1.0); }\n" \
    "float glossOf(float a) { return a < 0.495 ? 1.0 : 0.0; }\n"                                                     \
    "float fogKeep(float d) { return uFogSfx.x > 0.5 ? clamp((uFogSfx.y - d) / max(uFogSfx.y - uFogSfx.z, 1e-3), 0.0, 1.0) : 1.0; }\n"

/* a program from the shared vertex shader and this fragment shader (0 = it didn't build; logged with what) */
GLuint11710 ps2xSfx11710Program(const char *fs, const char *what);
/* the frame's projection, size and fog into program p's uniforms (p in use) */
void ps2xSfx11710FrameUniforms(GLuint11710 p);
/* tex on unit, given to the sampler at loc */
void ps2xSfx11710Tex(int unit, GLuint11710 tex, GLint11710 loc);
/* a picture of this size, made again when the size changes; with fbo: a target around it. half: RGBA16F (else
   RGBA8). linear: filtered (else nearest). 1 = ready */
int ps2xSfx11710Target(GLuint11710 *tex, GLuint11710 *fbo, int *tw, int *th, int w, int h, int half, int linear);
/* the full-screen triangle into fbo (w x h) with the program in use */
void ps2xSfx11710Draw(GLuint11710 fbo, int w, int h);
/* this frame's picture, its distance + normal picture (made on first ask), and a copy of the picture as it is now */
const Ps2xSfx11710Frame *ps2xSfx11710FrameNow(void);
GLuint11710 ps2xSfx11710Normals(void);
GLuint11710 ps2xSfx11710Copy(void);
/* a pass drew into the 3D picture: the next ps2xSfx11710Copy copies it again */
void ps2xSfx11710Changed(void);
/* port 14600: 1 = the passes draw through a real OpenGL driver (not the DIRECTX 9 / VULKAN translation, whose
   GL_VENDOR is "ps2x") and blending can be set (BlendFuncSeparate + BlendEquationSeparate found) */
int ps2xSfx11710RealGl(void);
/* 1 = PS2X_<port>_DEBUG style switch name is on (cached by the caller) */
int ps2xSfx11710Env(const char *name);

/* ray tracing / other sources: kind 0 occlusion (r = visibility 0..1), 1 reflections (rgb, a = weight).
   fn returns a texture the size of the picture for this frame, or 0 (then the pass does its own) */
enum { kSfx11710Occlusion = 0, kSfx11710Reflections = 1, kSfx11710Kinds = 2 };
typedef GLuint11710 (*Ps2xSfx11710Source)(const Ps2xSfx11710Frame *f, int kind);
void ps2xSfx11710SetSource(int kind, Ps2xSfx11710Source fn);
GLuint11710 ps2xSfx11710SourceTex(int kind);

#ifdef __cplusplus
}
#endif

#endif
