/* port 12501 (12-24, the PC features list: "separate volume sliders for music, effects and voices, plus keep
   playing sound when the window isn't focused"): PC SETTINGS > Sound > Volume:
     MUSIC VOLUME      the game's music tracks (its .RWS music streams)
     EFFECTS VOLUME    everything else the sound chip's voices play: footsteps, monsters, radio static, menus, ...
     CUTSCENE VOLUME   in-game cutscenes and the movies. The game keeps a cutscene's voices, music and sounds in ONE
                       stream (IGC.ARC, played through the chip's streamed input), so speech has no slider of its own.
   0% .. 100% in steps of 10; 100% (the default) is the game's own level, untouched.
     MUTE IN BACKGROUND  OFF (the default, as before: the sound keeps playing when the window loses the focus or is
                       minimized) or ON (silent while the window isn't the one in use).
   Done where the chip mixes its voices (iop_spu2.cpp mixCore): each voice's output is scaled by its kind's level,
   the streamed input (cutscenes, movies) by CUTSCENE's. Which voices are music is known from the native sound
   (ps2x_snd_9500.c: the voices the music streams were given). Nothing the game reads changes: the game's own volumes,
   fades and 3D levels work as before, these only scale what reaches the speakers.
   PS2X_12501_OFF=1: every level 100% and never muted (the lines still show). Log lines "[audio] port 12501:". */
#ifndef PS2X_VOLUME_12501_H
#define PS2X_VOLUME_12501_H

#ifdef __cplusplus
extern "C" {
#endif

enum { kVol12501Music = 0, kVol12501Effects = 1, kVol12501Cutscene = 2, kVol12501Kinds = 3, kVol12501Steps = 11 };
int ps2xVol12501Level(int kind); /* 0 (0%) .. 10 (100%, the default) */
void ps2xVol12501SetLevel(int kind, int level);
int ps2xVol12501Parse(const char *text); /* "0".."100" (the nearest 10) */
const char *ps2xVol12501IniName(int level);
const char *ps2xVol12501MenuName(int level);
/* port 14402: the volumes in whole percent (0 .. 100); ps2xVol14402Fine(): 1 unless PS2X_14402_OFF=1 (or 14400's off
   switch), when the menus, launcher and sho_pc.ini use the steps as before. IniPct: the sho_pc.ini text either way */
int ps2xVol14402Fine(void);
int ps2xVol12501Pct(int kind);
void ps2xVol12501SetPct(int kind, int pct);
int ps2xVol12501ParsePct(const char *text);
const char *ps2xVol12501IniPct(int kind);
int ps2xVol12501MuteBg(void); /* MUTE IN BACKGROUND: 0 OFF, 1 ON */
void ps2xVol12501SetMuteBg(int on);
int ps2xVol12501Available(void);
/* the window thread, each picture: whether the window is the one in use (focused, not minimized) */
void ps2xVol12501SetFocused(int focused);
/* the sound card's thread: the gain of each kind now, 0 .. 0x8000 (0x8000 = untouched), mute and the off switch
   worked in */
int ps2xVol12501Gain(int kind);

#ifdef __cplusplus
}
#endif

#endif
