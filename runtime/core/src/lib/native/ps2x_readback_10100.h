/* port 10100 (12-18: "the performance is still very low"; the mirror rooms ran ~450 window fps against ~750
   elsewhere): a few pixels read back from the GPU WITHOUT the CPU waiting for it. Port 9203's black blink probe read 9
   pixels of the finished picture with glReadPixels on every window frame near a mirror; each read made the window
   thread stop until the GPU had finished the whole frame (~1 ms a frame, only near mirrors). Here the 9 reads go into a
   small GPU buffer instead, and their colours are picked up a few frames later once the GPU says they are done (never
   waited for). Plain C, OpenGL only. PS2X_10100_OFF=1: 9203 reads straight back as before */
#ifndef PS2X_READBACK_10100_H
#define PS2X_READBACK_10100_H
#ifdef __cplusplus
extern "C" {
#endif
enum
{
    kPs2xReadback10100Spots = 9
};
/* 1 unless PS2X_10100_OFF=1 (one log line the first time) */
int ps2xReadback10100On(void);
/* OpenGL's functions, from the caller's loader: glGenBuffers, glBindBuffer, glBufferData, glGetBufferSubData,
   glReadPixels, glFenceSync, glClientWaitSync, glDeleteSync, glGetIntegerv. Returns 1 when all are there */
int ps2xReadback10100Gl(void *genBuffers, void *bindBuffer, void *bufferData, void *getBufferSubData, void *readPixels,
                        void *fenceSync, void *clientWaitSync, void *deleteSync, void *getIntegerv);
/* reads 1 x 1 RGBA8 pixels at (x[i], y[i]) of the framebuffer bound for reading now, into a free slot; tag goes back
   with the result. Returns 0 when every slot is still waiting for the GPU (that frame isn't sampled) */
int ps2xReadback10100Send(const int *x, const int *y, int count, double tag);
/* the oldest finished read, if the GPU is done with it: its pixels (RGBA, count x 4 bytes) and tag. Returns the pixel
   count, or 0 when nothing is ready yet. Never waits */
int ps2xReadback10100Take(unsigned char *rgba, int maxCount, double *tag);
#ifdef __cplusplus
}
#endif
#endif
