// port 2802: HD pictures in place of the game's own textures, in librw's picture (the 2D list, ps2x_ui2d).
//
// The main menu's words (Continue / Load Game / New Game / Tips) are pictures, not letters: main_menu_but_1..4 in
// SH.ARC's LocaleUI<Eng|Fre|Ger|Ita|Jap|Spa> (128x32, 256x32 or 64x32, 8-bit), drawn by mainmenu*.xml as a
// bgtexture. A 2D draw whose texture, as decoded from GS memory, is exactly one of those 24 (its hash, taken from the
// project's hd_fonts/main_menu/orig pictures; or the hash of its alpha alone) is drawn from the 8x HD picture
// instead (data/hd_fonts/main_menu/<Lang>_main_menu_but_N.png next to sho.exe), same rectangle, its uvs taken to the
// same place in the HD picture, bilinear with mipmaps. Anything else is left as it is. Nothing is written to EE RAM
// or GS memory. Follows HD FONTS (sho_pc.ini hd_fonts=original|hd).
// Port 2807 took the HD word pictures out; port 2809 (11-25: the HD main menu words are part of HD FONTS) brings
// them back as 2802 / 2806 had them (gamedata/hd_fonts/main_menu/<Lang>_main_menu_but_N.png).
// Port 2810 (11-25: no game pictures ship): the words at the game's own size (drawn while HD FONTS is off, when
// the language changes while the game runs: port 3066) are read from the disc's SH.ARC (LocaleUI<Lang>) while the
// game runs, once, on a thread of their own, and kept in memory; no main_menu/orig pictures are read or copied. Not
// read (no disc image, or a picture that isn't exactly the game's): those words change language at the next start.
//
// Port 2803: HD BUTTONS (sho_pc.ini hd_buttons=original|hd, PC SETTINGS next to HD FONTS). The button pictures --
// GlobalStream's eight 32x32 textures (cross_on/off, circle_*, square_*, triangle_*: the in-world prompts) and the
// font's picture glyphs 1-7 in Font_EUR (256x64: cross, circle, R1, L1, START, square, SELECT in the menus' text) --
// follow BUTTON ICONS (button_icons=original|playstation|xbox, written into EE RAM by ports 1018 ...), so the texture
// tells the set. PLAYSTATION / XBOX 360 are drawn from data/hd_fonts/buttons/<playstation|xbox>/<name>.png (256 x
// 256): the HD art's drawn part over the original's, same height or width, centred. ORIGINAL has no HD art: as it is.
#pragma once
#include <cstdint>
#include <memory>

struct Ps2xUi2DTexture;

// any option that swaps pictures is on (cheap: any thread)
bool ps2xHdPicsWanted();

// GS thread (ps2x_ui2d.cpp, as a textured 2D draw is recorded), or any path that has the decoded texture: tex = the
// texture the draw samples as decoded (GS values: alpha 0x80 = opaque; tex.key names its contents, so what a texture
// is is worked out once per key); bits = 8 for an 8-bit texture (T8 / T8H), 4 for 4-bit, 0 otherwise; uv = n corners
// (u, v pairs, 0..1 of tex) as the GPU samples them. True: draw it from `hd` at the corners `out` (n pairs, 0..1 of
// hd) instead, same rectangle, colour and blend; kind = the option it follows (1 HD FONTS, 2 HD BUTTONS: port 2803).
// False: draw it as it is.
// Port 3066: xScale = how much wider the draw's rectangle is to be made, from the picture's left edge (a main menu
// word drawn from another language's picture of another width); 1 = as it is. kind 4 = drawn whatever the options.
bool ps2xHdPicSwap(const Ps2xUi2DTexture &tex, int bits, const float *uv, int n, float *out,
                   std::shared_ptr<const Ps2xUi2DTexture> &hd, uint8_t &kind, float &xScale);

// port 3066 (11-23: "It doesn't switch languages on the main menu only"): the language the game's text is in
// now (0 English, 1 French, 2 Italian, 3 German, 4 Spanish; -1 not known yet), from ps2_runtime.cpp each time it's
// set. The main menu's word pictures (LocaleUI<language>, loaded once) are then drawn from that language's own
// pictures in librw's picture: a whole word picture from the same-numbered picture of the language (its rectangle
// made as much wider as that picture is), and a draw whose u starts at 1 or more (written so by ps2_runtime.cpp for
// the OPTIONS / EXIT letters) from picture floor(u) of the language at u - floor(u).
void ps2xHdPicsSetMenuLanguage(int lang);

// ---------------------------------------------------------------------------------------------------- port 2803
int ps2xHdButtonsMode(); // 0 ORIGINAL, 1 HD
void ps2xHdButtonsSetMode(int mode);
// ps2_runtime.cpp, once: each BUTTON ICONS set's button textures as the game keeps them (set 0 ORIGINAL, 1
// PLAYSTATION, 2 XBOX 360; name = "cross_on" ... "triangle_off" (32x32) or "Font_EUR" (256x64); pix = w x h palette
// indices in any order, pal = the 256-colour palette, 1024 bytes as uploaded), then SetsDone
void ps2xHdButtonsAddSet(int set, const char *name, int w, int h, const uint8_t *pix, const uint8_t *pal);
void ps2xHdButtonsSetsDone();
// game thread, as FontDrawLine 0x215088 is called (a0 = the font; reads only): where its picture glyphs 1-7 are in
// Font_EUR (font +0x3C: pointers to the 24-byte glyph entries, u0 v0 u1 v1 at +8), after BUTTON ICONS set them
void ps2xHdButtonsOnFontDrawn(const uint8_t *rdram, uint32_t ramSize, uint32_t font);
