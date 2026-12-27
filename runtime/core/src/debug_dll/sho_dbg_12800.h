/* port 12800 (12-24: "We really do need an advanced debugger for our engine"): THE IN-GAME DEBUGGER, inside the
 * debug tools DLL only (debug\sho_debug.dll; a release build has none of it). F1 (a controller: Back + L3) opens it
 * over the game: pause, step and slow the game, and the panels (objects, Travis, world markers, watch list, story
 * switches, animations, sound, renderer draws, bug button, function breakpoints). Plain C. Everything reaches the game
 * through sho.exe's host table (ps2x_debug_api.h); every address and field the panels show comes from the game's own
 * code as the game map lists it (game-map/FINDINGS.md), never guessed.
 *
 * This header is what the debugger's files share. A panel is a set of callbacks the core calls:
 *   draw   inside the debugger's window when its tab is picked (the window's thread)
 *   frame  every window frame, open or not (the window's thread)
 *   world  every window frame while the world markers are on: draw into the full-screen canvas
 *   call   a game call the panel asked for with dbgWantCall (the game thread; keep it short, lock what you share)
 *   start  once, when the game starts */
#ifndef SHO_DBG_12800_H
#define SHO_DBG_12800_H
#include "ps2x_debug_api.h"
#include "sho_dbg_nk.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

extern const Ps2xDebugHost *g_dbgHost12800;

typedef struct DbgPanel12800
{
    const char *name;
    void (*draw)(struct nk_context *ctx);
    void (*frame)(void);
    void (*world)(struct nk_command_buffer *canvas, struct nk_rect screen);
    void (*call)(uint32_t target, uint32_t source, const uint32_t args[8], float f12);
    void (*start)(void);
} DbgPanel12800;

/* a panel adds itself (sho_dbg_panels_12800.c calls each panel's install) */
void dbgRegister12800(const DbgPanel12800 *p);
void dbgInstallPanels12800(void);

/* one line to sho_run.log ("[debugger] ..." is added) */
void dbgLog12800(const char *fmt, ...);
/* game memory (guest addresses): 1 = read / written */
int dbgRead12800(uint32_t addr, void *out, uint32_t n);
int dbgWrite12800(uint32_t addr, const void *in, uint32_t n);
uint32_t dbgU32(uint32_t addr);   /* 0 when it can't be read */
float dbgF32(uint32_t addr);      /* 0 when it can't be read or isn't a number */
int dbgPtrOk12800(uint32_t addr); /* in game memory (main RAM or the game heap window) */
/* a game function's name for an address ("" when none) */
const char *dbgName12800(uint32_t pc, char *out, uint32_t max);

/* game calls asked for: on / off by function address (the panel's call() gets them) */
void dbgWantCall12800(uint32_t pc, int on);

/* the shared lock between the game thread (call) and the window thread (draw / frame) */
void dbgLock12800(void);
void dbgUnlock12800(void);

/* the debugger's state, for the panels */
int dbgIsOpen12800(void);
int dbgIsPaused12800(void);
void dbgPause12800(int pause);
void dbgStep12800(int vsyncs);
uint64_t dbgWindowFrame12800(void);
/* the main camera's view of a world point (RenderWare's main camera *0x6F89DC, as port 0260 projects the fog
 * sprites): 1 and the window pixel when it is in front of the camera */
int dbgProject12800(const float pos[3], float *sx, float *sy);
/* the debugger's letters, for drawing text into a canvas (NULL before the first open) */
const struct nk_user_font *dbgFont12800(void);
/* a folder inside logs (made when missing), ending in a slash: logs/debugger/ */
const char *dbgFolder12800(void);

/* port 12808: open the debugger on the tab with that name (the window thread); 1 once the game is closing */
void dbgShowTab12800(const char *name);
int dbgClosing12800(void);

/* panels other panels use (NULL / 0 when that panel isn't built) */
uint32_t dbgPlayer12801(void);                       /* 12801: Travis (the player object), 0 = not seen yet */
const char *dbgClassOf12801(uint32_t obj);            /* 12801: an object's class name, "" when not known */
void dbgWatchAdd12803(uint32_t addr, int type, const char *label); /* 12803: type 0 word, 1 float, 2 byte, 3 vector
                                                                     (does nothing until the watch panel is there) */
void dbgSetWatchAdd12800(void (*add)(uint32_t addr, int type, const char *label)); /* (the watch panel gives it) */

#ifdef __cplusplus
}
#endif
#endif
