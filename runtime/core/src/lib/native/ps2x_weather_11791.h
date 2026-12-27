/* port 11791 (12-24: "can you add the 'snow'(it's really ash) like silent hill 1 as well in the town as an
   option as well. And an option for rain(bloody red rain) in the otherworld town as well."): two PC SETTINGS >
   Graphics options, each on its own and off by default (never locked, never set by GRAPHICS MODE):
     FALLING ASH  OFF / LOW / HIGH   grey ash flakes drift down in the fog town's streets (the TO_ rooms the game
                                     calls outdoors, zone kind 3, as 6700 reads it; not the Otherworld street)
     BLOOD RAIN   OFF / LOW / HIGH   dark red rain falls in the Otherworld town (to_darkstreet)
   Our own flakes and drops, drawn by the shader (no files, nothing from the game or another game). Real 3D: the
   flakes sit in the world on a fixed grid that falls on a slow wind, are hidden behind walls and people (the
   distance picture), fade into the game's own fog, catch the flashlight, and are left out under a roof the camera
   can see (a downward-facing surface straight above them). The budget: each pixel looks at most at 12 (LOW) or
   2 x 16 (HIGH) cells of the grid, nearest first, never past the fog's end or 40 m.
   One pass of port 11710's scene effects base after the fog volume (11790): plain GLSL 330 for OPENGL, VULKAN and
   DIRECTX 9. Off on PS Vita / 3DS. PS2X_11791_OFF=1: neither (the lines still show). Log lines "[librw] port 11791:". */
#ifndef PS2X_WEATHER_11791_H
#define PS2X_WEATHER_11791_H

#ifdef __cplusplus
extern "C" {
#endif

enum { kWeather11791None = 0, kWeather11791Ash = 1, kWeather11791Rain = 2, kWeather11791Sprinkle = 3 }; /* port 13407: 3 = the intro road's light grey rain */
/* FALLING ASH (ini falling_ash=off|low|high) */
int ps2xAsh11791Level(void);
void ps2xAsh11791SetLevel(int level);
int ps2xAsh11791Parse(const char *text);
const char *ps2xAsh11791IniName(int level);
const char *ps2xAsh11791MenuName(int level);
/* BLOOD RAIN (ini blood_rain=off|low|high) */
int ps2xRain11791Level(void);
void ps2xRain11791SetLevel(int level);
int ps2xRain11791Parse(const char *text);
const char *ps2xRain11791IniName(int level);
const char *ps2xRain11791MenuName(int level);

int ps2xWeather11791Available(void);
/* which weather a room has: room = the room's name as the game's files call it, lower case (to_ca); outdoor = 1
   when the game calls the room outdoors (its zone's kind 3). kWeather11791None / Ash / Rain */
int ps2xWeather11791ForRoom(const char *room, int outdoor);
/* 1 = the weather pass may run this frame (either option on) */
int ps2xWeather11791Wanted(void);
/* the pass (inside port 11710's ps2xSfx11710Run, after the fog volume). 1 = it drew */
int ps2xWeather11791Pass(void);
/* port 12315: the game's logic paused (the pause / inventory screen: StepFrame_1D6C08's set 0x1D6B40) or running
   (0x1D6A78); the weather's clock holds while paused. Travis for this frame: his place, his right and forward axes
   (right x y z, forward x y z, from his matrix), his box in the world; on = 0: not in the picture */
void ps2xWeather12315SetPaused(int paused);
/* port 13402: RAIN STYLE: 0 PSP (the game's own unused rain), 1 ENHANCED (the default). PS2X_13402_OFF=1: unavailable */
int ps2xRainStyle13402Available(void);
int ps2xRainStyle13402Level(void);
void ps2xRainStyle13402SetLevel(int level);
int ps2xRainStyle13402Parse(const char *text);
const char *ps2xRainStyle13402IniName(int level);
const char *ps2xRainStyle13402MenuName(int level);
/* port 13409: RAIN COLOUR in the Otherworld town: 0 BLOOD (the default), 1 NORMAL (grey), 2 KILLS (grey turning to
   blood with the kill count: 0 kills grey, 100 or more all red). PS2X_13409_OFF=1: unavailable (BLOOD) */
int ps2xRainColour13409Available(void);
int ps2xRainColour13409Level(void);
void ps2xRainColour13409SetLevel(int level);
int ps2xRainColour13409Parse(const char *text);
const char *ps2xRainColour13409IniName(int level);
const char *ps2xRainColour13409MenuName(int level);
/* the game's melee + gun + fist kill counts (stats 0..2 at 0x6BF9A0), as the game runs */
void ps2xRainColour13409SetKills(float kills);
/* port 13410: the game beaten before (13105's system save, or the games-completed stat 9): BUTCHER's blood needs it */
void ps2xRainColour13410SetBeaten(int beaten);
int ps2xWeather12315TravisWanted(void);
void ps2xWeather12315SetTravis(const float pos[3], const float axes[9], const float lo[3], const float hi[3], int on);

#ifdef __cplusplus
}
#endif

#endif
