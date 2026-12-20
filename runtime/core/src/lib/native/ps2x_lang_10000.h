/* port 10000 (12-18: "can you make Japanese not have to restart to switch to it?"): LANGUAGE switches to and
 * from Japanese while the game runs (plain C part).
 *
 * The game keeps one font: the first link of its font list at 0x702D30 {+0 count, +4 head, +8 tail}, links
 * {+0 item, +4 next, +8 prev}. InitGame 0x1D78B0 loads the language entry's font file once (FontEUR, or FontJAP for
 * Japanese); every text draw asks GetCurrent702D34 0x216EA0 for the head link's item, and a few objects keep the
 * pointer they were given (text windows +8, the text helper 0x338AB8's +0x20, menus +0x68, ...). The font file's
 * KFONT chunk makes a font only while that list is empty (CreateFirstIfEmpty_702D34 0x216F28 / AddIfListEmpty
 * 0x2149F0). So the other font is loaded with the list emptied for that one load (then put back as it was), and
 * the switch points the head link and every word in EE RAM that held the old font at the other one. Both fonts are
 * kept for the run (never loaded twice, never freed: a pointer missed still draws).
 *
 * This file: the list and memory work, no game calls. The game calls are in ps2_runtime.cpp (port 10000 lines). */
#ifndef PS2X_LANG_10000_H
#define PS2X_LANG_10000_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 1 = the live switch is on (the default), 0 with PS2X_10000_OFF=1 (port 7930's restart, as before) */
int ps2xLangLive10000(void);

/* which font a game language uses: 1 = FontJAP (Japanese, language 5), 0 = FontEUR (the other five) */
int ps2xLangFontFamily10000(int lang);

/* the game's font list as it was before a load (see ps2xFontListEmpty10000) */
typedef struct Ps2xFontList10000
{
    uint32_t count, head, tail;
} Ps2xFontList10000;

/* the font the game draws with now (the head link's item), 0 = none */
uint32_t ps2xFontCurrent10000(const uint8_t *ram);

/* saves the list and empties it (head and tail 0), so the next KFONT the game reads makes a new font */
void ps2xFontListEmpty10000(uint8_t *ram, Ps2xFontList10000 *saved);

/* puts the list back as `saved` held it; returns the font the load made (the item of the link it added), 0 = none */
uint32_t ps2xFontListRestore10000(uint8_t *ram, const Ps2xFontList10000 *saved);

/* the game draws with `font` from now on: the head link's item becomes `font` and every word in EE RAM that holds
 * `old` (out of both font objects and the head link) is pointed at `font`. Returns how many words were moved. */
uint32_t ps2xFontSwitch10000(uint8_t *ram, uint32_t old, uint32_t font);

/* the font's button glyph slots 0 / 1 as SetMode33EAEC 0x1F3760 leaves them: swapped (circle / cross, the game's
 * Japanese buttons) when `swapped`, else each its own (SetSlotRecord_702D34 0x217650 on this font) */
void ps2xFontButtonSlots10000(uint8_t *ram, uint32_t font, int swapped);

#ifdef __cplusplus
}
#endif

#endif /* PS2X_LANG_10000_H */
