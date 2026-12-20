/* port 9602 (12-16: the native graphics list, step 1): OpenGL STATE KEPT BY US, NOT ASKED OF THE DRIVER. Each of
   librw's host draws (the torch map, the light picture, the effects, the screen passes: ~80 a window frame) asked
   OpenGL for ~25 values before drawing (glGet / glIsEnabled: what the caller had set, to put it back after), and each
   such question can make the driver finish the work queued before it (6001). Now the functions that set those values
   (glEnable, glBlendFunc, glBindTexture, glUseProgram, ...) are wrapped where everything calls them (the loader's
   pointers and glw::proc), and the values are kept here as they are set, per thread (each thread has its own context).
   A value not known yet (or after a context change) is asked once. Checked against the driver for the first 3000 asks
   and 1 in 256 after: on any difference the line says which and this is off for the run (asked as before).
   Real OpenGL only (not Vulkan / SDL_GPU / DX9). Plain C. PS2X_9602_OFF=1: off. */
#ifndef PS2X_GLSTATE_9602_H
#define PS2X_GLSTATE_9602_H
#ifdef __cplusplus
extern "C" {
#endif
typedef struct Ps2xGl9602
{
    unsigned char blend, depthTest, cull, stencil, scissor, depthMask, colorMask[4];
    int depthFunc, cullMode, frontFace, program, activeTex, arrayBuf, vao;
    int srcRgb, dstRgb, srcA, dstA, eqRgb, eqA;
    int units[4]; /* GL_TEXTURE_2D bound on texture units 0-3 */
} Ps2xGl9602;
int ps2xGl9602On(void);
/* once the loader's OpenGL functions are loaded on a real OpenGL context (gfx_ogl_core initCore) */
void ps2xGl9602Install(void);
/* glw::proc(name): our wrapper for a function we keep the value of (NULL: not one, or not installed) */
void *ps2xGl9602Proc(const char *name);
/* this thread's context changed (made current): everything unknown again */
void ps2xGl9602Forget(void);
/* 1: every value is known for this thread (out filled); 0: ask the driver (then ps2xGl9602Put); -1: off or not
   installed (ask the driver as before, nothing kept) */
int ps2xGl9602Get(Ps2xGl9602 *out);
/* 1: this ask is a check: ask the driver too and ps2xGl9602Compare */
int ps2xGl9602Verify(void);
/* values just asked of the driver: known from now */
void ps2xGl9602Put(const Ps2xGl9602 *in);
/* a check: 1 the same; 0 a difference (logged; off for the run) */
int ps2xGl9602Compare(const Ps2xGl9602 *kept, const Ps2xGl9602 *asked);
#ifdef __cplusplus
}
#endif
#endif
