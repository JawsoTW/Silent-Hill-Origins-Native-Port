/* port 13900 (12-25: "update opengl to the newest iteration"): the OpenGL window asks for OpenGL 4.6 core, the
   newest OpenGL there is, and steps down (4.5, 4.3, 4.1, 3.3) only if the driver can't make it. Before, it asked for
   3.3: most drivers gave their newest anyway, but some (Intel's) give exactly what is asked, so the 4.x calls the
   renderer uses when it can (picture copies, texture arrays) were missing there. Plain C.
   PS2X_13900_OFF=1: 3.3 only, as before. */
#ifndef PS2X_GL46_13900_H
#define PS2X_GL46_13900_H
#ifdef __cplusplus
extern "C" {
#endif
/* the versions to try, newest first, into out[i][0] major / out[i][1] minor; returns how many (at most max) */
int ps2xGl13900Versions(int out[][2], int max);
/* the version the window's context was made with (0 0 until then) */
void ps2xGl13900Got(int major, int minor);
int ps2xGl13900Major(void);
int ps2xGl13900Minor(void);
#ifdef __cplusplus
}
#endif
#endif
