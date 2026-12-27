/* port 12600 (12-24: "Do them all", the bug-finding tools): THE FRAME RECORDER. One switchable recorder instead of
 * a new log patch for every question: it keeps, in memory, what each of the last 300 window frames drew (every draw
 * through the shared renderer base, so OPENGL, DIRECTX 9 and VULKAN alike), what it loaded (files opened, disc reads,
 * new textures, programs linked and how long they took) and which sounds the game asked for, and writes it all to
 * logs\rec12600_NN_<why>.txt when something worth a look happens: a frame slower than 100 ms (PS2X_12600_SLOW_MS), an
 * automatic test's "record" step, and the game's end. The last 3 frames' draws are listed one by one in each file.
 *
 * On: sho_pc.ini recorder=1, or PS2X_12600_ON=1 (automatic test runs set it). Needs the debug tools
 * (debug\sho_debug.dll): without them it stays off, so a release build never records. Off (the default): nothing is
 * wrapped and nothing is kept.
 *
 * port 12602 (the renderer split check): "drawcheck" (an automatic test step) arms the next frame: after each draw of
 * that frame the target it drew into is read back and the pixels the draw changed are counted, so two renderers' lists
 * of the same spot show the one draw that left nothing (or something else) on one of them. Written to the file asked
 * for (<spot>_draws.txt beside the spot's picture); sho_autotest drawdiff compares two of them.
 *
 * Plain C. The draws and the frame ends come on the window's thread; files, disc reads and sounds from any thread. */
#ifndef PS2X_REC_12600_H
#define PS2X_REC_12600_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct PxrBackend;

enum
{
    PS2X_REC_OPEN = 1, /* a file the game opened (text: its disc path) */
    PS2X_REC_SOUND,    /* a sound cue the game asked for by name (text: the cue) */
    PS2X_REC_READ,     /* a big disc read (a: offset, b: bytes); small ones are only counted */
    PS2X_REC_NOTE      /* a line of its own (text) */
};

/* asked once at start (sho_pc.ini recorder=, the debug tools there or not); PS2X_12600_ON=1 also turns it on */
void ps2xRecSetup12600(int iniOn, int debugTools, const char *logsDir);
int ps2xRecOn12600(void);
/* ps2x_render.c's pxrUse: the backend the calls go to, wrapped by the recorder when it is on */
const struct PxrBackend *ps2xRecWrap12600(const struct PxrBackend *b);
/* anything that happened (any thread) */
void ps2xRecEvent12600(int kind, const char *text, uint64_t a, uint64_t b);
/* a disc read (any thread): counted per frame, a big one listed */
void ps2xRecRead12600(uint64_t offset, uint64_t bytes);
/* the window's frame has ended (window thread): room "" when not known */
void ps2xRecFrame12600(const char *room);
/* asked from any thread (the test script): written at the next frame's end. why: a word for the file's name */
void ps2xRecRequest12600(const char *why);
/* port 12602: the next frame's draws checked one by one into path (any thread) */
void ps2xRecDrawCheck12600(const char *path);
/* port 12609: the draw check frame is being drawn now (window thread); a line (the camera) for its file */
int ps2xRecChecking12609(void);
void ps2xRecCheckNote12609(const char *text);
/* the game ends: the last frames written (once) */
void ps2xRecShutdown12600(void);

/* port 12800 (the in-game debugger, debug\sho_debug.dll): the recorder read live. Keep mode: turned on by the debugger
 * (window thread; the caller then wraps the renderer again with pxrUse(pxr())), it keeps the frames in memory and
 * writes no file of its own (no slow-frame or end files; a "record" request still writes one) */
void ps2xRecKeep12800(const char *logsDir);
typedef struct Ps2xRecFrameInfo12800
{
    uint64_t index;
    double t, ms;
    char room[40];
    uint32_t draws, clears, blits, texNew, texUploads, progs, reads, tris;
    uint64_t texBytes, readBytes;
    double progMs;
} Ps2xRecFrameInfo12800;
typedef struct Ps2xRecDrawInfo12800
{
    uint32_t target, prog, mode, count, tex0, tex1;
    uint16_t w0, h0;
    uint8_t blend, depthTest, depthWrite, cull, colorMask, skipped;
    int32_t src, dst, depthFunc, vpW, vpH;
} Ps2xRecDrawInfo12800;
typedef struct Ps2xRecEventInfo12800
{
    uint64_t frame;
    int kind;
    char text[72];
    uint64_t a, b;
} Ps2xRecEventInfo12800;
/* (window thread) the frame `back` frames ago (0: the one being drawn; up to 299); 1: there is one */
int ps2xRecFrameGet12800(int back, Ps2xRecFrameInfo12800 *out);
/* (window thread) the draws of the frame `back` ago, one by one (back 0..2: the frames kept one by one); returns how
 * many were copied, *total: how many it drew (more than were kept when over 4096) */
int ps2xRecDrawsGet12800(int back, Ps2xRecDrawInfo12800 *out, int max, uint32_t *total);
/* (any thread) the newest events first (files, sounds, big reads, notes) */
int ps2xRecEventsGet12800(Ps2xRecEventInfo12800 *out, int max);
/* (window thread) the draw with this number in each frame (0 = the frame's first) left out, or back in; none: all in */
void ps2xRecSkipDraw12800(uint32_t index, int on);
void ps2xRecSkipNone12800(void);

#ifdef __cplusplus
}
#endif
#endif
