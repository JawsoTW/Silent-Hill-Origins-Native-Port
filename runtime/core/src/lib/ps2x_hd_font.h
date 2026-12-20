// port 2800: HD FONTS -- the game's own letters, upscaled, for the text the game draws (librw's picture only).
//
// The game draws each letter (FontDrawLine 0x215088) as one 4-vertex RwIm2D strip textured from its glyph cache: a
// 4-bit raster (font +0x290, palette entry n = 0x11 n) into which UnpackGlyph 0x216A80 unpacks a letter's KFONT
// bitmap at a free slot. Its uvs cover exactly the letter's w x h box there. A letter is recognised by its texels:
// the 4-bit values under the quad's uv rect are hashed and looked up among FontEUR's letters (ps2x_game_font's copy
// of the KFONT), whose bitmaps are exactly what UnpackGlyph writes. The HD atlas (data/hd_fonts/font_eur_hd.png +
// .txt next to sho.exe: one cell per letter code covering the same w x h box at `scale` texels per game pixel) then
// gives the letter's new uv rect; the quad keeps its place, colour and blend. Nothing is written to EE RAM or GS
// memory: only what librw draws changes. Anything not recognised is left as it is.
//
// sho_pc.ini hd_fonts=original|hd (PC SETTINGS > Display & Graphics > HD FONTS), at once.
//
// Port 2801: the same for Japanese (FontJAP, 1,285 letters): data/hd_fonts/font_jap_hd.png + .txt (4096 x 8192, scale
// 8, codes Unicode as in FontJAP's KFONT), read only once FontJAP is drawn, matched against FontJAP's own glyphs.
#pragma once
#include <cstdint>
#include <memory>

struct Ps2xUi2DTexture;

int ps2xHdFontMode(); // 0 ORIGINAL, 1 HD
void ps2xHdFontSetMode(int mode);

// game thread, as FontDrawLine 0x215088 is called (a0 = the font): finds FontEUR's letters in EE RAM (ps2x_game_font)
// and notes which font is drawn (FontJAP or any other font: the original letters are kept)
void ps2xHdFontOnFontDrawn(const uint8_t *rdram, uint32_t ramSize, uint32_t font);

// HD FONTS on, the atlas loaded, FontEUR's letters known and FontEUR the font being drawn (cheap: any thread)
bool ps2xHdFontActive();
// port 2801: whose letters a swap looks for now: 1 FontJAP (drawn in the last 2 s, its atlas read), else 0 FontEUR
int ps2xHdFontAtlasNow();

// The swap itself, for any 2D path. `texel(ctx, x, y)` reads the 4-bit value (0..15) at texel x, y of the texture the
// quad samples (texW x texH texels); uv = n corners (u, v pairs) in 0..1 of that texture, as the GPU samples them
// (no half-texel shifts). True when the uv rect is exactly one of FontEUR's letters (not a blank one): out (n pairs) are
// then the corners' uvs in the HD atlas (0..1) and *code the letter. False: draw it as it is.
using Ps2xHdTexelFn = uint32_t (*)(const void *ctx, uint32_t x, uint32_t y);
bool ps2xHdFontSwapTexels(Ps2xHdTexelFn texel, const void *ctx, uint32_t texW, uint32_t texH, const float *uv, int n,
                          float *out, uint16_t *code);
// port 2801 (Japanese): the same, also against FontJAP's letters while FontJAP is the font drawn (then *atlas = 1 and
// out is in FontJAP's HD atlas, ps2xHdFontTextureFor(1, ...); FontEUR's: *atlas = 0). An odd-width letter (FontJAP has
// one) is matched without its last column.
bool ps2xHdFontSwapTexelsAtlas(Ps2xHdTexelFn texel, const void *ctx, uint32_t texW, uint32_t texH, const float *uv, int n,
                               float *out, uint16_t *code, int *atlas);

// The same from the EE side, for a path that has the RwIm2D call (port 2134's Im2D list): eeRaster = the raster set
// with RwRenderStateSet(1, raster) (one of the fonts' glyph caches, font +0x290, seen by ps2xHdFontOnFontDrawn); the
// letter's texels are read from that raster's pixels in EE RAM (font +0x294), so call it while the letter is drawn
// (before the cache slot can be reused). uv = the strip's four uvs (0..1). True: outUv = the HD uvs and tex = the HD
// atlas in the raster's own palette as RenderWare keeps it (grey 0x11 n, alpha 0 for entry 0, 0xFF for the others).
bool ps2xHdFontSwap(const uint8_t *rdram, uint32_t eeRaster, const float uv[4][2], float outUv[4][2],
                    std::shared_ptr<const Ps2xUi2DTexture> &tex);

// the HD atlas coloured with a 16-entry palette (RGBA8 as given: the GS's values for ui2d, 0x80 = opaque), the
// letter's coverage a (0..255) taken as the palette index a / 17 between two entries; made once per palette (null:
// no atlas)
std::shared_ptr<const Ps2xUi2DTexture> ps2xHdFontTexture(const uint32_t clut[16]);
// port 2801: FontJAP's HD atlas the same way, kept as grey + alpha (Ps2xUi2DTexture::greyAlpha: the glyph cache's
// palette is grey); null until data/hd_fonts/font_jap_hd.png has been read (on its own thread, once FontJAP is drawn).
// ...For: atlas 0 FontEUR, 1 FontJAP.
std::shared_ptr<const Ps2xUi2DTexture> ps2xHdFontTextureJap(const uint32_t clut[16]);
std::shared_ptr<const Ps2xUi2DTexture> ps2xHdFontTextureFor(int atlas, const uint32_t clut[16]);

// letters swapped / 4-bit 2D quads not recognised, for the "[hdfont]" line every 5 s
void ps2xHdFontCount(uint32_t swapped, uint32_t missed);

// main thread, before the PC SETTINGS overlay draws: its letters (ps2x_game_font, port 2700) follow HD FONTS too
void ps2xHdFontSyncPcAtlas();

// ---------------------------------------------------------------------------------------------------------------
// For port 2135 (the Im2D list, thread "Move the game to SDL3 and librw"): the letter is known by its code there, so
// no texels are hashed. The glyph cache as the decomp has it (FontInitGlyphCache 0x216678, CacheGlyphs 0x216C70,
// UnpackGlyph 0x216A80, FontDrawLine 0x215088):
//   font +0x24  pointer to the cells, 24 bytes each: +0 u16 code (CacheGlyphs), +2 s16 advance, +4 s8 xoff,
//               +5 s8 above the line, +6 u8 w, +7 u8 h, +8 / +0xC f32 u0 v0 (the slot's x, y over the page size),
//               +0x10 / +0x14 f32 u1 v1 (u0 + w / page w, v0 + h / page h, by UnpackGlyph)
//   font +0x28  pointer to the code map: u32 cell pointer per code (0: not cached), codes 0 .. u16 at font +0x2C
//   font +0x288 free slots, font +0x28C used slots (20 bytes: +0 u16 code, +2 x, +4 y, +8 cell, +0xC the KFONT
//               letter entry, +0x10 next)
//   font +0x54  the KFONT letters' section header (count u16 at +8), +0x58 its 16-byte letter entries
//   font +0x290 the page raster (4-bit, palette n = 0x11 n), +0x294 its pixels in EE RAM
// FontDrawLine draws a letter's strip with corner 0 at the cell's (u0, v0) exactly.

// game thread (2135's ps2xUi2DSetGlyphSnap callback; may read guest memory): the code of the cached letter whose cell
// starts at uv (u0, v0) (the strip's top-left uv), found through the used slots; 0xFFFF: none
uint16_t ps2xHdFontGlyphSnapUv(const uint8_t *rdram, uint32_t font, float u0, float v0);
// TODO(port 2135): once Ps2xIm2DVert and ps2xUi2DSetGlyphSnap exist, the callback is
//   uint16_t ps2xHdFontGlyphSnap(const uint8_t *rdram, uint32_t font, const Ps2xIm2DVert *quad4)
//   { return ps2xHdFontGlyphSnapUv(rdram, font, min of quad4[k].u, min of quad4[k].v); }
// and is set with ps2xUi2DSetGlyphSnap(ps2xHdFontGlyphSnap); not done here (2135 doesn't exist yet).

// pure (no guest memory): true when fontHeader (font +0x54) is FontEUR's letters' section as ps2x_game_font found it
bool ps2xHdFontIsEur(uint32_t fontHeader);
// pure: the HD cell (u0 v0 u1 v1, 0..1 of the HD atlas) of letter `code`; false with HD FONTS off, no atlas, not
// FontEUR (isEur false) or a code with no cell
bool ps2xHdFontLookup(uint16_t code, bool isEur, float outUv[4]);
// window thread, for 2135's texture swap: the strip's four uvs (0..1 of the page) -> the same corners in the letter's
// HD cell (each corner keeps its place in the letter's box); false: draw it as it is
bool ps2xHdFontSwapQuad(uint16_t code, bool isEur, const float uv[4][2], float outUv[4][2]);
// port 2801, for the same path with FontJAP: true when fontHeader (font +0x54) is FontJAP's letters' section as seen
// drawn; its letter's HD cell (with HD FONTS on and its atlas read); the swap with atlas 0 FontEUR, 1 FontJAP (-1:
// none). FontJAP's HD texture: ps2xHdFontTextureFor(1, the glyph cache's palette); there is no rw::Texture for it yet.
bool ps2xHdFontIsJap(uint32_t fontHeader);
bool ps2xHdFontLookupJap(uint16_t code, float outUv[4]);
bool ps2xHdFontSwapQuadAtlas(uint16_t code, int atlas, const float uv[4][2], float outUv[4][2]);

// port 7951: a letter drawn by FontDrawLine found by the glyph cache's own slot (the quad's first u v are the cached
// glyph's +8 / +0xC, the slot list at font +0x28C, the code map at font +0x28 checked), not by its texels: for every
// font seen drawing (2800's list), the one whose raster the call uses first. true: outUv = the letter's cell in that
// font's atlas (atlas 0 FontEUR, 1 FontJAP), code = the letter.
bool ps2xHdFontPickBySlot7951(const uint8_t *rdram, uint32_t raster, const float uv[4][2], float outUv[4][2], int &atlas,
                              uint16_t &code);
// port 7951: counts for the log ("[hdfont] port 7951: last 5 s ...")
void ps2xHdFontPickCount7951(int how); // 1 found by slot, 2 by texels (2800), 0 not found
// port 7954: the small letters' texture (Spectral Medium, font_eur_new_small.png) for the letter just picked by
// ps2xHdFontPickBySlot7951 on this thread, if it is drawn small (quadScreenH: its height on screen); null: keep Light
std::shared_ptr<const Ps2xUi2DTexture> ps2xHdFontTextureSmall7954(const uint32_t clut[16], float quadScreenH);
// port 7955: the dark-ink atlas's texture (font_eur_new_small.png) for a letter drawn in dark ink (lum: 0.3 r + 0.59 g
// + 0.11 b of its colour, 0..255); null: light ink, keep Light
std::shared_ptr<const Ps2xUi2DTexture> ps2xHdFontTextureInk7955(const uint32_t clut[16], float lum);
std::shared_ptr<const Ps2xUi2DTexture> ps2xHdFontTextureInkColour9206(const uint32_t clut[16]); // port 9206
// window thread, librw (GL3) builds only: the HD atlas as an rw::Texture (C8888, mipmapped, bilinear), in the glyph
// cache's own palette as RenderWare keeps it; made once; null without the atlas or librw
namespace rw { struct Texture; }
rw::Texture *ps2xHdFontRwTexture();

// port 2806: where an HD file (rel under hd_fonts, e.g. "font_eur_hd.png", "buttons/xbox/cross_on.png") is read
// from, the way gamedata\psp is found (port 3305): gamedata\hd_fonts next to sho.exe (where the build puts them), else
// hd_fonts next to the disc image when that's in another folder, else the old data\hd_fonts next to sho.exe (and in
// the working folder), so a build from before 2806 keeps working. Empty: in none of them. tag ("[hdfont]", "[hdpic]",
// "[hdbtn]") starts the log line: the folder used is logged once per tag and folder.
#include <string>
std::string ps2xHdFile(const std::string &rel, const char *tag);
