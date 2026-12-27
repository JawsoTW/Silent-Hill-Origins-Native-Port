/* port 11794 (12-24, the graphics list: "FOV slider", cutscenes keep their framing): FIELD OF VIEW in PC
   SETTINGS > Graphics: GAME (the game's own view, the default), 105%, 110%, 115%, 120%, 125%, 130% (how much wider and
   taller the view is than the game's; the shape stays the window's). Never locked, never set by GRAPHICS MODE.
   Gameplay only: while an in-game cutscene's camera runs (0x183F20, as sho patch 0256 reads it), in menus and over
   menu backdrops, the game's own framing is kept. Done where sho patch 0069 fits the main camera's view window to the
   window's shape (RwCamera +0x68 / +0x6C, its clip planes rebuilt), so the game itself culls for the wider view: on
   every renderer, nothing pops in at the edges. PS2X_11794_OFF=1: the game's view always (the line still shows).
   Log lines "[aspect] port 11794:". */
#ifndef PS2X_FOV_11794_H
#define PS2X_FOV_11794_H

#ifdef __cplusplus
extern "C" {
#endif

enum { kFov11794Count = 7 };
int ps2xFov11794Level(void); /* 0 GAME .. 6 130% */
void ps2xFov11794SetLevel(int level);
int ps2xFov11794Parse(const char *text); /* "100".."130" (the nearest step), "game" */
const char *ps2xFov11794IniName(int level);
const char *ps2xFov11794MenuName(int level);
int ps2xFov11794Available(void);
/* the view's factor now: 1 + 0.05 x level (1 with the off switch) */
float ps2xFov11794Scale(void);

#ifdef __cplusplus
}
#endif

#endif
