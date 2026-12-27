/* port 12502 (12-24, the PC features list: "subtitle and text options: text size, a background box behind
   subtitles and colour-blind friendly highlights"): PC SETTINGS > Sound > Subtitles:
     SUBTITLE SIZE        GAME (the default: the game's own size), 125%, 150%, 175%, 200%. The game draws its
                          cutscene subtitles in one place (the cutscene player 0x186000 -> ApplyWithTag 0x2173B0 with
                          the box at 0x338A98, a box nothing else uses): the letters are made bigger and the box with
                          them (keeping its bottom and its middle), so lines still break and fit as the game breaks
                          them.
     SUBTITLE BACKGROUND  OFF (the default), LIGHT or DARK: a see-through black box behind each subtitle line, fading
                          with the subtitle.
     COLOUR HELP          OFF (the default), RED-GREEN or BLUE-YELLOW: coloured words and highlights in the game's
                          text (all of it, menus too) are shown in colours that stay apart for red-green or
                          blue-yellow colour blindness. White and grey text is never changed.
   Nothing the game reads changes: only what reaches the screen. PS2X_12502_OFF=1: all three as the game (the lines
   still show). Log lines "[text] port 12502:". */
#ifndef PS2X_TEXT_12502_H
#define PS2X_TEXT_12502_H

#ifdef __cplusplus
extern "C" {
#endif

enum
{
    kText12502Size = 0,   /* SUBTITLE SIZE: 0 GAME, 1 125%, 2 150%, 3 175%, 4 200% */
    kText12502Back = 1,   /* SUBTITLE BACKGROUND: 0 OFF, 1 LIGHT, 2 DARK */
    kText12502Colour = 2, /* COLOUR HELP: 0 OFF, 1 RED-GREEN, 2 BLUE-YELLOW */
    kText12502Kinds = 3
};
int ps2xText12502Available(void);
int ps2xText12502Count(int kind);
int ps2xText12502Level(int kind); /* the setting (0 with PS2X_12502_OFF=1) */
void ps2xText12502SetLevel(int kind, int level);
int ps2xText12502Parse(int kind, const char *text);
const char *ps2xText12502IniName(int kind, int level);
const char *ps2xText12502MenuName(int kind, int level);
/* SUBTITLE SIZE as a scale (1.0 = the game's) */
float ps2xText12502Scale(void);
/* the subtitle box {x, y, w, h} for that scale: as tall and as wide (no further left than the screen's edge) as the
   letters need, its bottom and its middle where they were */
void ps2xText12502BigBox(const float in[4], float scale, float out[4]);
/* SUBTITLE BACKGROUND's alpha (0 .. 255, as the game's 2D colours) for text drawn with alpha textAlpha */
float ps2xText12502BackAlpha(float textAlpha);
/* COLOUR HELP: one colour (0 .. 255 floats, r g b), changed in place when it is a colour the mode moves */
void ps2xText12502Recolour(float *rgb);

#ifdef __cplusplus
}
#endif

#endif
