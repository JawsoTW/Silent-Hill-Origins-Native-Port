/* port 11730 (12-24: "corrective color passes and such"): COLOR GRADING in PC SETTINGS > Graphics: OFF (the
   default: the game's own colours, exactly as the PS2 draws them), PS2 TV, FILM, COLD, WARM. Never locked, never
   set by GRAPHICS MODE. A 32 x 32 x 32 colour table made here from each look's few numbers (no picture files), put
   over the 3D and the game's own screen effects (bloom, motion blur, the red edge) once a frame, before the item
   viewer, the menus and the 2D, which keep their colours. The fog is graded with the rest (it is part of the
   look), so it needs no depth.
     PS2 TV  the PS2 on a CRT television: deeper mid-tones (TV gamma 2.4 against a PC screen's 2.2), a little more
             colour, the darkest blacks a touch crushed
     FILM    a soft film curve: gentle contrast, blue-green shadows, warm highlights, slightly less colour
     COLD    the fog-town look: less colour, a cold blue-green cast in the mid-tones
     WARM    an old-photo warmth: amber cast, less blue, soft contrast
   The final pass of the scene effects base (port 11710: ps2xSfx11710RunFinal). Not on PS Vita / 3DS builds.
   PS2X_11730_OFF=1: never runs (the line still shows). PS2X_11730_DEBUG=1: only the left half of the picture is
   graded (to compare). Log lines "[librw] port 11730:". Plain C. */
#ifndef PS2X_GRADE_11730_H
#define PS2X_GRADE_11730_H

#ifdef __cplusplus
extern "C" {
#endif

/* port 14404 (12-25: "for color grading, I only wanted an enhanced color grading in the game, as an on and off. the
   game is generally muted in colors and just needs to pop a little more. while still retaining it's grey tones."):
   COLOR GRADING is OFF / ENHANCED only. ENHANCED: more colour where there already is some (a vibrance: nearly grey
   pixels are left grey, so the fog, the concrete and the sky keep their greys; the mid-saturated colours gain the
   most, the strong ones less) and a little more contrast. An older ini's PS2 TV / FILM / COLD / WARM reads as
   ENHANCED. PS2X_14404_OFF=1: the five looks as before */
enum { kGrade11730Off = 0, kGrade11730Ps2Tv = 1, kGrade11730Film = 2, kGrade11730Cold = 3, kGrade11730Warm = 4, kGrade11730Enhanced = 5, kGrade11730Count = 6 };
int ps2xGrade14404On(void);
/* the option (ini color_grading=off|ps2tv|film|cold|warm) */
int ps2xGrade11730Level(void);
void ps2xGrade11730SetLevel(int level);
int ps2xGrade11730Parse(const char *text);
const char *ps2xGrade11730IniName(int level);
const char *ps2xGrade11730MenuName(int level);
int ps2xGrade11730Available(void);
int ps2xGrade11730Wanted(void);
/* the pass (run by ps2xSfx11710RunFinal). Returns 1 when it drew */
int ps2xGrade11730Pass(void);
/* the look's colour for one colour (0..1 each, in place): the table's own maths, for tests */
void ps2xGrade11730Look(int level, float rgb[3]);

#ifdef __cplusplus
}
#endif

#endif
