/* port 10102 (12-18: the burning-house arrival cutscene's wide shot -- the whole house with its fire, smoke and
   falling ash -- runs ~400 window fps against ~750 elsewhere; "it needs to be relative to the rest of the game"):
   LOG ONLY. Port 8155 showed the alpha pass (the fire, smoke and ash, drawn after everything solid) costing ~0.55 ms of
   CPU a picture there, but not which part of it. This splits each alpha-pass call into its parts -- going through the
   models (making the see-through list), sorting it, joining neighbours into one draw (8138/8147/8149/8150), and the
   draws themselves -- counts what is in the list, and why a join stopped, so the fix goes where the time really is.
   Every 5 s while the alpha pass runs: "[librw draw] port 10102: ...". Plain C. PS2X_10102_OFF=1: no lines */
#ifndef PS2X_ALPHASPLIT_10102_H
#define PS2X_ALPHASPLIT_10102_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
enum
{
    kAlpha10102Models = 0, /* the model loop: making the see-through list */
    kAlpha10102Sort,       /* sorting it (farthest first, then the game's alpha-pass order) */
    kAlpha10102Join,       /* finding neighbours that can join + copying their corners into one list */
    kAlpha10102Draw,       /* the draws (state, uniforms, vertex upload, the GL call) */
    kAlpha10102Parts
};
enum
{
    kAlpha10102Entries = 0, /* see-through list entries */
    kAlpha10102Fx,          /* of them fx_* (fire, smoke, sparks, ash) */
    kAlpha10102Posed,       /* of them posed / morphed (their own corners each picture) */
    kAlpha10102Draws,       /* draws made from the list */
    kAlpha10102Joined,      /* entries that went into the draw before them */
    kAlpha10102Verts,       /* corners copied into joined lists */
    kAlpha10102StopCap,     /* join stopped: the run cap (16; 8 on DIRECTX 9) */
    kAlpha10102StopState,   /* join stopped: next one drawn differently (blend, cull, values) */
    kAlpha10102StopLayer,   /* join stopped: next one's texture not in the same array */
    kAlpha10102StopTex,     /* join stopped: next one has another texture and no array */
    kAlpha10102Alone,       /* entry that can't join anything (depth-only half, corners not ready, second texture) */
    kAlpha10102Counts
};
/* 1 unless PS2X_10102_OFF=1 */
int ps2xAlpha10102On(void);
void ps2xAlpha10102Time(int part, int64_t ns);
void ps2xAlpha10102Count(int what, uint32_t n);
/* one alpha-pass call done (nowNs: a steady clock in ns); logs every 5 s */
void ps2xAlpha10102Done(int64_t nowNs);
#ifdef __cplusplus
}
#endif
#endif
