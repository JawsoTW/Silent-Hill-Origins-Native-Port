// port 2700: the game's own letters (FontEUR's KFONT), for text the PC port draws itself (PC SETTINGS first).
//
// The game keeps its font file's KFONT chunk in EE RAM. Its letters are not in any texture: the type-4 section holds
// each letter's metrics and a PackBits-packed 4-bit alpha bitmap (notes: project file hd-fonts/FONT_NOTES.md). This
// module finds that section in EE RAM once, copies it, unpacks every letter into one alpha atlas (white, the
// letter's alpha) and lays text out in window pixels with the game's own advances, offsets and kerning (type 3).
// It has no GL in it: the caller makes the atlas a texture (AtlasGeneration tells it when to make it again) and
// draws the quads.
//
// HD fonts (thread "Remake the game's fonts in HD", 2800s): SetAtlas swaps in a bigger atlas and its uv rects. The
// metrics stay the game's (in game pixels), so text lays out exactly the same; only the atlas is sampled finer.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace ps2xfont
{
    struct Quad
    {
        float x0, y0, x1, y1; // window pixels
        float u0, v0, u1, v1; // atlas, 0..1
    };

    // an atlas place for one letter (HD atlases give one per letter code they cover)
    struct AtlasUv
    {
        uint16_t code;
        float u0, v0, u1, v1; // 0..1
    };

    // Looks for the letters in EE RAM (rdram, ramSize bytes) and builds the 1x atlas; true when the font is ready
    // (also when it already was). Cheap to call again: after a miss it searches again at most every 2 s.
    bool LoadFromRam(const uint8_t *rdram, uint32_t ramSize);
    // port 2702: the font the game draws with (FontDrawLine's a0): where its letters are, for LoadFromRam to look first
    void NoteFont(const uint8_t *rdram, uint32_t ramSize, uint32_t font);
    bool Ready();
    int LineHeight(); // the font's line height in game pixels (22 for FontEUR)

    // width of `utf8` drawn at `scale` window pixels per game pixel (advances + kerning)
    float Measure(const std::string &utf8, float scale);
    // the quads of `utf8` with its pen starting at x and its baseline at `baseline` (window pixels); appended to out
    void Layout(const std::string &utf8, float x, float baseline, float scale, std::vector<Quad> &out);

    // the atlas as RGBA8 (white, the letters' alpha); its generation changes whenever it changes (0: none yet)
    uint32_t AtlasGeneration();
    bool AtlasCopy(std::vector<uint8_t> &rgba, int &w, int &h);

    // HD swap point: a new atlas (RGBA8, w x h) with a uv rect per letter code; letters it doesn't list keep
    // nothing to draw. texelScale = atlas texels per game pixel (1 = the original).
    void SetAtlas(const uint8_t *rgba, int w, int h, const std::vector<AtlasUv> &uvs, float texelScale);
    float AtlasTexelScale();

    // port 2800 (HD FONTS): the 1x atlas and its uv rects back (after SetAtlas)
    void RestoreAtlas();
    // port 2800: every letter's bitmap as the game unpacks it into its glyph cache (UnpackGlyph 0x216A80): w x h
    // 4-bit values (0..15), row by row; letters with no bitmap have an empty `nib`. sectionAt = where the letters'
    // section (KFONT type 4) was found in EE RAM. False while the font isn't loaded.
    struct GlyphBits
    {
        uint16_t code = 0;
        uint8_t w = 0, h = 0;
        std::vector<uint8_t> nib;
    };
    bool Glyphs(std::vector<GlyphBits> &out, uint32_t &sectionAt, int &lineHeight);
    // port 2801: the same for any font's letters, straight from EE RAM: header = the letters' section header (a
    // font's +0x54), entries = its 16-byte letter entries (+0x58). Keeps nothing and leaves the font above alone
    // (FontJAP: 1,285 letters, line height 20, its header's u32 after the count is 18, not 17). False: not a letters'
    // section there.
    bool GlyphsAt(const uint8_t *rdram, uint32_t ramSize, uint32_t header, uint32_t entries, std::vector<GlyphBits> &out,
                  int &lineHeight);

    // port 10000 (LANGUAGE to and from Japanese while the game runs): the game draws with another font now (FontEUR
    // <-> FontJAP, `font` = its object): the letters are let go and read again from that font (LoadFromRam)
    void Forget10000(const uint8_t *rdram, uint32_t ramSize, uint32_t font);
    // port 10000: how many times Forget10000 ran (HD FONTS lays its atlas on again after a change)
    uint32_t Switches10000();
} // namespace ps2xfont
