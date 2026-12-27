// port 2800: HD FONTS (see ps2x_hd_font.h)
#include "ps2x_hd_font.h"
#include "runtime/ps2_memory_constants.h" // port 9713: ps2xRamOff9711 / g_ps2xRamBytes9711
#include "ps2x_debug_tools.h" // port 6405: repeated diagnostic lines only with debug\sho_debug.dll
#include "ps2x_game_font.h"
#include "runtime/ps2x_ui2d.h"
#include "runtime/ps2_iso.h" // port 2806: ps2IsoImage

#include "gfx/ps2x_gfx.h" // port 6610: all drawing goes through the drawing layer
#include "platform/ps2x_app.h" // port 6610: window, input, clock and sound device (raylib is behind these two now)
namespace gfx = ps2x::gfx;
namespace app = ps2x::app;

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib> // port 7930: getenv
#include <cstring>
#include <filesystem> // port 2806
#include <fstream>
#include <mutex>
#include <set> // port 2806
#include <sstream>
#include <string>
#include <thread> // port 2801
#include <unordered_map>
#include <vector>

namespace
{
    std::atomic<int> s_mode{1}; // port 3072 (11-23): always HD, no setting any more

    int64_t nowMs()
    {
        return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }

    struct Cell
    {
        float u0 = 0, v0 = 0, u1 = 0, v1 = 0;
    };
    struct Entry
    {
        uint16_t code = 0;
        Cell cell;
    };

    std::mutex s_mutex;
    // the atlas (coverage 0..255 per texel) and its cells by letter code
    bool s_atlasTried = false;
    std::shared_ptr<const std::vector<uint8_t>> s_atlas;
    int s_atlasW = 0, s_atlasH = 0;
    float s_scale = 1.0f;
    std::unordered_map<uint16_t, Cell> s_cells;
    // FontEUR's letters by (w, h, texel hash)
    std::unordered_map<uint64_t, Entry> s_table;
    uint32_t s_sectionAt = 0;
    std::atomic<bool> s_tableReady{false};
    std::atomic<int64_t> s_nextTableTry{0};
    // the fonts seen drawn: their glyph cache raster and its pixels in EE RAM
    struct FontSeen
    {
        uint32_t font = 0, raster = 0, pixels = 0, stride = 0, w = 0, h = 0;
        bool eur = true;
        bool jap = false; // port 2801: FontJAP
    };
    FontSeen s_fonts[4];
    int s_fontNext = 0;
    uint32_t s_ramSize = 0;
    std::atomic<int64_t> s_otherFontMs{-100000}; // when a font that isn't FontEUR was last drawn
    // HD textures made, by palette
    std::unordered_map<uint64_t, std::shared_ptr<const Ps2xUi2DTexture>> s_textures;
    // counts for the log
    std::atomic<uint32_t> s_swapped{0}, s_missed{0};
    std::atomic<int64_t> s_logAt{0};

    uint64_t mix(uint64_t h, uint64_t v)
    {
        h ^= v + 0x9E3779B97F4A7C15ull + (h << 6) + (h >> 2);
        return h * 0xFF51AFD7ED558CCDull;
    }
    uint64_t glyphKey(uint32_t w, uint32_t h, uint64_t texHash) { return mix(mix(0x2800u, w | (h << 8)), texHash); }

    uint16_t rd16(const uint8_t *ram, uint32_t a) { return static_cast<uint16_t>(ram[a] | (ram[a + 1u] << 8)); }
    uint32_t rd32(const uint8_t *ram, uint32_t a)
    {
        return static_cast<uint32_t>(ram[a] | (ram[a + 1u] << 8) | (ram[a + 2u] << 16) | (static_cast<uint32_t>(ram[a + 3u]) << 24));
    }

    // port 7950 (12-10): NEW LETTERS. The game's letters are drawn from our own atlases, made from open-licence
    // (SIL OFL) fonts that look like the originals but aren't copies: Spectral Light for FontEUR (English, French,
    // Italian, German, Spanish) and M PLUS 1p for FontJAP (Japanese), each letter drawn into the box the game gives it
    // (its own width, height and offsets on the baseline), so spacing and line breaks stay the game's. Files:
    // gamedata\hd_fonts\font_eur_new.png / .txt and font_jap_new.png / .txt (same layout as 2800 / 2801's atlases;
    // licences + the script that makes them in hd_fonts\new_letters). A font whose two new files aren't both there
    // keeps 2800 / 2801's HD letters. PS2X_7950_OFF=1: 2800 / 2801's HD letters (the old look). The button pictures
    // in the font (type 1, 0222 / 0253 / 0289 / 2803 / 7910-7914) are not letters and don't change.
    bool newLetters7950()
    {
        static const bool on = [] { const char *e = std::getenv("PS2X_7950_OFF"); return !(e && *e && std::atoi(e) != 0); }();
        return on;
    }
    std::string dataPath(const char *file) // port 2806: gamedata\hd_fonts first
    {
        const std::string f(file ? file : "");
        if (newLetters7950())
        {
            const bool eur = f.rfind("font_eur_hd.", 0) == 0, jap = f.rfind("font_jap_hd.", 0) == 0;
            if (eur || jap)
            {
                const std::string base = eur ? "font_eur_new" : "font_jap_new";
                const std::string png = ps2xHdFile(base + ".png", "[hdfont]"), txt = ps2xHdFile(base + ".txt", "[hdfont]");
                static std::atomic<int> s_said{0};
                const int bit = eur ? 1 : 2;
                const bool first = (s_said.fetch_or(bit) & bit) == 0;
                if (!png.empty() && !txt.empty())
                {
                    if (first)
                        std::fprintf(stderr, "[hdfont] port 7950: NEW LETTERS for %s: %s + .txt (PS2X_7950_OFF=1 = the old HD letters)\n",
                                     eur ? "FontEUR" : "FontJAP", png.c_str());
                    return f.size() >= 4 && f.compare(f.size() - 4, 4, ".txt") == 0 ? txt : png;
                }
                if (first)
                    std::fprintf(stderr, "[hdfont] port 7950: %s.png / .txt not found in gamedata\\hd_fonts: %s keeps the old HD letters\n",
                                 base.c_str(), eur ? "FontEUR" : "FontJAP");
            }
        }
        return ps2xHdFile(f, "[hdfont]");
    }

    // under s_mutex
    void loadAtlasLocked()
    {
        if (s_atlasTried)
            return;
        s_atlasTried = true;
        const std::string png = dataPath("font_eur_hd.png"), txt = dataPath("font_eur_hd.txt");
        if (png.empty() || txt.empty())
        {
            std::fprintf(stderr, "[hdfont] hd_fonts/font_eur_hd.png / .txt not found (gamedata\\hd_fonts or data\\hd_fonts next to sho.exe): HD FONTS draws the original letters (port 2800)\n");
            return;
        }
        std::ifstream in(txt);
        int w = 0, h = 0;
        float scale = 1.0f;
        std::unordered_map<uint16_t, Cell> cells;
        for (std::string line; std::getline(in, line);)
        {
            if (line.empty() || line[0] == '#')
                continue;
            std::istringstream ls(line);
            std::string first;
            ls >> first;
            if (first == "scale")
                ls >> scale;
            else if (first == "size")
                ls >> w >> h;
            else
            {
                Cell c;
                const unsigned long code = std::strtoul(first.c_str(), nullptr, 10);
                if ((ls >> c.u0 >> c.v0 >> c.u1 >> c.v1) && code > 0u && code < 0x10000u && c.u1 > c.u0 && c.v1 > c.v0)
                    cells[static_cast<uint16_t>(code)] = c;
            }
        }
        gfx::Image img = gfx::LoadImage(png.c_str());
        if (!img.data || img.width <= 0 || img.height <= 0 || (w && (img.width != w || img.height != h)) || cells.empty())
        {
            std::fprintf(stderr, "[hdfont] %s didn't load (%dx%d, the .txt says %dx%d, %zu letters): HD FONTS draws the original letters (port 2800)\n",
                         png.c_str(), img.width, img.height, w, h, cells.size());
            if (img.data)
                gfx::UnloadImage(img);
            return;
        }
        gfx::ImageFormat(&img, gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
        const uint8_t *p = static_cast<const uint8_t *>(img.data);
        const size_t n = static_cast<size_t>(img.width) * static_cast<size_t>(img.height);
        bool hasAlpha = false;
        for (size_t i = 0; i < n && !hasAlpha; ++i)
            hasAlpha = p[i * 4u + 3u] != 255u;
        auto a = std::make_shared<std::vector<uint8_t>>(n);
        for (size_t i = 0; i < n; ++i) // a greyscale atlas: its grey is the letter; one with alpha: its alpha
            (*a)[i] = hasAlpha ? p[i * 4u + 3u] : p[i * 4u];
        s_atlasW = img.width;
        s_atlasH = img.height;
        gfx::UnloadImage(img);
        s_atlas = a;
        s_scale = scale;
        s_cells = std::move(cells);
        std::fprintf(stderr, "[hdfont] atlas loaded: %s, %dx%d, %zu letters, %.0f texels per game pixel (port 2800)\n", png.c_str(), s_atlasW,
                     s_atlasH, s_cells.size(), s_scale);
    }

    // FontEUR's letters matched with the atlas (true when the table is ready)
    bool buildTable()
    {
        if (s_tableReady.load(std::memory_order_acquire))
            return true;
        const int64_t t = nowMs();
        if (t < s_nextTableTry.load(std::memory_order_relaxed))
            return false;
        s_nextTableTry = t + 1000;
        std::lock_guard<std::mutex> lock(s_mutex);
        loadAtlasLocked();
        if (!s_atlas || !ps2xfont::Ready())
            return false;
        std::vector<ps2xfont::GlyphBits> glyphs;
        uint32_t at = 0;
        int lh = 0;
        if (!ps2xfont::Glyphs(glyphs, at, lh))
            return false;
        // FontEUR: every letter with a bitmap has an HD cell (FontJAP's 1,285 letters don't); its line height is 22
        size_t withBits = 0, missing = 0;
        for (const auto &g : glyphs)
            if (!g.nib.empty())
            {
                ++withBits;
                missing += s_cells.count(g.code) ? 0u : 1u;
            }
        if (lh != 22 || withBits == 0u || missing != 0u)
        {
            static bool s_said = false;
            if (!s_said)
            {
                s_said = true;
                std::fprintf(stderr, "[hdfont] the font in EE RAM isn't FontEUR (line height %d, %zu letters, %zu without an HD cell): original letters (port 2800)\n",
                             lh, withBits, missing);
            }
            s_nextTableTry = t + 10000;
            return false;
        }
        s_table.clear();
        size_t dup = 0;
        for (const auto &g : glyphs)
        {
            bool blank = true;
            for (uint8_t v : g.nib)
                blank = blank && v == 0u;
            if (blank || (g.w & 1u)) // (a blank letter draws nothing either way; UnpackGlyph writes w / 2 bytes a row)
                continue;
            uint64_t h = 0xCBF29CE484222325ull;
            for (uint8_t v : g.nib)
                h = (h ^ v) * 0x100000001B3ull;
            const uint64_t k = glyphKey(g.w, g.h, h);
            if (s_table.count(k))
            {
                ++dup;
                continue;
            }
            s_table[k] = Entry{g.code, s_cells[g.code]};
        }
        s_sectionAt = at;
        s_tableReady.store(true, std::memory_order_release);
        std::fprintf(stderr, "[hdfont] FontEUR's letters (at 0x%X) matched with the HD atlas: %zu letters (%zu alike, kept once) (port 2800)\n",
                     at, s_table.size(), dup);
        return true;
    }

    // ------------------------------------------------------------ port 2801: FontJAP's letters (Japanese)
    // FontJAP: 1,285 letters, line height 20 (FontEUR: 137, 22). Its HD atlas (data/hd_fonts/font_jap_hd.png + .txt,
    // 4096 x 8192 at 8 texels a game pixel) is big, so it is read only once FontJAP is drawn, on a thread of its own
    // (no hitch in the game), and the letters' HD texture is kept as grey + alpha (2 bytes a texel, not 4).
    std::unordered_map<uint64_t, Entry> s_tableJap; // (written before s_japTableReady)
    std::unordered_map<uint16_t, Cell> s_cellsJap;   // (the same)
    uint32_t s_japSectionAt = 0;
    std::atomic<bool> s_japTableReady{false}, s_japAtlasReady{false};
    std::atomic<int> s_japLoad{0}; // the atlas: 0 not asked for, 1 reading, 2 done (read or failed)
    std::atomic<int64_t> s_japMs{-100000}, s_japNextTry{0}; // when FontJAP was last drawn; the next table try
    // under s_mutex: the atlas's coverage (0..255 a texel) and the textures made from it
    std::shared_ptr<const std::vector<uint8_t>> s_atlasJap;
    int s_atlasJapW = 0, s_atlasJapH = 0;
    // port 7930: the atlas at half its size (4 texels a game pixel), for PC SETTINGS in Japanese (made on the atlas's
    // own thread, so the overlay needn't shrink 32 M texels when it first shows)
    std::shared_ptr<const std::vector<uint8_t>> s_atlasJapHalf;
    int s_atlasJapHalfW = 0, s_atlasJapHalfH = 0;
    std::unordered_map<uint64_t, std::shared_ptr<const Ps2xUi2DTexture>> s_texturesJap;

    bool japRecent(int64_t t) { return t - s_japMs.load(std::memory_order_relaxed) <= 2000; }

    // a font's letters' section header that is FontJAP's: type 4, version 1, line height 20, 1,000 letters or more
    bool isJapSection(const uint8_t *ram, uint32_t ramSize, uint32_t header)
    {
        if (header < 0x1000u || header + 16u > ramSize || rd16(ram, header) != 4u || rd16(ram, header + 2u) != 1u)
            return false;
        const uint32_t count = rd32(ram, header + 8u);
        return (count >> 16) == 20u && (count & 0xFFFFu) >= 1000u && (count & 0xFFFFu) <= 4096u;
    }

    // a glyph's 4-bit values hashed as the cache holds them. Odd widths (one FontJAP letter, 7 wide, its last column
    // empty): the last column is left out on both sides, as what UnpackGlyph leaves there isn't checked
    uint64_t nibHash(const std::vector<uint8_t> &nib, uint32_t w, uint32_t h)
    {
        const uint32_t cw = w & ~1u;
        uint64_t hash = 0xCBF29CE484222325ull;
        for (uint32_t y = 0; y < h; ++y)
            for (uint32_t x = 0; x < cw; ++x)
                hash = (hash ^ nib[static_cast<size_t>(y) * w + x]) * 0x100000001B3ull;
        return hash;
    }

    // a .txt's cells (code u0 v0 u1 v1; `size w h`; `scale s`)
    bool readCells(const std::string &txt, std::unordered_map<uint16_t, Cell> &cells, int &w, int &h)
    {
        std::ifstream in(txt);
        if (!in)
            return false;
        for (std::string line; std::getline(in, line);)
        {
            if (line.empty() || line[0] == '#')
                continue;
            std::istringstream ls(line);
            std::string first;
            ls >> first;
            if (first == "size")
                ls >> w >> h;
            else if (first != "scale")
            {
                Cell c;
                const unsigned long code = std::strtoul(first.c_str(), nullptr, 10);
                if ((ls >> c.u0 >> c.v0 >> c.u1 >> c.v1) && code > 0u && code < 0x10000u && c.u1 > c.u0 && c.v1 > c.v0)
                    cells[static_cast<uint16_t>(code)] = c;
            }
        }
        return !cells.empty();
    }

    // reads font_jap_hd.png on a thread of its own (once)
    void startJapAtlas(int wantW, int wantH)
    {
        int idle = 0;
        if (!s_japLoad.compare_exchange_strong(idle, 1))
            return;
        std::thread([wantW, wantH]
        {
            const std::string png = dataPath("font_jap_hd.png");
            gfx::Image img = png.empty() ? gfx::Image{} : gfx::LoadImage(png.c_str());
            if (!img.data || img.width <= 0 || img.height <= 0 || (wantW && (img.width != wantW || img.height != wantH)))
            {
                std::fprintf(stderr, "[hdfont] hd_fonts/font_jap_hd.png %s (%dx%d, the .txt says %dx%d): Japanese letters stay original (port 2801)\n",
                             png.empty() ? "not found in gamedata\\hd_fonts" : "didn't load", img.width, img.height, wantW, wantH);
                if (img.data)
                    gfx::UnloadImage(img);
                s_japLoad = 2;
                return;
            }
            const size_t n = static_cast<size_t>(img.width) * static_cast<size_t>(img.height);
            auto a = std::make_shared<std::vector<uint8_t>>(n);
            const uint8_t *p = static_cast<const uint8_t *>(img.data);
            if (img.format == gfx::PIXELFORMAT_UNCOMPRESSED_GRAYSCALE) // (the usual: no 4-byte copy of 32 M texels)
                std::memcpy(a->data(), p, n);
            else
            {
                if (img.format != gfx::PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA && img.format != gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8A8)
                {
                    gfx::ImageFormat(&img, gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
                    p = static_cast<const uint8_t *>(img.data);
                }
                const size_t step = img.format == gfx::PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA ? 2u : 4u;
                bool hasAlpha = false; // (as 2800: greyscale = its grey is the letter; with alpha = its alpha)
                for (size_t i = 0; i < n && !hasAlpha; ++i)
                    hasAlpha = p[i * step + step - 1u] != 255u;
                for (size_t i = 0; i < n; ++i)
                    (*a)[i] = hasAlpha ? p[i * step + step - 1u] : p[i * step];
            }
            const int w = img.width, h = img.height;
            gfx::UnloadImage(img);
            // port 7930: the half-size copy (each texel the mean of 2 x 2)
            std::shared_ptr<std::vector<uint8_t>> half;
            const int hw = w / 2, hh = h / 2;
            if (hw > 0 && hh > 0)
            {
                half = std::make_shared<std::vector<uint8_t>>(static_cast<size_t>(hw) * static_cast<size_t>(hh));
                for (int y = 0; y < hh; ++y)
                {
                    const uint8_t *r0 = a->data() + static_cast<size_t>(2 * y) * static_cast<size_t>(w), *r1 = r0 + w;
                    uint8_t *o = half->data() + static_cast<size_t>(y) * static_cast<size_t>(hw);
                    for (int x = 0; x < hw; ++x)
                        o[x] = static_cast<uint8_t>((r0[2 * x] + r0[2 * x + 1] + r1[2 * x] + r1[2 * x + 1] + 2) / 4);
                }
            }
            {
                std::lock_guard<std::mutex> lock(s_mutex);
                s_atlasJap = a;
                s_atlasJapW = w;
                s_atlasJapH = h;
                s_atlasJapHalf = half; // (port 7930)
                s_atlasJapHalfW = half ? hw : 0;
                s_atlasJapHalfH = half ? hh : 0;
            }
            s_japAtlasReady.store(true, std::memory_order_release);
            s_japLoad = 2;
            std::fprintf(stderr, "[hdfont] Japanese atlas loaded: %s, %dx%d (port 2801)\n", png.c_str(), w, h);
        }).detach();
    }

    // game thread: FontJAP's letters (the drawn font's own section) matched with the Japanese atlas's cells
    void buildJapTable(const uint8_t *rdram, uint32_t ramSize, uint32_t header, uint32_t entries)
    {
        if (s_japTableReady.load(std::memory_order_acquire))
            return;
        const int64_t t = nowMs();
        if (t < s_japNextTry.load(std::memory_order_relaxed))
            return;
        s_japNextTry = t + 2000;
        static int s_cellsW = 0, s_cellsH = 0;
        static bool s_cellsRead = false, s_said = false;
        if (!s_cellsRead)
        {
            s_cellsRead = true;
            const std::string txt = dataPath("font_jap_hd.txt");
            if (txt.empty() || !readCells(txt, s_cellsJap, s_cellsW, s_cellsH))
                std::fprintf(stderr, "[hdfont] hd_fonts/font_jap_hd.txt not found or empty: Japanese letters stay original (port 2801)\n");
        }
        if (s_cellsJap.empty())
        {
            s_japNextTry = t + 600000;
            return;
        }
        std::vector<ps2xfont::GlyphBits> glyphs;
        int lh = 0;
        if (!ps2xfont::GlyphsAt(rdram, ramSize, header, entries, glyphs, lh))
            return;
        size_t withBits = 0, missing = 0;
        for (const auto &g : glyphs)
            if (!g.nib.empty())
            {
                ++withBits;
                missing += s_cellsJap.count(g.code) ? 0u : 1u;
            }
        if (lh != 20 || withBits == 0u || missing != 0u)
        {
            if (!s_said)
            {
                s_said = true;
                std::fprintf(stderr, "[hdfont] the Japanese font at 0x%X doesn't fit font_jap_hd.txt (line height %d, %zu letters, %zu without an HD cell): original letters (port 2801)\n",
                             header, lh, withBits, missing);
            }
            s_japNextTry = t + 10000;
            return;
        }
        s_tableJap.clear();
        size_t dup = 0;
        for (const auto &g : glyphs)
        {
            bool blank = true;
            for (uint8_t v : g.nib)
                blank = blank && v == 0u;
            if (blank || g.w < 2u)
                continue;
            const uint64_t k = glyphKey(g.w, g.h, nibHash(g.nib, g.w, g.h));
            if (s_tableJap.count(k))
            {
                ++dup;
                continue;
            }
            s_tableJap[k] = Entry{g.code, s_cellsJap[g.code]};
        }
        s_japSectionAt = header;
        s_japTableReady.store(true, std::memory_order_release);
        std::fprintf(stderr, "[hdfont] FontJAP's letters (at 0x%X) matched with the Japanese HD atlas: %zu letters (%zu alike, kept once); reading the atlas (port 2801)\n",
                     header, s_tableJap.size(), dup);
        startJapAtlas(s_cellsW, s_cellsH);
    }

    // port 2800's ps2xHdFontActive: FontEUR's letters (what the PC SETTINGS overlay follows too)
    bool eurActive()
    {
        if (s_mode.load(std::memory_order_relaxed) != 1 || !buildTable())
            return false;
        return nowMs() - s_otherFontMs.load(std::memory_order_relaxed) > 2000;
    }
    // port 2801: FontJAP drawn in the last 2 s, its letters matched and its atlas read
    bool japActive(int64_t t)
    {
        return s_mode.load(std::memory_order_relaxed) == 1 && japRecent(t) && s_japTableReady.load(std::memory_order_acquire) &&
               s_japAtlasReady.load(std::memory_order_acquire);
    }
} // namespace

int ps2xHdFontMode() { return s_mode.load(std::memory_order_relaxed); }
void ps2xHdFontSetMode(int mode) { s_mode = mode == 1 ? 1 : 0; }

void ps2xHdFontOnFontDrawn(const uint8_t *rdram, uint32_t ramSize, uint32_t font)
{
    if (s_mode.load(std::memory_order_relaxed) != 1 || !rdram)
        return;
    ps2xfont::LoadFromRam(rdram, ramSize); // (once found, kept; a miss looks again every 2 s)
    // port 10001: guest addresses through the memory window (9713: the game heap is at 0x2000000-0x3750000, so the
    // old `& (ramSize - 1)` mask, made for a 32 MB power of two, cut FontJAP's letters' address to another place and
    // FontJAP was never known: its HD letters never drawn)
    font = ps2xRamOff9711(font);
    if (font < 0x1000u || font + 0x298u > ramSize)
        return;
    if (!s_tableReady.load(std::memory_order_acquire))
        buildTable();
    // which font this is: its letters' section (+0x54, FontInitGlyphCache's header) or entries (+0x58)
    const uint32_t header = ps2xRamOff9711(rd32(rdram, font + 0x54u)), entries = ps2xRamOff9711(rd32(rdram, font + 0x58u)); // (port 10001)
    const uint32_t sec = s_sectionAt;
    bool eur = true;
    if (s_tableReady.load(std::memory_order_acquire) && sec != 0u)
    {
        if (header == sec || entries == sec + 16u)
            eur = true;
        else if (header + 4u <= ramSize && rd16(rdram, header) == 4u && rd16(rdram, header + 2u) == 1u)
            eur = false; // another font's letters (FontJAP)
    }
    // port 2801: FontJAP, known by its own section (also when FontEUR's letters were never found)
    const bool jap = (sec == 0u || header != sec) && isJapSection(rdram, ramSize, header);
    if (jap)
    {
        eur = false;
        s_japMs = nowMs();
        buildJapTable(rdram, ramSize, header, entries);
    }
    if (!eur)
        s_otherFontMs = nowMs();
    const uint32_t raster = ps2xRamOff9711(rd32(rdram, font + 0x290u)); // (port 10001)
    if (raster < 0x1000u || raster + 0x1Cu > ramSize)
        return;
    std::lock_guard<std::mutex> lock(s_mutex);
    s_ramSize = ramSize;
    FontSeen *f = nullptr;
    for (FontSeen &s : s_fonts)
        if (s.font == font)
            f = &s;
    if (!f)
    {
        f = &s_fonts[s_fontNext];
        s_fontNext = (s_fontNext + 1) % 4;
    }
    f->font = font;
    f->raster = raster;
    f->pixels = ps2xRamOff9711(rd32(rdram, font + 0x294u)); // (port 10001)
    f->stride = rd32(rdram, raster + 0x18u);
    f->w = rd32(rdram, raster + 0xCu);
    f->h = rd32(rdram, raster + 0x10u);
    f->eur = eur;
    f->jap = jap; // port 2801
}

bool ps2xHdFontActive()
{
    // port 2801: FontJAP's letters while FontJAP is drawn; else FontEUR's as in 2800
    return japActive(nowMs()) || eurActive();
}

int ps2xHdFontAtlasNow() { return japActive(nowMs()) ? 1 : 0; } // port 2801

namespace
{
    // port 2801: the swap against one font's letters (atlas 0 FontEUR, 1 FontJAP)
    bool swapTexelsIn(int atlas, Ps2xHdTexelFn texel, const void *ctx, uint32_t texW, uint32_t texH, const float *uv, int n,
                      float *out, uint16_t *code);
} // namespace

bool ps2xHdFontSwapTexels(Ps2xHdTexelFn texel, const void *ctx, uint32_t texW, uint32_t texH, const float *uv, int n,
                          float *out, uint16_t *code)
{
    return ps2xHdFontSwapTexelsAtlas(texel, ctx, texW, texH, uv, n, out, code, nullptr);
}

bool ps2xHdFontSwapTexelsAtlas(Ps2xHdTexelFn texel, const void *ctx, uint32_t texW, uint32_t texH, const float *uv, int n,
                               float *out, uint16_t *code, int *atlas)
{
    // FontJAP's letters while FontJAP is drawn, else FontEUR's (no FontJAP letter is a FontEUR letter: checked on the
    // disc's two files)
    const int a = japActive(nowMs()) ? 1 : 0;
    if (atlas)
        *atlas = a;
    return swapTexelsIn(a, texel, ctx, texW, texH, uv, n, out, code);
}

namespace
{
bool swapTexelsIn(int atlas, Ps2xHdTexelFn texel, const void *ctx, uint32_t texW, uint32_t texH, const float *uv, int n,
                  float *out, uint16_t *code)
{
    const bool jap = atlas == 1;
    if (!texel || n < 2 || !(jap ? s_japTableReady : s_tableReady).load(std::memory_order_acquire))
        return false;
    float u0 = 1e9f, u1 = -1e9f, v0 = 1e9f, v1 = -1e9f;
    for (int k = 0; k < n; ++k)
    {
        const float u = uv[k * 2] * static_cast<float>(texW), v = uv[k * 2 + 1] * static_cast<float>(texH);
        u0 = std::min(u0, u);
        u1 = std::max(u1, u);
        v0 = std::min(v0, v);
        v1 = std::max(v1, v);
    }
    // exactly a whole-texel box: the glyph cache slot's x, y and the letter's w x h
    const float x0 = std::round(u0), y0 = std::round(v0), x1 = std::round(u1), y1 = std::round(v1);
    if (std::fabs(u0 - x0) > 0.02f || std::fabs(v0 - y0) > 0.02f || std::fabs(u1 - x1) > 0.02f || std::fabs(v1 - y1) > 0.02f)
        return false;
    if (x0 < 0.0f || y0 < 0.0f || x1 > static_cast<float>(texW) || y1 > static_cast<float>(texH))
        return false;
    const uint32_t w = static_cast<uint32_t>(x1 - x0), h = static_cast<uint32_t>(y1 - y0);
    if (w < 2u || w > 128u || ((w & 1u) && !jap) || h < 1u || h > 128u) // (port 2801: FontJAP has one odd width)
        return false;
    const uint32_t bx = static_cast<uint32_t>(x0), by = static_cast<uint32_t>(y0), cw = w & ~1u;
    uint64_t hash = 0xCBF29CE484222325ull;
    for (uint32_t y = 0; y < h; ++y)
        for (uint32_t x = 0; x < cw; ++x)
            hash = (hash ^ (texel(ctx, bx + x, by + y) & 15u)) * 0x100000001B3ull;
    const auto &table = jap ? s_tableJap : s_table; // (each only written before its ready flag)
    const auto it = table.find(glyphKey(w, h, hash));
    if (it == table.end())
        return false;
    const Cell &c = it->second.cell;
    for (int k = 0; k < n; ++k)
    {
        const float fu = (uv[k * 2] * static_cast<float>(texW) - x0) / static_cast<float>(w);
        const float fv = (uv[k * 2 + 1] * static_cast<float>(texH) - y0) / static_cast<float>(h);
        out[k * 2] = c.u0 + fu * (c.u1 - c.u0);
        out[k * 2 + 1] = c.v0 + fv * (c.v1 - c.v0);
    }
    if (code)
        *code = it->second.code;
    return true;
}
} // namespace

namespace
{
    struct EeTexels
    {
        const uint8_t *ram;
        uint32_t pixels, stride, size;
    };
    uint32_t eeTexel(const void *ctx, uint32_t x, uint32_t y)
    {
        const EeTexels &e = *static_cast<const EeTexels *>(ctx);
        const uint32_t a = e.pixels + y * e.stride + x / 2u;
        if (a >= e.size)
            return 0u;
        const uint8_t b = e.ram[a];
        return (x & 1u) ? (b >> 4) : (b & 15u);
    }
} // namespace

bool ps2xHdFontSwap(const uint8_t *rdram, uint32_t eeRaster, const float uv[4][2], float outUv[4][2], std::shared_ptr<const Ps2xUi2DTexture> &tex)
{
    if (!rdram || !ps2xHdFontActive())
        return false;
    FontSeen f;
    bool found = false;
    {
        std::lock_guard<std::mutex> lock(s_mutex);
        for (const FontSeen &s : s_fonts)
            if (s.raster != 0u && s.raster == ps2xRamOff9711(eeRaster)) // (port 10001)
            {
                f = s;
                found = true;
            }
    }
    const int atlas = f.jap ? 1 : 0; // (port 2801: FontJAP's glyph cache)
    if (!found || (!f.eur && !(f.jap && japActive(nowMs()))) || f.pixels == 0u || f.w == 0u || f.h == 0u || f.stride < f.w / 2u)
        return false;
    const EeTexels e{rdram, f.pixels, f.stride, s_ramSize};
    if (!swapTexelsIn(atlas, eeTexel, &e, f.w, f.h, &uv[0][0], 4, &outUv[0][0], nullptr))
        return false;
    // the raster's palette as FontInitGlyphCache writes it
    uint32_t clut[16];
    for (uint32_t i = 0; i < 16u; ++i)
        clut[i] = i == 0u ? 0u : (0x11u * i) | ((0x11u * i) << 8) | ((0x11u * i) << 16) | (0xFFu << 24);
    tex = ps2xHdFontTextureFor(atlas, clut);
    return tex != nullptr;
}

namespace
{
    // coverage a -> palette position a / 17: between two entries, each channel in proportion (2800's; 2801 shares it)
    void coverageLut(const uint32_t clut[16], uint32_t lut[256])
    {
        for (int a = 0; a < 256; ++a)
        {
            const int k = std::min(a / 17, 14);
            const float f = static_cast<float>(a - k * 17) / 17.0f;
            uint32_t c = 0;
            for (int ch = 0; ch < 4; ++ch)
            {
                const float lo = static_cast<float>((clut[k] >> (8 * ch)) & 0xFFu), hi = static_cast<float>((clut[k + 1] >> (8 * ch)) & 0xFFu);
                c |= static_cast<uint32_t>(std::clamp(std::lround(lo + (hi - lo) * f), 0L, 255L)) << (8 * ch);
            }
            lut[a] = c;
        }
    }
} // namespace

// port 2801: FontJAP's HD letters as grey + alpha (the glyph cache's palette is grey, r = g = b, so nothing is lost:
// 4096 x 8192 x 2 bytes = 64 MB instead of 128); null until the atlas has been read
std::shared_ptr<const Ps2xUi2DTexture> ps2xHdFontTextureJap(const uint32_t clut[16])
{
    std::lock_guard<std::mutex> lock(s_mutex);
    if (!s_atlasJap)
        return nullptr;
    uint64_t key = 0x4A415048u; // "JAPH"
    for (int i = 0; i < 16; ++i)
        key = mix(key, clut[i]);
    key = (key & ~0xFFull) | 0x2Du; // (bit 0 set, as every ui2d texture key)
    auto it = s_texturesJap.find(key);
    if (it != s_texturesJap.end())
        return it->second;
    uint32_t lut[256];
    coverageLut(clut, lut);
    auto t = std::make_shared<Ps2xUi2DTexture>();
    t->key = key;
    t->hdFont = true;
    t->greyAlpha = true;
    t->width = s_atlasJapW;
    t->height = s_atlasJapH;
    t->rgba.resize(s_atlasJap->size() * 2u);
    uint8_t *o = t->rgba.data();
    for (uint8_t a : *s_atlasJap)
    {
        o[0] = static_cast<uint8_t>(lut[a] & 0xFFu);
        o[1] = static_cast<uint8_t>(lut[a] >> 24);
        o += 2;
    }
    if (s_texturesJap.size() >= 2u) // (64 MB each: two palettes at most)
        s_texturesJap.clear();
    s_texturesJap.emplace(key, t);
    return t;
}

std::shared_ptr<const Ps2xUi2DTexture> ps2xHdFontTextureFor(int atlas, const uint32_t clut[16])
{
    return atlas == 1 ? ps2xHdFontTextureJap(clut) : ps2xHdFontTexture(clut);
}

std::shared_ptr<const Ps2xUi2DTexture> ps2xHdFontTexture(const uint32_t clut[16])
{
    std::lock_guard<std::mutex> lock(s_mutex);
    loadAtlasLocked();
    if (!s_atlas)
        return nullptr;
    uint64_t key = 0x48444E54u; // "HDNT"
    for (int i = 0; i < 16; ++i)
        key = mix(key, clut[i]);
    key = (key & ~0xFFull) | 0x28u; // (bit 0 set, as every ui2d texture key)
    auto it = s_textures.find(key);
    if (it != s_textures.end())
        return it->second;
    // coverage a -> palette position a / 17: between two entries, each channel in proportion
    uint32_t lut[256];
    coverageLut(clut, lut); // (port 2801: shared with FontJAP's)
    auto t = std::make_shared<Ps2xUi2DTexture>();
    t->key = key;
    t->hdFont = true;
    t->width = s_atlasW;
    t->height = s_atlasH;
    t->rgba.resize(s_atlas->size() * 4u);
    uint8_t *o = t->rgba.data();
    for (uint8_t a : *s_atlas)
    {
        std::memcpy(o, &lut[a], 4);
        o += 4;
    }
    if (s_textures.size() >= 4u)
        s_textures.clear();
    s_textures.emplace(key, t);
    return t;
}

void ps2xHdFontCount(uint32_t swapped, uint32_t missed)
{
    if (swapped)
        s_swapped.fetch_add(swapped, std::memory_order_relaxed);
    if (missed)
        s_missed.fetch_add(missed, std::memory_order_relaxed);
    const int64_t t = nowMs();
    int64_t at = s_logAt.load(std::memory_order_relaxed);
    if (at == 0)
    {
        s_logAt.compare_exchange_strong(at, t + 5000);
        return;
    }
    if (t < at || !s_logAt.compare_exchange_strong(at, t + 5000))
        return;
    const uint32_t s = s_swapped.exchange(0), m = s_missed.exchange(0);
    std::fprintf(ps2xDiagLog(), "[hdfont] last 5 s: %u letter triangles drawn HD, %u 4-bit 2D triangles not recognised (drawn as they are) (port 2800)\n", s, m);
}

void ps2xHdFontSyncPcAtlas()
{
    static bool s_swappedPc = false;
    static bool s_swappedJap7930 = false; // port 7930: FontJAP's HD letters in the overlay
    // port 10000: the game switched fonts (FontEUR <-> FontJAP while it runs): ps2x_game_font read the other one's
    // letters again (its own 1x atlas), so the HD atlas is laid on afresh, and the letter tables are looked at again
    static uint32_t s_switches10000 = 0;
    if (const uint32_t sw = ps2xfont::Switches10000(); sw != s_switches10000)
    {
        s_switches10000 = sw;
        s_swappedPc = false;
        s_swappedJap7930 = false;
        s_nextTableTry = 0;
        s_japNextTry = 0;
    }
    // port 10001: never FontEUR's HD letters while the game draws with FontJAP (line height 20): just after a switch to
    // Japanese FontEUR was still "drawn in the last 2 s", so its 137 letters were laid on FontJAP's and PC SETTINGS went
    // blank. PS2X_10001_OFF=1: as before.
    static const bool k10001 = [] { const char *e = std::getenv("PS2X_10001_OFF"); return !(e && *e && std::atoi(e) != 0); }();
    const bool want = eurActive() && !(k10001 && ps2xfont::Ready() && ps2xfont::LineHeight() == 20); // (port 2801: FontEUR's only)
    // port 7930 (Japanese as a game language): the game runs in Japanese, so the overlay's letters are FontJAP's
    // (ps2x_game_font found the font the game draws with: line height 20); with its HD atlas read (2801), the overlay
    // draws those, from the half-size copy. PS2X_7930_OFF=1: not done (the 1x letters, as before).
    static const bool kJap7930 = [] { const char *e = std::getenv("PS2X_7930_OFF"); return !(e && *e && std::atoi(e) != 0); }();
    const bool wantJap = kJap7930 && !want && s_mode.load(std::memory_order_relaxed) == 1 && ps2xfont::Ready() &&
                         ps2xfont::LineHeight() == 20 && s_japTableReady.load(std::memory_order_acquire) &&
                         s_japAtlasReady.load(std::memory_order_acquire);
    if (wantJap != s_swappedJap7930 && ps2xfont::Ready())
    {
        if (!wantJap)
        {
            ps2xfont::RestoreAtlas();
            s_swappedJap7930 = false;
        }
        else
        {
            std::vector<uint8_t> rgba;
            std::vector<ps2xfont::AtlasUv> uvs;
            int w = 0, h = 0;
            {
                std::lock_guard<std::mutex> lock(s_mutex);
                if (s_atlasJapHalf && s_atlasJapW > 0)
                {
                    w = s_atlasJapHalfW;
                    h = s_atlasJapHalfH;
                    rgba.resize(s_atlasJapHalf->size() * 4u, 255u);
                    for (size_t i = 0; i < s_atlasJapHalf->size(); ++i)
                        rgba[i * 4u + 3u] = (*s_atlasJapHalf)[i];
                }
            }
            if (w > 0)
            {
                for (const auto &kv : s_cellsJap) // (only written before s_japTableReady)
                    uvs.push_back(ps2xfont::AtlasUv{kv.first, kv.second.u0, kv.second.v0, kv.second.u1, kv.second.v1});
                ps2xfont::SetAtlas(rgba.data(), w, h, uvs, 4.0f);
                s_swappedJap7930 = true;
                std::fprintf(stderr, "[lang] port 7930: PC SETTINGS draws FontJAP's HD letters (%dx%d, %zu letters)\n", w, h, uvs.size());
            }
        }
        return;
    }
    if (s_swappedJap7930)
        return;
    if (want == s_swappedPc || !ps2xfont::Ready())
        return;
    if (!want)
    {
        ps2xfont::RestoreAtlas();
        s_swappedPc = false;
        return;
    }
    std::vector<uint8_t> rgba;
    std::vector<ps2xfont::AtlasUv> uvs;
    int w = 0, h = 0;
    float scale = 1.0f;
    {
        std::lock_guard<std::mutex> lock(s_mutex);
        if (!s_atlas)
            return;
        w = s_atlasW;
        h = s_atlasH;
        scale = s_scale;
        rgba.resize(s_atlas->size() * 4u, 255u);
        for (size_t i = 0; i < s_atlas->size(); ++i)
            rgba[i * 4u + 3u] = (*s_atlas)[i];
        for (const auto &kv : s_cells)
            uvs.push_back(ps2xfont::AtlasUv{kv.first, kv.second.u0, kv.second.v0, kv.second.u1, kv.second.v1});
    }
    ps2xfont::SetAtlas(rgba.data(), w, h, uvs, scale);
    s_swappedPc = true;
}

// ---------------------------------------------------------------------------------------------------------------
// port 2135's side (see the header)
uint16_t ps2xHdFontGlyphSnapUv(const uint8_t *rdram, uint32_t font, float u0, float v0)
{
    const uint32_t kRam = g_ps2xRamBytes9711; // port 9713: the window's part in use (was 32 MB, masked)
    if (!rdram)
        return 0xFFFFu;
    font = ps2xRamOff9711(font);
    if (font < 0x1000u || font + 0x298u > kRam)
        return 0xFFFFu;
    uint32_t slot = ps2xRamOff9711(rd32(rdram, font + 0x28Cu));
    for (int guard = 0; slot >= 0x1000u && slot + 0x14u <= kRam && guard < 4096; ++guard)
    {
        const uint32_t cell = ps2xRamOff9711(rd32(rdram, slot + 8u));
        if (cell >= 0x1000u && cell + 0x18u <= kRam)
        {
            float cu, cv;
            std::memcpy(&cu, rdram + cell + 8u, 4);
            std::memcpy(&cv, rdram + cell + 0xCu, 4);
            if (std::fabs(cu - u0) < 1e-5f && std::fabs(cv - v0) < 1e-5f)
            {
                const uint16_t code = rd16(rdram, cell);
                // (the code map has this cell for that code: the slot isn't stale)
                const uint32_t map = ps2xRamOff9711(rd32(rdram, font + 0x28u));
                if (map >= 0x1000u && map + code * 4u + 4u <= kRam && (ps2xRamOff9711(rd32(rdram, map + code * 4u))) == cell)
                    return code;
                return 0xFFFFu;
            }
        }
        slot = ps2xRamOff9711(rd32(rdram, slot + 0x10u));
    }
    return 0xFFFFu;
}

bool ps2xHdFontIsJap(uint32_t fontHeader) // port 2801
{
    return s_japTableReady.load(std::memory_order_acquire) && s_japSectionAt != 0u && (ps2xRamOff9711(fontHeader)) == s_japSectionAt;
}

bool ps2xHdFontLookupJap(uint16_t code, float outUv[4]) // port 2801
{
    if (s_mode.load(std::memory_order_relaxed) != 1 || !s_japTableReady.load(std::memory_order_acquire) ||
        !s_japAtlasReady.load(std::memory_order_acquire))
        return false;
    const auto it = s_cellsJap.find(code); // (only written before s_japTableReady)
    if (it == s_cellsJap.end())
        return false;
    outUv[0] = it->second.u0;
    outUv[1] = it->second.v0;
    outUv[2] = it->second.u1;
    outUv[3] = it->second.v1;
    return true;
}

bool ps2xHdFontIsEur(uint32_t fontHeader)
{
    return s_tableReady.load(std::memory_order_acquire) && s_sectionAt != 0u && (ps2xRamOff9711(fontHeader)) == s_sectionAt;
}

bool ps2xHdFontLookup(uint16_t code, bool isEur, float outUv[4])
{
    if (!isEur || s_mode.load(std::memory_order_relaxed) != 1)
        return false;
    std::lock_guard<std::mutex> lock(s_mutex);
    loadAtlasLocked();
    if (!s_atlas)
        return false;
    const auto it = s_cells.find(code);
    if (it == s_cells.end())
        return false;
    outUv[0] = it->second.u0;
    outUv[1] = it->second.v0;
    outUv[2] = it->second.u1;
    outUv[3] = it->second.v1;
    return true;
}

std::string ps2xUserDir(); // ps2_runtime.cpp (0112): sho.exe's folder (PS2X_HOME on Linux), ends with a separator
void ps2xModsReady13300();  // port 13300 (ps2x_disc_files.cpp)
extern "C" int ps2xMods13300Count(void);         // port 13300 (native/ps2x_mods_13300.c)
extern "C" const char *ps2xMods13300Dir(int i);
extern "C" const char *ps2xMods13300Id(int i);

// port 2806: gamedata\hd_fonts first, as gamedata\psp (port 3305); the old data\hd_fonts after
std::string ps2xHdFile(const std::string &rel, const char *tag)
{
    namespace fs = std::filesystem;
    std::error_code ec;
    struct Place
    {
        fs::path dir;
        const char *what;
    };
    std::vector<Place> places;
    // port 13303: each on mod's hd_fonts\ first, top mod first (mods\<mod>\hd_fonts\, the layout of gamedata\hd_fonts):
    // HD letters, word pictures, buttons, the CONTROLS drawing. PS2X_13303_OFF=1: the base game's places only
    static const bool off13303 = [] { const char *e = std::getenv("PS2X_13303_OFF"); return e && *e == '1'; }();
    ps2xModsReady13300();
    static const std::vector<std::string> s_what13303 = [] { // (the places' names, made once: the mods are read once)
        std::vector<std::string> v;
        for (int m = 0; m < ps2xMods13300Count(); ++m)
            v.push_back(std::string("mod ") + ps2xMods13300Id(m) + "'s hd_fonts (port 13303)");
        return v;
    }();
    for (int m = 0; !off13303 && m < static_cast<int>(s_what13303.size()); ++m)
    {
        const std::string d = ps2xMods13300Dir(m);
        places.push_back({fs::path(std::u8string(d.begin(), d.end())) / "hd_fonts", s_what13303[static_cast<size_t>(m)].c_str()});
    }
    places.push_back({fs::path(ps2xUserDir()) / "gamedata" / "hd_fonts", "gamedata\\hd_fonts"});
    if (!ps2IsoImage().empty())
    {
        const fs::path disc = ps2IsoImage().parent_path() / "hd_fonts";
        if (!fs::equivalent(disc, places.back().dir, ec)) // (port 13303: gamedata\hd_fonts is the last one so far)
            places.push_back({disc, "hd_fonts next to the disc image"});
    }
    const char *exe = app::GetApplicationDirectory(); // (ends with a separator)
    places.push_back({fs::path(exe ? exe : "") / "data" / "hd_fonts", "the old data\\hd_fonts (before port 2806)"});
    places.push_back({fs::path("data") / "hd_fonts", "the old data\\hd_fonts in the working folder (before port 2806)"});
    for (const Place &pl : places)
    {
        const fs::path f = pl.dir / fs::path(rel);
        if (!fs::is_regular_file(f, ec))
            continue;
        static std::mutex s_saidMutex;
        static std::set<std::string> s_said;
        const std::string key = std::string(tag ? tag : "") + "|" + pl.dir.string();
        std::lock_guard<std::mutex> lock(s_saidMutex);
        if (s_said.insert(key).second)
            std::fprintf(stderr, "%s HD files from %s: %s (port 2806)\n", tag ? tag : "[hd]", pl.what, pl.dir.string().c_str());
        return f.string();
    }
    return std::string();
}

// port 7951 (12-10: "apply the new fonts to the rest of the menus, they aren't there"): every run since the
// SDL3 switch logged "0 letter triangles drawn HD": 2800's match by texels needs the quad's uvs on whole texels, and
// the glyph cache's uvs (FontDrawLine 0x215088 writes the glyph's +8..+0x14 as they are) aren't, so no letter was ever
// found and the game's own letters were drawn (also 7950's new ones never showed). Now the letter is found by the
// cache's own slot: the call's first u v are the glyph's, ps2xHdFontGlyphSnapUv walks the font's slot list (+0x28C)
// and checks the code map (+0x28). If the slot list has no match, the font's code map is read for the letters the
// atlas has (FontEUR 137, FontJAP 1,285). PS2X_7951_OFF=1: 2800's texel match only (as before).
namespace
{
    uint16_t codeByMap7951(const uint8_t *rdram, uint32_t font, float u0, float v0, bool jap)
    {
        const uint32_t kRam = g_ps2xRamBytes9711; // port 9713: the window's part in use (was 32 MB, masked)
        const uint32_t map = ps2xRamOff9711(rd32(rdram, font + 0x28u));
        const uint32_t maxCode = rd16(rdram, font + 0x2Cu);
        if (map < 0x1000u || map >= kRam)
            return 0xFFFFu;
        const auto &cells = jap ? s_cellsJap : s_cells; // (written before the ready flags; read only here)
        for (const auto &kv : cells)
        {
            const uint32_t c = kv.first;
            if (c > maxCode || map + c * 4u + 4u > kRam)
                continue;
            const uint32_t glyph = ps2xRamOff9711(rd32(rdram, map + c * 4u));
            if (glyph < 0x1000u || glyph + 0x18u > kRam)
                continue;
            float gu, gv;
            std::memcpy(&gu, rdram + glyph + 8u, 4);
            std::memcpy(&gv, rdram + glyph + 0xCu, 4);
            if (std::fabs(gu - u0) < 1e-5f && std::fabs(gv - v0) < 1e-5f)
                return static_cast<uint16_t>(c);
        }
        return 0xFFFFu;
    }
    std::atomic<uint32_t> s_bySlot7951{0}, s_byTexel7951{0}, s_miss7951{0};
    // port 7952: the call's four corners are exactly the glyph's box (code map entry c of the font)
    std::atomic<uint32_t> s_boxOff7952{0}, s_otherRaster7952{0};
    std::atomic<uint32_t> s_cut7953{0};
    thread_local float t_texH7954 = 0.0f; // port 7954: the last letter picked by slot: its height in glyph cache texels // port 7953: letters cut at a text box edge, drawn from the atlas
    // port 7953: 0 not the glyph's, 1 exactly its box, 2 inside its box (a letter the game cut at a text box's edge:
    // the uvs cut with it); g = the glyph's u0 v0 u1 v1, q = the quad's
    int glyphBox7953(const uint8_t *rdram, uint32_t font, uint16_t c, const float uv[4][2], float g[4], float q[4]);
    bool glyphBoxIs7952(const uint8_t *rdram, uint32_t font, uint16_t c, const float uv[4][2])
    {
        float g[4], q[4];
        return glyphBox7953(rdram, font, c, uv, g, q) == 1;
    }
    int glyphBox7953(const uint8_t *rdram, uint32_t font, uint16_t c, const float uv[4][2], float g[4], float q[4])
    {
        const uint32_t kRam = g_ps2xRamBytes9711; // port 9713: the window's part in use (was 32 MB, masked)
        const uint32_t map = ps2xRamOff9711(rd32(rdram, font + 0x28u));
        if (map < 0x1000u || map + c * 4u + 4u > kRam)
            return false;
        const uint32_t glyph = ps2xRamOff9711(rd32(rdram, map + c * 4u));
        if (glyph < 0x1000u || glyph + 0x18u > kRam)
            return 0;
        std::memcpy(g, rdram + glyph + 8u, 16); // u0 v0 u1 v1
        if (!(g[2] > g[0]) || !(g[3] > g[1]))
            return 0;
        float u0 = 1e9f, u1 = -1e9f, v0 = 1e9f, v1 = -1e9f;
        for (int k = 0; k < 4; ++k)
        {
            u0 = std::min(u0, uv[k][0]);
            u1 = std::max(u1, uv[k][0]);
            v0 = std::min(v0, uv[k][1]);
            v1 = std::max(v1, uv[k][1]);
        }
        q[0] = u0;
        q[1] = v0;
        q[2] = u1;
        q[3] = v1;
        const float eps = 1e-5f;
        if (std::fabs(u0 - g[0]) < eps && std::fabs(v0 - g[1]) < eps && std::fabs(u1 - g[2]) < eps && std::fabs(v1 - g[3]) < eps)
            return 1;
        if (u0 >= g[0] - eps && v0 >= g[1] - eps && u1 <= g[2] + eps && v1 <= g[3] + eps && u1 > u0 && v1 > v0)
            return 2;
        return 0;
    }
    std::atomic<int64_t> s_log7951{0};
} // namespace

bool ps2xHdFontPickBySlot7951(const uint8_t *rdram, uint32_t raster, const float uv[4][2], float outUv[4][2], int &atlas,
                              uint16_t &code)
{
    if (!rdram || s_mode.load(std::memory_order_relaxed) != 1)
        return false;
    FontSeen fonts[4];
    uint32_t ramSize = 0;
    {
        std::lock_guard<std::mutex> lock(s_mutex);
        for (int i = 0; i < 4; ++i)
            fonts[i] = s_fonts[i];
        ramSize = s_ramSize;
    }
    if (ramSize == 0u)
        return false;
    // the quad's first corner is the glyph's (u0, v0) as FontDrawLine wrote it
    const float u0 = uv[0][0], v0 = uv[0][1];
    const uint32_t r = ps2xRamOff9711(raster); // (port 10001)
    static const bool k7952 = [] { const char *e = std::getenv("PS2X_7952_OFF"); return !(e && *e && std::atoi(e) != 0); }();
    // port 7952: the font whose glyph cache raster the call draws with first; another font only with the exact glyph
    // box (below), counted in the log
    const int passes = 2;
    for (int pass = 0; pass < passes; ++pass)
        for (const FontSeen &f : fonts)
        {
            if (f.font == 0u || (pass == 0) != (f.raster == r))
                continue;
            const bool jap = f.jap;
            if (jap ? !(s_japTableReady.load(std::memory_order_acquire) && s_japAtlasReady.load(std::memory_order_acquire))
                    : !(f.eur && s_tableReady.load(std::memory_order_acquire)))
                continue;
            uint16_t c = ps2xHdFontGlyphSnapUv(rdram, f.font, u0, v0);
            if (c == 0xFFFFu)
                c = codeByMap7951(rdram, f.font, u0, v0, jap);
            if (c == 0xFFFFu)
                continue;
            // port 7952 (12-10: 7951 "messed up everything in the menus, including the main menu"): a quad is
            // a letter only if its WHOLE uv box is that glyph's (+8 u0, +0xC v0, +0x10 u1, +0x14 v1 as FontDrawLine
            // writes them) and, when the call's raster is known, it is that font's glyph cache. 7951 matched the first
            // corner alone and also tried fonts whose raster wasn't the call's, so any picture starting at u v 0 0
            // (main menu words, boxes, backdrops, buttons) took the letter cached at 0 0.
            float gb[4] = {}, qb[4] = {uv[0][1], uv[0][1], uv[0][1], uv[0][1]};
            const int box = k7952 ? glyphBox7953(rdram, f.font, c, uv, gb, qb) : 1;
            static const bool k7953 = [] { const char *e = std::getenv("PS2X_7953_OFF"); return !(e && *e && std::atoi(e) != 0); }();
            if (box == 0 || (box == 2 && !k7953))
            {
                ++s_boxOff7952;
                static std::atomic<int> s_saidOff{0};
                if (s_saidOff.fetch_add(1) < 8)
                    std::fprintf(stderr, "[hdfont] port 7953: quad turned down for U+%04X: its uv box %.5f %.5f %.5f %.5f, the glyph's %.5f %.5f %.5f %.5f\n",
                                 c, qb[0], qb[1], qb[2], qb[3], gb[0], gb[1], gb[2], gb[3]);
                continue;
            }
            if (box == 2)
            {
                // port 7953: a cut letter: each corner's place in the glyph's box, in the atlas cell
                float cell[4];
                if (!(jap ? ps2xHdFontLookupJap(c, cell) : ps2xHdFontLookup(c, true, cell)))
                    continue;
                for (int k = 0; k < 4; ++k)
                {
                    outUv[k][0] = cell[0] + (uv[k][0] - gb[0]) / (gb[2] - gb[0]) * (cell[2] - cell[0]);
                    outUv[k][1] = cell[1] + (uv[k][1] - gb[1]) / (gb[3] - gb[1]) * (cell[3] - cell[1]);
                }
                ++s_cut7953;
            }
            else if (!ps2xHdFontSwapQuadAtlas(c, jap ? 1 : 0, uv, outUv))
                continue;
            if (pass == 1)
                ++s_otherRaster7952;
            atlas = jap ? 1 : 0;
            code = c;
            t_texH7954 = (qb[3] - qb[1]) * static_cast<float>(f.h); // port 7954: the quad's height in glyph cache texels
            static std::atomic<bool> s_saidFirst{false};
            if (!s_saidFirst.exchange(true))
                std::fprintf(stderr, "[hdfont] port 7951: first letter found by the glyph cache's slot: U+%04X of font 0x%X (%s) (PS2X_7951_OFF=1 = texels only)\n",
                             c, f.font, jap ? "FontJAP" : "FontEUR");
            return true;
        }
    static std::atomic<int> s_saidMiss{0};
    if (s_saidMiss.fetch_add(1) < 5)
        std::fprintf(stderr, "[hdfont] port 7951: a letter quad not found (raster 0x%X, u v %.6f %.6f; fonts seen 0x%X/0x%X 0x%X/0x%X)\n",
                     raster, u0, v0, fonts[0].font, fonts[0].raster, fonts[1].font, fonts[1].raster);
    return false;
}

void ps2xHdFontPickCount7951(int how)
{
    (how == 1 ? s_bySlot7951 : how == 2 ? s_byTexel7951 : s_miss7951).fetch_add(1, std::memory_order_relaxed);
    const int64_t t = nowMs();
    int64_t at = s_log7951.load(std::memory_order_relaxed);
    if (at == 0)
    {
        s_log7951.compare_exchange_strong(at, t + 5000);
        return;
    }
    if (t < at || !s_log7951.compare_exchange_strong(at, t + 5000))
        return;
    const uint32_t a = s_bySlot7951.exchange(0), b = s_byTexel7951.exchange(0), m = s_miss7951.exchange(0);
    const uint32_t off = s_boxOff7952.exchange(0), other = s_otherRaster7952.exchange(0), cut = s_cut7953.exchange(0);
    std::fprintf(ps2xDiagLog(), "[hdfont] port 7951: last 5 s: %u letters drawn from the atlas (%u found by cache slot, %u by texels), %u quads not letters; port 7952: %u turned down (box not the glyph's), %u from another font's raster; port 7953: %u cut letters\n",
                 a + b, a, b, m, off, other, cut);
}

// port 7954 (12-10, card: "Medium for small text only"): FontEUR's letters drawn small (Options and other menus'
// TEXTBOXes at textsize 12-13 of the font's 22, dark ink on paper) come from a second atlas, font_eur_new_small.png
// (Spectral Medium, the same cells as font_eur_new.txt: the cells follow the game's letter boxes, not the font), and
// big ones (load / save / memory card boxes) keep font_eur_new.png (Spectral Light). Small = the quad's height on
// screen / its height in glyph cache texels below 0.62 (PS2X_7954_SMALL=<ratio> moves it; the first sizes seen are
// logged as "[hdfont] port 7954: letters drawn at N"). PS2X_7954_OFF=1 or no font_eur_new_small.png: Light for all.
namespace
{
    std::mutex s_small7954Mutex;
    bool s_small7954Tried = false;
    std::shared_ptr<const std::vector<uint8_t>> s_small7954;
    std::unordered_map<uint64_t, std::shared_ptr<const Ps2xUi2DTexture>> s_smallTex7954;
    float small7954Limit()
    {
        static const float v = []
        {
            const char *e = std::getenv("PS2X_7954_SMALL");
            const float f = e && *e ? static_cast<float>(std::atof(e)) : 0.0f;
            return f > 0.0f ? f : 0.62f;
        }();
        return v;
    }
    // under s_small7954Mutex; the main atlas (s_atlasW / s_atlasH) already read
    void loadSmall7954Locked(int w, int h)
    {
        if (s_small7954Tried)
            return;
        s_small7954Tried = true;
        const std::string png = ps2xHdFile("font_eur_new_small.png", "[hdfont]");
        if (png.empty())
        {
            std::fprintf(stderr, "[hdfont] port 7954: font_eur_new_small.png not found in gamedata\\hd_fonts: small letters stay Light\n");
            return;
        }
        gfx::Image img = gfx::LoadImage(png.c_str());
        if (!img.data || img.width != w || img.height != h)
        {
            std::fprintf(stderr, "[hdfont] port 7954: %s didn't load or isn't %dx%d (it is %dx%d): small letters stay Light\n", png.c_str(), w, h,
                         img.width, img.height);
            if (img.data)
                gfx::UnloadImage(img);
            return;
        }
        gfx::ImageFormat(&img, gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
        const uint8_t *p = static_cast<const uint8_t *>(img.data);
        const size_t n = static_cast<size_t>(w) * static_cast<size_t>(h);
        bool hasAlpha = false;
        for (size_t i = 0; i < n && !hasAlpha; ++i)
            hasAlpha = p[i * 4u + 3u] != 255u;
        auto a = std::make_shared<std::vector<uint8_t>>(n);
        for (size_t i = 0; i < n; ++i)
            (*a)[i] = hasAlpha ? p[i * 4u + 3u] : p[i * 4u];
        gfx::UnloadImage(img);
        s_small7954 = a;
        std::fprintf(stderr, "[hdfont] port 7954: small letters' atlas loaded: %s (%dx%d), used below %.2f screen units a texel\n", png.c_str(), w, h,
                     small7954Limit());
    }
} // namespace

namespace
{
std::shared_ptr<const Ps2xUi2DTexture> smallTexture7955(const uint32_t clut[16], bool colour9206 = false); // port 7955 (port 9206: colour)
} // namespace

std::shared_ptr<const Ps2xUi2DTexture> ps2xHdFontTextureSmall7954(const uint32_t clut[16], float quadScreenH)
{
    static const bool on = [] { const char *e = std::getenv("PS2X_7954_OFF"); return !(e && *e && std::atoi(e) != 0); }();
    const float texH = t_texH7954;
    if (!on || !(texH > 0.0f) || !(quadScreenH > 0.0f))
        return nullptr;
    const float ratio = quadScreenH / texH;
    {
        static std::mutex s_seenM;
        static std::set<int> s_seen;
        std::lock_guard<std::mutex> lock(s_seenM);
        const int k = static_cast<int>(std::lround(ratio * 100.0f));
        if (s_seen.size() < 16u && s_seen.insert(k).second)
            std::fprintf(stderr, "[hdfont] port 7954: letters drawn at %.2f screen units a texel (%s)\n", ratio,
                         ratio < small7954Limit() ? "small: Medium" : "big: Light");
    }
    if (!(ratio < small7954Limit()))
        return nullptr;
    return smallTexture7955(clut);
}

namespace
{
// port 7955: the dark-ink atlas's texture (font_eur_new_small.png) in this palette
std::shared_ptr<const Ps2xUi2DTexture> smallTexture7955(const uint32_t clut[16], bool colour9206)
{
    int w = 0, h = 0;
    {
        std::lock_guard<std::mutex> lock(s_mutex);
        loadAtlasLocked();
        if (!s_atlas)
            return nullptr;
        w = s_atlasW;
        h = s_atlasH;
    }
    std::lock_guard<std::mutex> lock(s_small7954Mutex);
    loadSmall7954Locked(w, h);
    if (!s_small7954)
        return nullptr;
    uint64_t key = 0x534D4C4Cu; // "SMLL"
    for (int i = 0; i < 16; ++i)
        key = mix(key, clut[i]);
    key = (key & ~0xFFull) | 0x29u; // (bit 0 set, as every ui2d texture key)
    // port 7956 (12-10: "The text looks transparent on that menu"): the game's own 4-bit letters on a paper page
    // are drawn almost all edge texels, whose palette colour is near 0, so ink x texture comes out BLACK and solid; the
    // atlas's letters are mostly full-coverage texels (white x the dark ink = a mid grey) with see-through edges once
    // shrunk. Now the dark-ink atlas keeps its coverage as the letter's alpha only and its colour at the palette's first
    // step (0x11, as the game's edge texels): black, solid letters, soft edges. PS2X_7956_OFF=1: 7955's grey letters
    static const bool on7956 = [] {
        const char *e = std::getenv("PS2X_7956_OFF");
        const bool on = !(e && *e && std::atoi(e) != 0);
        std::fprintf(stderr, "[hdfont] port 7956: dark-ink letters %s\n", on ? "black (coverage as alpha only)" : "off: 7955's grey letters");
        return on;
    }();
    const bool black7956 = on7956 && !colour9206; // port 9206: a coloured ink keeps 7955's letters (white x the ink)
    if (black7956)
        key ^= 0x7956ull << 16; // (its own texture: low byte kept)
    auto it = s_smallTex7954.find(key);
    if (it != s_smallTex7954.end())
        return it->second;
    uint32_t lut[256];
    coverageLut(clut, lut);
    if (black7956)
    {
        for (int a = 0; a < 256; ++a)
        {
            const float f = static_cast<float>(a) / 255.0f;
            uint32_t c = 0;
            for (int ch = 0; ch < 4; ++ch)
                c |= static_cast<uint32_t>(std::clamp(std::lround(static_cast<float>((clut[1] >> (8 * ch)) & 0xFFu) * f), 0L, 255L)) << (8 * ch);
            lut[a] = c;
        }
    }
    auto t = std::make_shared<Ps2xUi2DTexture>();
    t->key = key;
    t->hdFont = true;
    t->width = w;
    t->height = h;
    t->rgba.resize(s_small7954->size() * 4u);
    uint8_t *o = t->rgba.data();
    for (uint8_t a : *s_small7954)
    {
        std::memcpy(o, &lut[a], 4);
        o += 4;
    }
    if (s_smallTex7954.size() >= 4u)
        s_smallTex7954.clear();
    s_smallTex7954.emplace(key, t);
    return t;
}
} // namespace

// port 7955 (12-10, screenshot of Options: "this page should have black text and be closer together"): the
// dark-ink atlas is picked by the letter's INK, not its size (7954's size test put Options' letters on the Light side):
// a letter drawn in dark ink (Options, Extra Options, the other paper pages: grey 0x20 and red 0x7F ink) uses
// font_eur_new_small.png, now Spectral SemiBold, darker, each letter about 18% wider than the game letter's own ink
// span (the game's word spacing is wide; wider letters close the gaps without moving them). Light text (white in the
// save / memory card boxes) keeps font_eur_new.png. Dark = 0.3 r + 0.59 g + 0.11 b of the quad's colour below 64
// (the game's 0..255 scale; PS2X_7955_DARK=<n> moves it; the first values seen are logged). PS2X_7955_OFF=1: 7954's
// size test.
std::shared_ptr<const Ps2xUi2DTexture> ps2xHdFontTextureInk7955(const uint32_t clut[16], float lum)
{
    static const float limit = []
    {
        const char *e = std::getenv("PS2X_7955_DARK");
        const float f = e && *e ? static_cast<float>(std::atof(e)) : 0.0f;
        return f > 0.0f ? f : 64.0f;
    }();
    {
        static std::mutex s_seenM;
        static std::set<int> s_seen;
        std::lock_guard<std::mutex> lock(s_seenM);
        const int k = static_cast<int>(std::lround(lum));
        if (s_seen.size() < 16u && s_seen.insert(k).second)
            std::fprintf(stderr, "[hdfont] port 7955: letters drawn in ink %d (%s)\n", k, lum < limit ? "dark: SemiBold atlas" : "light: Light atlas");
    }
    if (!(lum < limit))
        return nullptr;
    return smallTexture7955(clut);
}

// port 9206 (12-17, on 9205: "make sure the new text that has been colored remains the same font style, boldness
// size"): 9205 put dark coloured letters on the Light atlas (font_eur_new.png, Spectral Light), but the text around
// them on the same page is on the dark-ink atlas (font_eur_new_small.png, SemiBold, 18% wider), so the coloured words
// came out thinner and narrower. Now they use the same dark-ink atlas as their neighbours, drawn as 7955 drew it
// (white letters x the ink: the game's colour) instead of 7956's black
std::shared_ptr<const Ps2xUi2DTexture> ps2xHdFontTextureInkColour9206(const uint32_t clut[16])
{
    return smallTexture7955(clut, true);
}

bool ps2xHdFontSwapQuad(uint16_t code, bool isEur, const float uv[4][2], float outUv[4][2])
{
    return ps2xHdFontSwapQuadAtlas(code, isEur ? 0 : -1, uv, outUv);
}

bool ps2xHdFontSwapQuadAtlas(uint16_t code, int atlas, const float uv[4][2], float outUv[4][2]) // port 2801
{
    float c[4];
    if (!(atlas == 1 ? ps2xHdFontLookupJap(code, c) : ps2xHdFontLookup(code, atlas == 0, c)))
        return false;
    float u0 = 1e9f, u1 = -1e9f, v0 = 1e9f, v1 = -1e9f;
    for (int k = 0; k < 4; ++k)
    {
        u0 = std::min(u0, uv[k][0]);
        u1 = std::max(u1, uv[k][0]);
        v0 = std::min(v0, uv[k][1]);
        v1 = std::max(v1, uv[k][1]);
    }
    if (!(u1 > u0) || !(v1 > v0))
        return false;
    for (int k = 0; k < 4; ++k)
    {
        outUv[k][0] = c[0] + (uv[k][0] - u0) / (u1 - u0) * (c[2] - c[0]);
        outUv[k][1] = c[1] + (uv[k][1] - v0) / (v1 - v0) * (c[3] - c[1]);
    }
    return true;
}
