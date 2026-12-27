/* port 12905 (12-24: "Also start on per draw CPU work and instancing"; measure first, log only): where the
   window thread's CPU time goes inside one mesh draw (drawList), so the per-draw work is cut by numbers, not guesses.
   For a tenth of a second every 2 s (a different tenth from 12902's occlusion test, so its queries are not counted),
   each mesh draw is timed in parts: set-up (texture, state, early program), vertices (kept list lookup or fill),
   buffer + matrix (the kept buffer or the stream ring), values (the lit program's values, skinning, palette, joined
   runs), draw call (librw's draw: its own values and the GL / base draw), after (put-backs) and the rest.
   It also counts:
   - values: how many of the lit program's per-draw values were the same as that program's last draw (calls a cache
     would leave out);
   - instancing: how many draws drew a still mesh (same vertices) that was already drawn earlier in the same picture,
     and how many of those with the same texture too (what one instanced draw could take).
   Every 30 s: "[librw draw] port 12905" line. Plain C. Changes nothing drawn. PS2X_12905_OFF=1: off. */
#ifndef PS2X_DRAWSPLIT_12905_H
#define PS2X_DRAWSPLIT_12905_H
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif

enum
{
    PS2X_SPLIT12905_SETUP = 0,
    PS2X_SPLIT12905_VERTS,
    PS2X_SPLIT12905_BUFFER,
    PS2X_SPLIT12905_VALUES,
    PS2X_SPLIT12905_DRAW,
    PS2X_SPLIT12905_AFTER,
    PS2X_SPLIT12905_REST,
    PS2X_SPLIT12905_PARTS
};

/* a scene pass (a picture) starts: the instancing list is cleared */
void ps2xSplit12905Picture(long long nowMs);
/* a mesh draw starts; 1 = it is measured (then Mark / End must follow), 0 = not */
int ps2xSplit12905Begin(long long nowMs);
/* the time since the last mark (or Begin) goes to this part */
void ps2xSplit12905Mark(int part);
/* the measured draw ends (the rest goes to PS2X_SPLIT12905_REST). mesh / tex: who it was (mesh NULL: posed, never an
   instancing candidate); pass: 1 = the light picture's draw (its own list, so the scene's draw of the same mesh is not
   counted as a repeat); world: 1 = drawn with its own matrix; room: the room's name, or NULL */
void ps2xSplit12905End(int lit, unsigned long tris, const void *mesh, int pass, const void *tex, int world, const char *room);
/* the lit program's values for this draw: total calls, how many the same as that program's last draw */
void ps2xSplit12905Values(int total, int same);

#ifdef __cplusplus
}
#endif
#endif
