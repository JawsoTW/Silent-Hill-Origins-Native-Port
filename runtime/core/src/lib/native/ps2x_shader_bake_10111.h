/* port 10111: settings that can't change while the game runs (start-up switches) written into a shader's text as
   constants instead of uniforms, so the GPU's compiler drops the paths they turn off. The same numbers, the same
   pictures; no new programs (each shader is still built once, at start). PS2X_10111_OFF=1: the uniforms as before */
#ifndef PS2X_SHADER_BAKE_10111_H
#define PS2X_SHADER_BAKE_10111_H
#ifdef __cplusplus
extern "C" {
#endif

typedef struct Ps2xBake10111
{
    const char *name; /* the uniform's name, e.g. "uTorchVOld" */
    int isFloat;      /* 0: "uniform int name;"  1: "uniform float name;" */
    int i;
    float f;
} Ps2xBake10111;

int ps2xBake10111On(void);
/* a copy of src (malloc'd, the caller frees it) with each listed "uniform int|float name;" declaration made
   "const int|float name = value;"; *count = how many were found. NULL when src is NULL or out of memory */
char *ps2xShaderBake10111(const char *src, const Ps2xBake10111 *list, int n, int *count);

#ifdef __cplusplus
}
#endif
#endif
