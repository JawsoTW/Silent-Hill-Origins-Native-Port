/* port 10108 (12-19, the mirror rooms: "It should be 1 room with a window in the middle pretty much"; "it would
   work better for all mirrors after that"). A mirror in this game is a hole in the wall with see-through glass, and
   behind it the level holds a mirrored copy of the room (the reflection's walls, floor and props are real geometry:
   twice the room). librw drew all of that copy every picture, also where the real wall in front of it hides it, and
   the light picture (torch rooms) drew it in each of its parts too. Now the copy is treated as the rest of the room
   seen through a window: what of it can't show through the glass is not drawn, and what can is drawn after the real
   side (so the depth test throws away its hidden pixels before they are shaded).

   Found from the level itself, once per level, so it works for every mirror in the game: a see-through, flat mesh (the
   glass) whose plane has many pairs of meshes on its two sides that are each other's mirror image (same texture, same
   number of corners, middles mirrored across it). Only those mirrored pairs are ever left out (never anything else
   past the plane, e.g. a real hallway seen through a door), only when wholly on the far side of the glass from the
   camera, and only when their box on the screen misses the glass's box on the screen (a box partly behind the camera:
   kept). The game's reflection models (a mirrored copy of a model drawn unmirrored too) are treated the same way. No
   glass found in a level: nothing changes. Plain C. PS2X_10108_OFF=1: everything drawn as before */
#ifndef PS2X_MIRROR_10108_H
#define PS2X_MIRROR_10108_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    uint64_t key;      /* the texture name's hash (meshes with other textures are never twins) */
    uint32_t verts;    /* corners */
    const float *pos;  /* x, y, z per corner */
    int glass;         /* a see-through mesh of the level (could be a mirror's glass) */
} Ps2xMirrorMeshIn10108;

/* 1 unless PS2X_10108_OFF=1 (one log line the first time) */
int ps2xMirror10108On(void);
/* a string's hash for key (FNV-1a) */
uint64_t ps2xMirror10108Hash(const char *s, size_t n);

/* the set for a level: slots 0-6 the drawn levels (librw's own loop, by their place in the scene's list), slot 7 the
   light picture's dark copy. Returns 1
   when the level `world` was already looked at (nothing to do), else 0: the caller then calls Build with its meshes */
int ps2xMirror10108Known(int slot, uint64_t world);
/* looks for a mirror in the level (once per level: kept until another `world` comes); 1 = one was found */
int ps2xMirror10108Build(int slot, uint64_t world, const Ps2xMirrorMeshIn10108 *in, size_t count);
/* the picture's camera: clip = world -> clip space, column by column (OpenGL's order), cam = the camera's place */
void ps2xMirror10108View(int slot, const float clip[16], const float cam[3]);
/* the level's mesh `i` (its place in Build's list) this picture: 0 draw it as before, 1 leave it out (can't be seen
   through the glass), 2 draw it after the real side */
int ps2xMirror10108Mesh(int slot, size_t i);
/* a reflection model's box in the world (min x y z, max x y z): 1 = leave it out (wholly through the glass and its
   box misses the glass on the screen), 0 = draw it */
int ps2xMirror10108Box(int slot, const float box[6]);
/* the same for every drawn level's slot (0-6): 1 = leave it out */
int ps2xMirror10108BoxAny(const float box[6]);
/* every 30 s a line per slot: what was found, what was left out */
void ps2xMirror10108Log(long long nowMs);

#ifdef __cplusplus
}
#endif
#endif
