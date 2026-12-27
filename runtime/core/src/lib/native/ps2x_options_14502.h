/* port 14502 (12-25): the game's OPTIONS screen rearranged. Plain C.
     - SUBTITLES (to PC SETTINGS > Game, 14503), VIBRATION (to the CONTROLS page, 14501) and MAP ZOOM (to PC SETTINGS
       > Game, 14503) are gone from it.
     - MUSIC VOLUME, EFFECTS VOLUME and the new CUTSCENE VOLUME are sliders like PC SETTINGS' (14402): 0 .. 100% in
       steps of 1, left / right (held: faster, 14401), the mouse drags them; they are 12501's levels (PC SETTINGS no
       longer has them, 14503).
     - PLAY SOUND IN BACKGROUND (ON / OFF) is 12501's MUTE IN BACKGROUND the other way round (moved from PC SETTINGS).
   This file: the switch and the layout (the menus' 910 x 512 units, as gameoptions.xml has them). PS2X_14502_OFF=1:
   the Options screen as before. */
#ifndef PS2X_OPTIONS_14502_H
#define PS2X_OPTIONS_14502_H
#ifdef __cplusplus
extern "C" {
#endif

enum
{
    kOpt14502Music = 0, /* the rows, top to bottom (the first three are the sliders, 12501's kinds in this order) */
    kOpt14502Effects,
    kOpt14502Cutscene,
    kOpt14502Background,
    kOpt14502Rows
};

int ps2xOpt14502On(void);               /* 1 unless PS2X_14502_OFF=1 (logs once) */
float ps2xOpt14502RowY(int row);        /* the row's button ypos (125, 152, 179, 206) */
float ps2xOpt14502TrackX0(void);        /* a slider's track: x 572 .. 689, 6 high, 14 under its row's ypos */
float ps2xOpt14502TrackX1(void);
float ps2xOpt14502TrackY(int row);
int ps2xOpt14502PctAt(float x, float x0, float x1); /* 0 .. 100 for a place on a track (any units) */
int ps2xOpt14502VolKind(int row);       /* 12501's kind for a slider row (kVol12501Music ...), -1 for the others */

#ifdef __cplusplus
}
#endif
#endif
