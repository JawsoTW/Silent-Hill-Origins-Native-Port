/* port 10106 (12-19, "all 3": the burning-house arrival's fire, smoke and ash): the see-through list's joined
   draws (8138/8147/8149/8150) copied every member's corners into one list again on EVERY window picture (~400-800 a
   second), and port 6009 then summed that whole list again to see whether it changed, though the fire's meshes only
   change when the game draws a new frame (30 a second) or a room loads. Now each joined draw remembers what it was
   made from (each member's mesh, its corner list and its pose number, a baked-in matrix, the scene's number); when
   the next picture asks for the same, the list made before is drawn again as it is (no copy, no sum). Same corners,
   same order, same draw: the same picture. Plain C (the remembered lists). PS2X_10106_OFF=1: made again every picture */
#ifndef PS2X_JOINKEEP_10106_H
#define PS2X_JOINKEEP_10106_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* 1 unless PS2X_10106_OFF=1 (one log line the first time) */
int ps2xJoinKeep10106On(void);
/* slot: the joined draw's place in this picture's list; keys: what it is made from. Returns 1 when slot held exactly
   these keys last time (*token: the number its corners were made under, for 6009's check); otherwise remembers them,
   gives a new *token and returns 0 (the caller makes the list again) */
int ps2xJoinKeep10106Check(size_t slot, const uint64_t *keys, size_t count, uint64_t *token);
/* the slot can't be remembered this time (a member with no pose number) */
void ps2xJoinKeep10106Forget(size_t slot);
/* every 30 s a line: joined draws reused / made again */
void ps2xJoinKeep10106Log(long long nowMs);
#ifdef __cplusplus
}
#endif
#endif
