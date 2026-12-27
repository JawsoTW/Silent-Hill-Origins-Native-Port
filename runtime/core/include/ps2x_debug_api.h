/* ps2x_debug_api.h (sho-origins-native port 6400): the C interface between sho.exe and its optional debug tools,
 * debug\sho_debug.dll (Linux: debug/libsho_debug.so). 12-03: "Can we make the debuggers work through separate
 * dlls so we can easily remove them for release?" The game runs the same without the DLL; with it, the test and
 * debug tools (F9 captures, F11 bursts, the F2-F8 librw / game layer keys, fast-forward, the F1 menu, replays, god
 * mode, traces, reports, the diagnostic logs) work as before.
 *
 * Plain C, no C++ types across the line: the exe and the DLL each link their own C++ runtime statically.
 *   1. sho.exe loads <exe folder>\debug\sho_debug.dll by its full path (never the DLL search path) and calls its one
 *      export, ShoDebugInit(&host). host = what the exe offers (Ps2xDebugHost, below).
 *   2. ShoDebugInit returns the DLL's own table (Ps2xDebugTools) or NULL. A version that is not
 *      PS2X_DEBUG_API_VERSION on either side: one log line, and the game runs without tools.
 * The DLL imports nothing from sho.exe: everything goes through the host table.
 * Keys are raylib key numbers (F1 = 290 ... F12 = 301, Insert = 260, ` = 96).
 * Add fields only at the end of a table and raise PS2X_DEBUG_API_VERSION when a field's meaning changes. */
#ifndef PS2X_DEBUG_API_H
#define PS2X_DEBUG_API_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PS2X_DEBUG_API_VERSION 1u

enum
{
    PS2X_DEBUG_KEY_GRAVE = 96,
    PS2X_DEBUG_KEY_INSERT = 260,
    PS2X_DEBUG_KEY_F1 = 290,
    PS2X_DEBUG_KEY_F2 = 291,
    PS2X_DEBUG_KEY_F3 = 292,
    PS2X_DEBUG_KEY_F4 = 293,
    PS2X_DEBUG_KEY_F5 = 294,
    PS2X_DEBUG_KEY_F6 = 295,
    PS2X_DEBUG_KEY_F7 = 296,
    PS2X_DEBUG_KEY_F8 = 297,
    PS2X_DEBUG_KEY_F9 = 298,
    PS2X_DEBUG_KEY_F10 = 299,
    PS2X_DEBUG_KEY_F11 = 300,
    PS2X_DEBUG_KEY_F12 = 301
};

/* port 12800 (the in-game debugger): a 2D vertex for the debugger's own drawing, in window pixels */
typedef struct Ps2xUiVertex
{
    float x, y, u, v;
    uint8_t r, g, b, a;
} Ps2xUiVertex;

/* port 12800: what the frame recorder (port 12600) kept, read live by the debugger */
typedef struct Ps2xDbgFrame
{
    uint64_t index;
    double t, ms; /* when it started (ms since the recorder started), how long it took */
    char room[40];
    uint32_t draws, clears, blits, texNew, texUploads, progs, reads, tris;
    uint64_t texBytes, readBytes;
    double progMs;
} Ps2xDbgFrame;
typedef struct Ps2xDbgDraw
{
    uint32_t target, prog, mode, count, tex0, tex1; /* prog / tex0 / tex1: a hash of the program's / texture's contents */
    uint16_t w0, h0;
    uint8_t blend, depthTest, depthWrite, cull, colorMask, skipped;
    int32_t src, dst, depthFunc, vpW, vpH;
} Ps2xDbgDraw;
typedef struct Ps2xDbgEvent
{
    uint64_t frame;
    int kind; /* 1 file opened, 2 sound cue asked for, 3 big disc read, 4 note */
    char text[72];
    uint64_t a, b;
} Ps2xDbgEvent;

/* what sho.exe gives the DLL. Pointers to memory may be NULL until the game has started (onStart). */
typedef struct Ps2xDebugHost
{
    uint32_t version;   /* PS2X_DEBUG_API_VERSION */
    uint32_t size;      /* sizeof(Ps2xDebugHost) as the exe was built */
    /* one line to logs\sho_run.log (a newline is added when missing) */
    void (*log)(const char *line);
    /* the exe's folder (or PS2X_HOME) and its logs folder, each ending with a separator, UTF-8 */
    const char *(*userDir)(void);
    const char *(*logsDir)(void);
    /* write a whole file into the logs folder (name relative to it); 1 = written */
    int (*writeLogFile)(const char *name, const void *data, size_t size);
    /* the environment as the exe sees it (sho.exe sets some defaults at start) */
    const char *(*getenv)(const char *name);
    /* the game's memory: EE RAM (32 MB + the game heap at 0x02000000 up, port 9713), IOP RAM (2 MB; NULL: not reachable yet), GS memory (4 MB) */
    uint8_t *(*eeRam)(uint32_t *size);
    uint8_t *(*iopRam)(uint32_t *size);
    uint8_t *(*gsMemory)(uint32_t *size);
    /* EE memory by guest address (main RAM or the game heap in the window, port 9714); 1 = done */
    int (*readGuest)(uint32_t address, void *out, uint32_t size);
    int (*writeGuest)(uint32_t address, const void *data, uint32_t size);
    /* window frames shown so far, the PS2 vsync count */
    uint64_t (*frameNumber)(void);
    uint64_t (*vsyncCount)(void);
    /* the room the game is in ("" when not known), and a game function's name for an address ("" when none) */
    const char *(*currentRoom)(void);
    const char *(*guestName)(uint32_t pc, char *out, uint32_t outSize);
    /* the SPU2's stereo output, each sample as it leaves the chip (NULL: stop) */
    void (*setSoundTap)(void (*tap)(int16_t left, int16_t right));
    /* 1 while a key is held / went down since the last frame (raylib key numbers) */
    int (*keyDown)(int key);
    int (*keyPressed)(int key);

    /* ---- port 12800: the in-game debugger (any entry may be NULL: that part isn't there) ---- */
    /* its drawing, only inside onOverlay (the window's thread): a texture from RGBA8 pixels (0: failed), and
     * triangles (count a multiple of 3) in window pixels with that texture (0: plain colour), blended over the picture */
    uint32_t (*uiTexture)(const void *rgba, int w, int h);
    void (*uiTriangles)(const Ps2xUiVertex *v, int count, uint32_t texture);
    void (*screenSize)(int *w, int *h);
    /* input: the mouse (buttons: bit 0 left, 1 right, 2 middle held), the next key pressed this frame (0: none; raylib
     * numbers, letters as upper case), the first controller's buttons and sticks (raylib numbers) */
    void (*mouse)(float *x, float *y, int *buttons, float *wheel);
    int (*nextKey)(void);
    int (*padDown)(int button);
    float (*padAxis)(int axis);
    /* the game frozen at its next vsync / let through n vsyncs / paced at speed x (0.1 .. 4) */
    void (*setHold)(int hold);
    int (*held)(void);
    void (*addSteps)(int vsyncs);
    void (*setSpeed)(double speed);
    /* the game's sound silenced and stopped where it is; the controller kept from the game */
    void (*soundHold)(int hold);
    void (*eatInput)(int eat);
    /* game calls handed to onGuestCall: a game function's address on / off, all off; the last 64 calls (newest first) */
    void (*wantCall)(uint32_t pc, int on);
    void (*wantNone)(void);
    void (*setTrail)(int on);
    int (*getTrail)(uint32_t *targets, uint32_t *sources, int max);
    /* the window as it is now saved as a .png (onOverlay only, before the debugger draws); 1 = saved */
    int (*saveScreenshot)(const char *path);
    /* the frame recorder (port 12600), turned on in memory if it is off; frames ago (0: this one), the draws of the
     * last 3 frames one by one, the newest events, a draw number left out of every frame (or back in, or all in) */
    void (*recKeep)(void);
    int (*recFrame)(int back, Ps2xDbgFrame *out);
    int (*recDraws)(int back, Ps2xDbgDraw *out, int max, uint32_t *total);
    int (*recEvents)(Ps2xDbgEvent *out, int max);
    void (*recSkipDraw)(uint32_t index, int on);
    void (*recSkipNone)(void);
    void (*recRequest)(const char *why);
    /* port 12603's bug spots: Travis put back at the spot in a file (once the camera is in its room) / the spot now
     * saved to a file */
    void (*spotLoad)(const char *path);
    void (*spotSave)(const char *path);
} Ps2xDebugHost;

/* what the DLL gives back. Any entry may be NULL (that tool is not there). */
typedef struct Ps2xDebugTools
{
    uint32_t version;   /* PS2X_DEBUG_API_VERSION */
    uint32_t size;      /* sizeof(Ps2xDebugTools) as the DLL was built */
    const char *name;   /* "sho_debug <build date>" for the log */
    /* the game is about to run (memory pointers are set) / a window frame / a debug key went down / the game closes */
    void (*onStart)(void);
    void (*onFrame)(uint64_t frame);
    void (*onKey)(int key);
    void (*onShutdown)(void);
    /* port 6402 replays (record / play the controller, RAM hashes, sound): once at start; every scePadRead with the
     * 32 bytes the game gets (play mode puts the recorded ones there); the window picture due now (1 + its file
     * name in out) or 0 */
    void (*replayInstall)(void);
    void (*replayOnPadRead)(uint8_t *rdram, uint8_t *data, int port, int slot);
    int (*replayTakeShot)(char *out, uint32_t outSize);
    void (*replayOnFrame)(void);
    /* port 6403 test god mode (PS2X_GOD=1): 1 when it is on; then each call of the player's message handler
     * 0x12E2A0 / Burn 0x1268F8 with a0 */
    int (*godEnabled)(void);
    void (*godOnCall)(uint8_t *rdram, uint32_t targetPc, uint32_t a0);
    /* port 6401 F9 capture: write the finished capture (sho_capture_NN.bin, recorded up to vsync) into logs, with its
     * [capture] line; 1 = written */
    int (*captureWrite)(const char *name, const void *data, size_t size, uint64_t vsync);
    /* port 12800 the in-game debugger: each window frame after the game's picture, before it is shown (the window's
     * thread: the debugger reads its keys and draws here); a game call asked for with wantCall (the game thread, at the
     * call: a0..a3, t0..t3 and f12; the game waits while it runs) */
    void (*onOverlay)(void);
    void (*onGuestCall)(uint32_t target, uint32_t source, const uint32_t args[8], float f12);
} Ps2xDebugTools;

/* the DLL's one export */
typedef const Ps2xDebugTools *(*Ps2xShoDebugInitFn)(const Ps2xDebugHost *host);
#define PS2X_DEBUG_INIT_NAME "ShoDebugInit"

#ifdef __cplusplus
}
#endif

#endif /* PS2X_DEBUG_API_H */
