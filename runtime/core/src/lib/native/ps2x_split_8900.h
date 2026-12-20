/* port 8900 (12-12: is the window CPU-bound, GPU-bound or waiting? log only): where each window frame's time goes,
   and how busy the window thread and the whole program are on the CPU. Plain C. PS2X_8900_OFF=1: no line */
#ifndef PS2X_SPLIT_8900_H
#define PS2X_SPLIT_8900_H
#ifdef __cplusplus
extern "C" {
#endif
int ps2xSplit8900On(void);
/* OpenGL's query functions (glGenQueries, glQueryCounter, glGetQueryObjectiv, glGetQueryObjectui64v), once */
void ps2xSplit8900Gl(void *genQueries, void *queryCounter, void *getQueryiv, void *getQueryui64v);
/* 0: the window frame's drawing starts; 1: its drawing is all sent, the swap is next (OpenGL only) */
void ps2xSplit8900Mark(int which);
/* one window frame's parts (ms), after its swap, cap wait and events; cores = the PC's logical cores */
void ps2xSplit8900Frame(double beforeMs, double drawMs, double swapMs, double capMs, double pollMs, int cores);
#ifdef __cplusplus
}
#endif
#endif
