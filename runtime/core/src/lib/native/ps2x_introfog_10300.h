/* port 10300 (12-18: "can you make the fog in the intro work like the fog in the lit streets? it is missing
   noticeable fog there, I can only see the background fog"): the intro road's drifting fog sheets made like the
   town's. Both places have the same fog object (CFogConfig 0x15F178, drawn by DrawAll_160468 -> DrawBillboards_15FA68,
   one round fx_fog_alpha sprite per point), but the PS2 disc gives the intro road a thin one and paints its sheets in
   the room's fog colour, which there is 0x1F1F1F (near black). From the disc (zone files in SH.ARC, every CFogConfig):
     introroad: 500 sheets in a 30 x 30 m box 5.5 m high, alpha 20, size 1.0   (sheets coloured 0x1F1F1F)
     to_ca / to_ce / to_ho / to_mo / to_sa / to_th / to_steps: 1500 sheets in 26 x 26 x 3 m, alpha 25, size 0.75
                                                                                (sheets coloured 0xC8C8C8)
   so the town has about 7 times as many sheets per cubic metre, a little stronger, in a light grey that shows, and the
   intro's are near-black sheets on a night picture: only the distance fog shows. This is the same on a real PS2 (no
   older patch of ours ever changed it); it is an enhancement, on by default, as asked.
   Now, in the intro road only (zone name "introroad", CZone +0x98): its PS2 fog object takes the town's numbers (count,
   box, height band, alpha, size; its own drift, rise and the second, torch-lit set stay as they are) and its sheets
   are drawn in a light grey (default 0x808080) instead of the room's near-black fog colour. The level's own distance
   fog (the background fog) is not touched. The box is rebuilt the game's own way: the old point array is handed back
   (OperatorDeleteArray 0x202350, as ReadRecords_15F2E0 does) and ScatterPoints_15F4E0 scatters the new count on the
   next update. Only the PS2 disc's intro values are changed (500 / 15 m): with EFFECTS = PSP (port 0154's PSP values,
   2000 sheets) only the colour is. Other rooms: untouched. Plain C; the hooks are in ps2_runtime.cpp.
   PS2X_10300_OFF=1: as the disc. PS2X_10300_COLOUR=RRGGBB: another sheet colour (e.g. 1F1F1F = the disc's). */
#ifndef PS2X_INTROFOG_10300_H
#define PS2X_INTROFOG_10300_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* 1 unless PS2X_10300_OFF=1 (one log line the first time) */
int ps2xIntroFog10300On(void);
/* RenderSceneWithReflection_1792E8's room (its a0) before it draws: remembers whether it is the intro road */
void ps2xIntroFog10300Room(const uint8_t *rdram, uint32_t zone);
/* DrawAll_160468 is about to draw the fog objects (list 0x338644) with the colour *r *g *b. In the intro road: gives
   the intro's fog object the town's numbers once and the sheets their colour. Returns a point array the caller must
   hand back to the game (OperatorDeleteArray 0x202350), or 0 */
uint32_t ps2xIntroFog10300Draw(uint8_t *rdram, uint32_t *r, uint32_t *g, uint32_t *b);
#ifdef __cplusplus
}
#endif
#endif
