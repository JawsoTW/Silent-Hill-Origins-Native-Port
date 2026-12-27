// port 2802: HD pictures in place of the game's own textures (see ps2x_hd_pics.h)
#include "ps2x_mem_5900.h" // sho port 5902
#include "ps2x_hd_pics.h"
#include "ps2x_hd_font.h"
#include "runtime/ps2x_ui2d.h"
#include "runtime/ps2_iso.h" // port 2810
#include "native/ps2x_lang_10000.h" // port 10000: Japanese switched while the game runs
#include "runtime/ps2_memory_constants.h" // port 10001: ps2xRamOff9711 (the memory window)

#include "gfx/ps2x_gfx.h" // port 6610: all drawing goes through the drawing layer
#include "platform/ps2x_app.h" // port 6610: window, input, clock and sound device (raylib is behind these two now)
int ps2xButtonIconsChosen7200(); // port 7200 (ps2_runtime.cpp): the BUTTON ICONS set picked
bool ps2xButtonIconsAuto7911(); // port 7911 (ps2_runtime.cpp): BUTTON ICONS = AUTO
namespace gfx = ps2x::gfx;
namespace app = ps2x::app;

#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>
#if __has_include(<SDL3/SDL_keyboard.h>) // port 7912: which character a key has on the player's own keyboard layout
#include <SDL3/SDL_keyboard.h>
#define PS2X_KEYS_LAYOUT_7912 1
#endif

std::string ps2xUserDir();                         // ps2_runtime.cpp (0112): sho.exe's folder (port 3402: controls.ini)
bool ps2xMenuPromptKey8608(const std::string &action, std::string &key); // ps2x_mouse_menu.cpp (port 8608)
extern std::atomic<int> g_ps2xLastInput3402;       // ps2_pad.cpp (port 3402): 1 = the keyboard / mouse was pressed last

namespace
{
    int64_t nowMs()
    {
        return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }

    // FNV-1a, 64 bit
    constexpr uint64_t kFnv0 = 0xCBF29CE484222325ull;
    uint64_t fnv(uint64_t h, const uint8_t *p, size_t n)
    {
        for (size_t i = 0; i < n; ++i)
            h = (h ^ p[i]) * 0x100000001B3ull;
        return h;
    }
    uint64_t fnvU32(uint64_t h, uint32_t v)
    {
        uint8_t b[4];
        std::memcpy(b, &v, 4);
        return fnv(h, b, 4);
    }

    // ------------------------------------------------------------------------- the main menu's words (HD FONTS)
    // The 24 pictures as decoded from the disc (hd_fonts/main_menu/orig, alpha there doubled: 255 = the PS2's 0x80):
    // hash of w, h (u32 each) then every texel's r g b a, and of w, h then the alphas alone, a in the GS's scale (0..0x80)
    struct MenuPic
    {
        const char *name;
        int w, h;
        uint64_t full, alpha;
    };
    const MenuPic kMenuPics[] = {
        {"Eng_main_menu_but_1", 128, 32, 0x93C9006426101F84ull, 0x5239BBC3662FAF3Eull},
        {"Eng_main_menu_but_2", 128, 32, 0x4C9DF46D06701E6Cull, 0x6F805F8F39ADA6B1ull},
        {"Eng_main_menu_but_3", 128, 32, 0x9101ACAE0C366A81ull, 0x37CDB709B057157Full},
        {"Eng_main_menu_but_4", 64, 32, 0x7BC328A55D11A056ull, 0x275307CD6533B37Full},
        {"Fre_main_menu_but_1", 128, 32, 0xB1076F5BA98FF493ull, 0x440A8FCB45585AEBull},
        {"Fre_main_menu_but_2", 256, 32, 0x6C96069EF32D5F84ull, 0x335735087CB2DD41ull},
        {"Fre_main_menu_but_3", 256, 32, 0xC7C68E65FED13AFDull, 0x9830EB3E5A4437FDull},
        {"Fre_main_menu_but_4", 128, 32, 0x7CC474F55330901Full, 0xEB243DD487DFB029ull},
        {"Ger_main_menu_but_1", 128, 32, 0x2D6B3B0BA35E6D30ull, 0x8050A1D4463F737Dull},
        {"Ger_main_menu_but_2", 256, 32, 0xC4E51F61061F6CBBull, 0xA05CC7BCFC1211CBull},
        {"Ger_main_menu_but_3", 256, 32, 0x5056CB43FF1719F2ull, 0x899511C2B36479FAull},
        {"Ger_main_menu_but_4", 128, 32, 0x63B9729951961D6Dull, 0xC1FEF206C949BD14ull},
        {"Ita_main_menu_but_1", 128, 32, 0x3ED46EC8D038DB58ull, 0x649CB2C1BEAC0C48ull},
        {"Ita_main_menu_but_2", 256, 32, 0x8FD07A0F67291F20ull, 0x654DBF20D0A1B1C9ull},
        {"Ita_main_menu_but_3", 256, 32, 0x81F05893A8F23DBFull, 0x612E1A813E69BDBBull},
        {"Ita_main_menu_but_4", 128, 32, 0xFB0EB9304D6A1E54ull, 0x7205A3F94088F227ull},
        {"Jap_main_menu_but_1", 256, 32, 0x69C88C34DA8F53B2ull, 0xBA1EC052F28C625Dull},
        {"Jap_main_menu_but_2", 256, 32, 0xC3CF35E18E46788Aull, 0xF4EFADCF43F78C64ull},
        {"Jap_main_menu_but_3", 256, 32, 0x8FD694BF1748C465ull, 0x205FAA7AD8C702C9ull},
        {"Jap_main_menu_but_4", 128, 32, 0x88CF966BC2D1C539ull, 0x3C5F90016AD06CD1ull},
        {"Spa_main_menu_but_1", 128, 32, 0x95D9F703ABFDEB3Dull, 0x996191455922FB56ull},
        {"Spa_main_menu_but_2", 256, 32, 0xFDB258A9AAF4DEEFull, 0x3572CB9DAB0F4CDAull},
        {"Spa_main_menu_but_3", 256, 32, 0xB98CCA1AFAB97B20ull, 0x12B1E42A193181E9ull},
        {"Spa_main_menu_but_4", 128, 32, 0xF63BC34DD7FADEEBull, 0xA806958D312E44D0ull},
    };
    constexpr int kNumMenuPics = static_cast<int>(sizeof(kMenuPics) / sizeof(kMenuPics[0]));

    // ------------------------------------------------------------------ port 2810: the main menu's words from the disc
    // 11-25: no game pictures ship with the PC files. The 24 pictures above, at the game's own size, are what port
    // 3066 draws while HD FONTS is off and the language has changed while the game runs (the game loads only its first
    // language's LocaleUI). They are read from the disc's SH.ARC while the game runs: LocaleUI<Lang> is a zlib'd asset
    // stream holding a texture dictionary with main_menu_but_1..4 (PS2 native, 8-bit, swizzled; decoded as
    // tools\psp and sho_icons.py do). Read once, on a thread of its own, the first time a main menu word is recognised
    // with HD FONTS off, or when one is first needed; kept in memory. A picture is used only when it comes out exactly
    // as the game's own (kMenuPics' hash of every texel). Nothing read: the words change language at the next start.
    struct DiscWords
    {
        std::mutex m;
        std::condition_variable cv;
        int state = 0;                           // 0 not started, 1 reading, 2 done (what could be read is in rgba)
        std::vector<uint8_t> rgba[kNumMenuPics]; // as GS memory holds it (alpha 0x80 = opaque); empty: not read
        bool said[kNumMenuPics] = {};
    };
    DiscWords &discWords()
    {
        static DiscWords *d = new DiscWords; // (never freed: the reading thread may still run at exit)
        return *d;
    }

    uint32_t rdU32(const uint8_t *p)
    {
        return static_cast<uint32_t>(p[0]) | static_cast<uint32_t>(p[1]) << 8 | static_cast<uint32_t>(p[2]) << 16 | static_cast<uint32_t>(p[3]) << 24;
    }

    struct RwChunk
    {
        uint32_t id;
        size_t s, e; // its contents: b[s, e)
    };
    // the RenderWare chunks in b[s, e) (12-byte headers: id, size, version); stops at one that doesn't fit
    std::vector<RwChunk> rwChunks(const std::vector<uint8_t> &b, size_t s, size_t e)
    {
        std::vector<RwChunk> out;
        e = std::min(e, b.size());
        while (s + 12u <= e)
        {
            const uint32_t id = rdU32(&b[s]), size = rdU32(&b[s + 4u]);
            if (size > e - s - 12u)
                break;
            out.push_back({id, s + 12u, s + 12u + size});
            s += 12u + size;
        }
        return out;
    }

    // where the 8-bit texel (x, y) of a swizzled PS2 picture 2^logw wide is (tools\psp's unswizzle8)
    size_t swizzled8(int x, int y, int logw)
    {
        const int y1 = (y >> 1) & 1, y2 = (y >> 2) & 1;
        x ^= (y1 ^ y2) << 2;
        const int nx = (x & 7) | ((x >> 1) & ~7), ny = (y & 1) | ((y >> 1) & ~1);
        const size_t i = static_cast<size_t>((y1 | ((x >> 3) & 1) << 1) | nx << 2 | ny << (logw + 1));
        return (static_cast<size_t>(y & ~3) << logw) + (i & ((static_cast<size_t>(1) << (logw + 2)) - 1u));
    }

    // LocaleUI<Lang> (inflated): its main_menu_but_1..4 into out[base + 0..3], each only if it is exactly the game's
    int discLocaleWords(const std::vector<uint8_t> &d, int base, std::vector<uint8_t> *out)
    {
        int n = 0;
        for (const RwChunk &asset : rwChunks(d, 0, d.size()))
        {
            if (asset.id != 0x716u || asset.e - asset.s < 4u)
                continue;
            const size_t txd = asset.s + rdU32(&d[asset.s]) + 8u; // (the asset's header, then its RenderWare data)
            if (txd + 12u > asset.e || rdU32(&d[txd]) != 0x16u)
                continue;
            for (const RwChunk &tex : rwChunks(d, txd + 12u, std::min<size_t>(asset.e, txd + 12u + rdU32(&d[txd + 4u]))))
            {
                if (tex.id != 0x15u)
                    continue;
                const std::vector<RwChunk> ch = rwChunks(d, tex.s, tex.e);
                if (ch.size() < 4u || ch[0].e - ch[0].s < 4u || std::memcmp(&d[ch[0].s], "PS2", 4) != 0)
                    continue;
                std::string name(reinterpret_cast<const char *>(d.data() + ch[1].s), ch[1].e - ch[1].s);
                name = name.substr(0, name.find('\0'));
                std::transform(name.begin(), name.end(), name.begin(), [](char c) { return static_cast<char>(std::tolower(static_cast<unsigned char>(c))); });
                if (name.size() != 15u || name.compare(0, 14, "main_menu_but_") != 0 || name[14] < '1' || name[14] > '4')
                    continue;
                const int k = base + (name[14] - '1');
                const std::vector<RwChunk> sub = rwChunks(d, ch[3].s, ch[3].e);
                if (sub.size() < 2u || sub[0].e - sub[0].s != 64u)
                    continue;
                const int w = static_cast<int>(rdU32(&d[sub[0].s])), h = static_cast<int>(rdU32(&d[sub[0].s + 4u]));
                const uint32_t depth = rdU32(&d[sub[0].s + 8u]), fmt = rdU32(&d[sub[0].s + 12u]) & 0xFFFFu;
                const uint32_t pixSize = rdU32(&d[sub[0].s + 48u]), palSize = rdU32(&d[sub[0].s + 52u]);
                if (w != kMenuPics[k].w || h != kMenuPics[k].h || depth != 8u || (fmt != 0x4504u && fmt != 0x2504u) || pixSize < 80u ||
                    palSize < 80u + 1024u || sub[1].s + static_cast<size_t>(pixSize) + palSize > sub[1].e)
                    continue;
                const uint8_t *pix = d.data() + sub[1].s + 80u, *pal = d.data() + sub[1].s + pixSize + 80u;
                const size_t pixN = pixSize - 80u;
                int logw = 0;
                while ((1 << logw) < w)
                    ++logw;
                std::vector<uint8_t> rgba(static_cast<size_t>(w) * h * 4u);
                uint64_t full = fnvU32(fnvU32(kFnv0, static_cast<uint32_t>(w)), static_cast<uint32_t>(h));
                for (int y = 0; y < h; ++y)
                    for (int x = 0; x < w; ++x)
                    {
                        const size_t at = swizzled8(x, y, logw);
                        int c = at < pixN ? pix[at] : 0;
                        if ((c & 0x18) == 0x08 || (c & 0x18) == 0x10) // (the palette's CSM1 order)
                            c ^= 0x18;
                        uint8_t *o = &rgba[(static_cast<size_t>(y) * w + x) * 4u];
                        std::memcpy(o, pal + c * 4, 4);
                        const uint8_t px[4] = {o[0], o[1], o[2], std::min<uint8_t>(o[3], 0x80u)};
                        full = fnv(full, px, 4);
                    }
                if (full != kMenuPics[k].full)
                {
                    std::fprintf(stderr, "[hdpic] %s on the disc isn't the picture the game draws (hash %016llX): not used (port 2810)\n",
                                 kMenuPics[k].name, static_cast<unsigned long long>(full));
                    continue;
                }
                if (out[k].empty())
                    ++n;
                out[k] = std::move(rgba);
            }
        }
        return n;
    }

    // the reading thread: SH.ARC's six LocaleUI<Lang>, read the way the game's files are (ps2_iso.cpp: PS2X_ISO's image)
    void readDiscWords()
    {
        std::vector<uint8_t> got[kNumMenuPics];
        int n = 0;
        const int64_t t0 = nowMs();
        std::string why;
        Ps2IsoEntry arc;
        auto read = [&arc](uint64_t at, size_t bytes, std::vector<uint8_t> &to)
        {
            to.assign(bytes, 0u);
            size_t r = 0;
            return at + bytes <= arc.size && ps2IsoRead(static_cast<uint64_t>(arc.lbn) * 2048u + at, to.data(), bytes, &r) && r == bytes;
        };
        std::vector<uint8_t> hdr, table, names;
        if (!ps2IsoEnabled())
            why = "no disc image";
        else if (!ps2IsoFind("SH.ARC", arc) || arc.directory)
            why = "no SH.ARC on the disc";
        else if (!read(0, 20u, hdr) || std::memcmp(hdr.data(), "A2.0", 4) != 0)
            why = "SH.ARC's header didn't read";
        else
        {
            const uint32_t count = rdU32(&hdr[4]), namesAt = rdU32(&hdr[12]), namesSize = rdU32(&hdr[16]);
            if (count == 0u || count > 100000u || !read(20u, static_cast<size_t>(count) * 16u, table) || !read(namesAt, namesSize, names))
                why = "SH.ARC's table didn't read";
            for (uint32_t i = 0; why.empty() && i < count; ++i)
            {
                const uint8_t *e = &table[static_cast<size_t>(i) * 16u];
                const uint32_t nameAt = rdU32(e), dataAt = rdU32(e + 4), packed = rdU32(e + 8), size = rdU32(e + 12);
                if (static_cast<size_t>(nameAt) + 12u > names.size() || std::memcmp(&names[nameAt], "LocaleUI", 8) != 0 || names[nameAt + 11u] != '\0')
                    continue;
                int base = -1;
                for (int k = 0; k < kNumMenuPics; k += 4)
                    if (std::memcmp(&names[nameAt + 8u], kMenuPics[k].name, 3) == 0)
                        base = k;
                std::vector<uint8_t> raw;
                if (base < 0 || packed < 6u || packed > (4u << 20) || size > (4u << 20) || !read(dataAt, packed, raw))
                    continue;
                std::vector<uint8_t> d;
                if (raw[0] == 0x78u) // zlib (raylib inflates raw deflate: past the 2-byte header)
                {
                    int outSize = 0;
                    unsigned char *inflated = app::DecompressData(raw.data() + 2, static_cast<int>(raw.size() - 2u), &outSize);
                    if (inflated && outSize > 0)
                        d.assign(inflated, inflated + outSize);
                    if (inflated)
                        app::MemFree(inflated);
                    if (d.size() != size)
                        d.clear();
                }
                else
                    d = std::move(raw);
                n += discLocaleWords(d, base, got);
            }
        }
        if (why.empty() && n < kNumMenuPics)
            why = std::to_string(kNumMenuPics - n) + " not found in SH.ARC";
        std::fprintf(stderr, "[hdpic] %d of %d main menu word pictures read from the disc's SH.ARC in %lld ms%s%s (port 2810)\n", n,
                     kNumMenuPics, static_cast<long long>(nowMs() - t0), why.empty() ? "" : ": ", why.c_str());
        DiscWords &dw = discWords();
        {
            std::lock_guard<std::mutex> lock(dw.m);
            for (int k = 0; k < kNumMenuPics; ++k)
                dw.rgba[k] = std::move(got[k]);
            dw.state = 2;
        }
        dw.cv.notify_all();
    }

    // any thread: start reading them, once
    void startDiscWords()
    {
        DiscWords &dw = discWords();
        std::lock_guard<std::mutex> lock(dw.m);
        if (dw.state != 0)
            return;
        dw.state = 1;
        try
        {
            std::thread(readDiscWords).detach();
        }
        catch (...)
        {
            dw.state = 2;
            std::fprintf(stderr, "[hdpic] the main menu's words couldn't be read from the disc (no thread) (port 2810)\n");
        }
    }

    // loadHdLocked: a main menu word picture (rel "main_menu/<name>.png") made at the game's own size (port 3066, HD
    // FONTS off) is replaced by the disc's own picture; false: there is none, so the word is left as the game draws it.
    // Anything else (an HD picture, a button) is left as it is (true).
    bool menuWordFromDiscLocked(const std::string &rel, Ps2xUi2DTexture &t)
    {
        if (rel.rfind("main_menu/", 0) != 0)
            return true;
        int k = 0;
        while (k < kNumMenuPics && rel != std::string("main_menu/") + kMenuPics[k].name + ".png")
            ++k;
        if (k >= kNumMenuPics || t.width != kMenuPics[k].w || t.height != kMenuPics[k].h)
            return true;
        startDiscWords();
        DiscWords &dw = discWords();
        std::unique_lock<std::mutex> lock(dw.m);
        if (dw.state != 2 && !dw.cv.wait_for(lock, std::chrono::seconds(3), [&dw] { return dw.state == 2; }))
        {
            std::fprintf(stderr, "[hdpic] %s: the disc took too long: that word changes language at the next start (port 2810)\n", kMenuPics[k].name);
            return false;
        }
        if (dw.rgba[k].empty())
        {
            if (!dw.said[k])
                std::fprintf(stderr, "[hdpic] %s: not read from the disc: that word changes language at the next start (port 2810)\n", kMenuPics[k].name);
            dw.said[k] = true;
            return false;
        }
        t.rgba = dw.rgba[k];
        t.hdFont = false; // (drawn as the game's textures are)
        if (!dw.said[k])
            std::fprintf(stderr, "[hdpic] %s: the game's own picture, from the disc (port 2810)\n", kMenuPics[k].name);
        dw.said[k] = true;
        return true;
    }

    // what a texture (by its key) turned out to be
    enum Kind : uint8_t
    {
        kNothing = 0,
        kMenu = 1, // one of kMenuPics (id = its index): HD FONTS
        kIcon = 2, // port 2803: one of GlobalStream's eight button textures (id = kIconNames index, set): HD BUTTONS
        kFontTex = 3, // port 2803: Font_EUR, the font's picture glyphs (set): HD BUTTONS
    };
    struct Ident
    {
        uint8_t kind = kNothing;
        int id = -1;
        int set = 0;             // port 2803: 0 ORIGINAL, 1 PLAYSTATION, 2 XBOX 360 (BUTTON ICONS' sets)
        float box[4] = {0, 0, 0, 0}; // port 2803: an icon's drawn part (texels: x0 y0 x1 y1, the texels with alpha)
    };

    // ------------------------------------------------------------------------- port 2803: HD BUTTONS
    // The button pictures come from two places, both 8-bit:
    //  - GlobalStream's eight 32x32 textures cross_on/off, circle_*, square_*, triangle_* (the in-world prompts);
    //  - Font_EUR (256x64), the font's picture glyphs 1-7 (the menus' "[X] : Confirm" text): 1 cross, 2 circle, 3 R1,
    //    4 L1, 5 START, 6 square, 7 SELECT, at the places the font's glyph table (font +0x3C) gives them.
    // BUTTON ICONS (ports 1018 ...: 0165, 0221, 0253, 0279, 0280, 0285, 0289, 0294, 0296) writes the chosen set's pixels
    // and palette over the game's in EE RAM, so the texture the GS gets tells the set. ps2_runtime.cpp hands each set's
    // pixels and palette over (ps2xHdButtonsAddSet); a texture is known by a signature that doesn't depend on how its
    // pixels are laid out in GS memory: its colours, sorted (palette entries read both as the GS's CSM1 order and as
    // stored). ORIGINAL has no HD art yet and is left as it is. PLAYSTATION / XBOX 360 are drawn from
    // data/hd_fonts/buttons/<playstation|xbox>/<name>.png (256 x 256), the HD art's drawn part (its texels with alpha)
    // put over the original's drawn part, the same size across (centred, its own shape kept), bilinear with mipmaps.
    const char *const kIconNames[] = {"cross_on", "cross_off", "circle_on", "circle_off", "square_on", "square_off", "triangle_on", "triangle_off"};
    constexpr int kNumIconNames = 8;
    // the font's glyphs 1-7 as HD art (the face buttons as they normally show: *_off)
    const char *const kGlyphHd[7] = {"cross_off", "circle_off", "r1_on", "l1_on", "start_on", "square_off", "select_on"};
    const char *const kSetNames[3] = {"ORIGINAL", "PLAYSTATION", "XBOX 360"};
    const char *const kSetDirs[3] = {"", "playstation", "xbox"};

    std::atomic<int> s_btnMode{1}; // port 3072 (11-23): always HD, no setting any more
    struct Known
    {
        uint8_t kind = kNothing;
        int id = -1, set = 0;
    };
    std::unordered_map<uint64_t, Known> s_known; // signature -> button texture (under s_mutex)
    std::atomic<bool> s_haveSets{false};
    int s_btnUnknownLogs = 0;
    bool s_btnSaid[3][kNumIconNames + 1] = {};
    // the font's picture glyphs 1-7 (u0 v0 u1 v1, 0..1 of Font_EUR), from FontDrawLine (game thread)
    std::mutex s_glyphMutex;
    std::array<std::array<float, 4>, 7> s_glyphs{};
    std::array<bool, 7> s_glyphOk{};
    // a glyph's drawn part in a Font_EUR texture (texels), by (texture key, glyph)
    std::unordered_map<uint64_t, std::array<float, 4>> s_glyphBox;
    // an HD picture's drawn part (HD texels), by file
    std::unordered_map<std::string, std::array<float, 4>> s_hdBox;
    std::atomic<uint32_t> s_btnDrawn{0};

    uint32_t swap34(uint32_t e) { return (e & ~0x18u) | ((e & 0x08u) << 1u) | ((e & 0x10u) >> 1u); }

    // colours sorted, hashed with w and h
    uint64_t colourSig(std::vector<uint32_t> &c, int w, int h)
    {
        std::sort(c.begin(), c.end());
        uint64_t s = fnvU32(fnvU32(kFnv0 ^ 0x2803u, static_cast<uint32_t>(w)), static_cast<uint32_t>(h));
        return fnv(s, reinterpret_cast<const uint8_t *>(c.data()), c.size() * 4u);
    }

    // the texels whose alpha is over `cut`, as a box (x0 y0 x1 y1, x1 / y1 one past); false: none
    bool alphaBox(const uint8_t *rgba, int stride, int x0, int y0, int x1, int y1, uint8_t cut, float box[4])
    {
        int bx0 = x1, by0 = y1, bx1 = x0 - 1, by1 = y0 - 1;
        for (int y = y0; y < y1; ++y)
            for (int x = x0; x < x1; ++x)
                if (rgba[(static_cast<size_t>(y) * stride + x) * 4u + 3u] > cut)
                {
                    bx0 = std::min(bx0, x);
                    by0 = std::min(by0, y);
                    bx1 = std::max(bx1, x);
                    by1 = std::max(by1, y);
                }
        if (bx1 < bx0 || by1 < by0)
            return false;
        box[0] = static_cast<float>(bx0);
        box[1] = static_cast<float>(by0);
        box[2] = static_cast<float>(bx1 + 1);
        box[3] = static_cast<float>(by1 + 1);
        return true;
    }

    // uv (0..1 of a W x H texture whose drawn part is src, texels) -> the same place in an HD picture (HW x HH) whose
    // drawn part is dst (HD texels): dst is widened or made taller around its middle to src's shape first, so the HD
    // art fits src's box without being stretched
    bool fitMap(const float src[4], float W, float H, const float dstIn[4], float HW, float HH, const float *uv, int n, float *out)
    {
        const float sw = src[2] - src[0], sh = src[3] - src[1];
        float dst[4] = {dstIn[0], dstIn[1], dstIn[2], dstIn[3]};
        const float dw = dst[2] - dst[0], dh = dst[3] - dst[1];
        if (!(sw > 0.0f) || !(sh > 0.0f) || !(dw > 0.0f) || !(dh > 0.0f))
            return false;
        const float a = sw / sh;
        if (dw / dh < a)
        {
            const float nw = dh * a, c = (dst[0] + dst[2]) * 0.5f;
            dst[0] = c - nw * 0.5f;
            dst[2] = c + nw * 0.5f;
        }
        else
        {
            const float nh = dw / a, c = (dst[1] + dst[3]) * 0.5f;
            dst[1] = c - nh * 0.5f;
            dst[3] = c + nh * 0.5f;
        }
        for (int k = 0; k < n; ++k)
        {
            const float fx = (uv[k * 2] * W - src[0]) / sw, fy = (uv[k * 2 + 1] * H - src[1]) / sh;
            out[k * 2] = (dst[0] + fx * (dst[2] - dst[0])) / HW;
            out[k * 2 + 1] = (dst[1] + fy * (dst[3] - dst[1])) / HH;
        }
        return true;
    }

    // port 7211: for 7200's ORIGINAL button pictures. 12-06: the struggle prompt's buttons "are ovals, not circles,
    // and slightly cut off". The game's own 32 x 32 pictures are drawn narrower than tall in texels to look round on the
    // PS2's non-square pixels, and fitMap kept the HD art's shape in texels (a circle there = an oval on screen), and
    // with their wider margins the draw's edges reached past the HD picture (wrapping onto its other side). Now the HD
    // art's drawn part is stretched onto the original's drawn part (its on-screen shape, as the game drew it), and the
    // place in the HD picture is kept inside it (scaled about the middle: a little larger rather than cut).
    // PS2X_7211_OFF=1: fitMap as 7200
    bool stretchMap7211(const float src[4], float W, float H, const float dst[4], float HW, float HH, const float *uv, int n, float *out)
    {
        const float sw = src[2] - src[0], sh = src[3] - src[1];
        if (!(sw > 0.0f) || !(sh > 0.0f) || !(dst[2] > dst[0]) || !(dst[3] > dst[1]))
            return false;
        float lo[2] = {1e9f, 1e9f}, hi[2] = {-1e9f, -1e9f};
        for (int k = 0; k < n; ++k)
        {
            const float fx = (uv[k * 2] * W - src[0]) / sw, fy = (uv[k * 2 + 1] * H - src[1]) / sh;
            out[k * 2] = (dst[0] + fx * (dst[2] - dst[0])) / HW;
            out[k * 2 + 1] = (dst[1] + fy * (dst[3] - dst[1])) / HH;
            for (int a = 0; a < 2; ++a)
            {
                lo[a] = std::min(lo[a], out[k * 2 + a]);
                hi[a] = std::max(hi[a], out[k * 2 + a]);
            }
        }
        for (int a = 0; a < 2; ++a) // kept inside the picture: scaled about its middle (both ways alike: the shape stays)
        {
            const float c = a == 0 ? (dst[0] + dst[2]) * 0.5f / HW : (dst[1] + dst[3]) * 0.5f / HH;
            float k = 1.0f;
            if (lo[a] < 0.0f && c > lo[a])
                k = std::min(k, c / (c - lo[a]));
            if (hi[a] > 1.0f && hi[a] > c)
                k = std::min(k, (1.0f - c) / (hi[a] - c));
            if (k < 1.0f)
            {
                for (int b = 0; b < 2; ++b)
                {
                    const float cb = b == 0 ? (dst[0] + dst[2]) * 0.5f / HW : (dst[1] + dst[3]) * 0.5f / HH;
                    for (int j = 0; j < n; ++j)
                        out[j * 2 + b] = cb + (out[j * 2 + b] - cb) * k;
                }
                for (int b = 0; b < 2; ++b)
                {
                    lo[b] = 1e9f;
                    hi[b] = -1e9f;
                    for (int j = 0; j < n; ++j)
                    {
                        lo[b] = std::min(lo[b], out[j * 2 + b]);
                        hi[b] = std::max(hi[b], out[j * 2 + b]);
                    }
                }
            }
        }
        return true;
    }

    // port 3066: the language the game's text is in (see ps2xHdPicsSetMenuLanguage), and whether it has changed since
    // the first one known (then the main menu's words are swapped even with HD FONTS off)
    std::atomic<int> s_menuLang{-1};
    std::atomic<bool> s_menuLangLive{false};
    // a language's first picture in kMenuPics: English 0, French 4, Italian 12, German 8, Spanish 20 (port 10000:
    // Japanese 16, when it can be switched to while the game runs)
    int menuLangBase(int lang)
    {
        static const int kBase[6] = {0, 4, 12, 8, 20, 16};
        return lang >= 0 && lang < (ps2xLangLive10000() ? 6 : 5) ? kBase[lang] : -1;
    }

    std::mutex s_mutex;
    std::unordered_map<uint64_t, Ident> s_seen;                                    // texture key -> what it is
    std::unordered_map<std::string, std::shared_ptr<const Ps2xUi2DTexture>> s_hd; // HD pictures read (null: failed)
    int s_unknownLogs = 0;
    std::atomic<uint32_t> s_menuDrawn{0};
    std::atomic<int64_t> s_logAt{0};

    // port 2806: gamedata\hd_fonts first (ps2x_hd_font.cpp); the button art logs as [hdbtn]. Port 2809: a main menu word
    // is its HD picture again, main_menu/<name>.png (port 2807 read main_menu/orig/<name>_orig.png in its place)
    std::string dataPath(const std::string &rel) { return ps2xHdFile(rel, rel.rfind("buttons/", 0) == 0 ? "[hdbtn]" : "[hdpic]"); }

    // an HD picture (data/hd_fonts/<rel>) as a ui2d texture: RGBA8 with alpha in the GS's scale (255 -> 0x80), drawn
    // bilinear with mipmaps; read once (under s_mutex). keyLow = the key's low byte (odd: every ui2d texture key is)
    // port 3066: smallW / smallH > 0: made that size (a main menu word at the game's own size, for HD FONTS off), drawn
    // as the game's textures are
    std::shared_ptr<const Ps2xUi2DTexture> loadHdLocked(const std::string &rel, uint8_t keyLow, int smallW = 0, int smallH = 0)
    {
        const std::string name = smallW > 0 ? rel + "#" + std::to_string(smallW) + "x" + std::to_string(smallH) : rel;
        auto it = s_hd.find(name);
        if (it != s_hd.end())
            return it->second;
        std::shared_ptr<Ps2xUi2DTexture> t;
        const std::string path = dataPath(rel);
        gfx::Image img = path.empty() ? gfx::Image{} : gfx::LoadImage(path.c_str());
        if (img.data && img.width > 0 && img.height > 0)
        {
            gfx::ImageFormat(&img, gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
            if (smallW > 0 && smallH > 0)
                gfx::ImageResize(&img, smallW, smallH);
            t = std::make_shared<Ps2xUi2DTexture>();
            t->key = (fnv(kFnv0 ^ 0x2802u, reinterpret_cast<const uint8_t *>(name.data()), name.size()) & ~0xFFull) | keyLow;
            t->hdFont = smallW <= 0; // (drawn as port 2800's HD letters: bilinear, mipmapped; port 3066: the small ones as the game's)
            t->width = img.width;
            t->height = img.height;
            t->rgba.assign(static_cast<const uint8_t *>(img.data), static_cast<const uint8_t *>(img.data) + static_cast<size_t>(img.width) * img.height * 4u);
            for (size_t i = 3; i < t->rgba.size(); i += 4u)
                t->rgba[i] = static_cast<uint8_t>((t->rgba[i] * 128u + 127u) / 255u);
            std::fprintf(stderr, "[hdpic] %s read: %dx%d (port 2802)\n", path.c_str(), img.width, img.height);
            // port 2803: its drawn part (alpha over 16 of 255), for the button art's fitting
            std::array<float, 4> box{0.0f, 0.0f, static_cast<float>(img.width), static_cast<float>(img.height)};
            float b[4];
            if (alphaBox(t->rgba.data(), img.width, 0, 0, img.width, img.height, 8u, b))
                box = {b[0], b[1], b[2], b[3]};
            s_hdBox[rel] = box;
            // port 2810: a main menu word at the game's own size (port 3066, HD FONTS off) is the disc's own picture
            if (!menuWordFromDiscLocked(rel, *t))
                t.reset();
        }
        else
        {
            // port 7701 (12-27: the 0.91 GitHub release "is missing the main menu text like options and exit game"):
            // without hd_fonts/main_menu (the GitHub copy has none) a main menu word got no picture at all, and
            // 3066 writes OPTIONS / EXIT's letters as picture number + u (1.x .. 4.x), which the game's own texture
            // can't show: the two words were blank in every language. 2810's disc pictures were only put over a
            // PNG that had loaded. Now a missing main menu word PNG is the disc's own picture at the game's own
            // size, drawn as the game's textures are (HD FONTS on or off). PS2X_7701_OFF=1: as before
            static const bool off7701 = [] { const char *e = std::getenv("PS2X_7701_OFF"); return e && *e == '1'; }();
            int k7701 = 0;
            while (!off7701 && k7701 < kNumMenuPics && rel != std::string("main_menu/") + kMenuPics[k7701].name + ".png")
                ++k7701;
            if (!off7701 && k7701 < kNumMenuPics)
            {
                t = std::make_shared<Ps2xUi2DTexture>();
                t->key = (fnv(kFnv0 ^ 0x7701u, reinterpret_cast<const uint8_t *>(name.data()), name.size()) & ~0xFFull) | keyLow;
                t->width = kMenuPics[k7701].w;
                t->height = kMenuPics[k7701].h;
                t->hdFont = false;
                if (menuWordFromDiscLocked(rel, *t) && !t->rgba.empty())
                {
                    s_hdBox[rel] = {0.0f, 0.0f, static_cast<float>(t->width), static_cast<float>(t->height)};
                    std::fprintf(stderr, "[hdpic] port 7701: no data/hd_fonts/%s: the disc's own picture drawn in its place\n", rel.c_str());
                }
                else
                    t.reset();
            }
            if (!t)
                std::fprintf(stderr, "[hdpic] data/hd_fonts/%s %s: that picture stays original (port 2802)\n", rel.c_str(),
                             path.empty() ? "not found next to sho.exe" : "didn't load");
        }
        if (img.data)
            gfx::UnloadImage(img);
        s_hd.emplace(name, t);
        if (t) // port 5902: RAM held by the HD pictures read (kept for the run), counted as textures (port 5900)
            ps2xMemAdd5900(PS2X_MEM_TEXTURES, static_cast<int64_t>(t->rgba.size()));
        return t;
    }

    // under s_mutex: what this texture is
    Ident identifyLocked(const Ps2xUi2DTexture &tex, int bits)
    {
        Ident id;
        const int w = tex.width, h = tex.height;
        if (tex.greyAlpha || tex.rgba.size() < static_cast<size_t>(w) * h * 4u)
            return id;
        // a main menu word: 8-bit, 64 / 128 / 256 x 32
        if (bits == 8 && h == 32 && (w == 64 || w == 128 || w == 256))
        {
            uint64_t full = fnvU32(fnvU32(kFnv0, static_cast<uint32_t>(w)), static_cast<uint32_t>(h)), alpha = full;
            for (size_t i = 0; i < tex.rgba.size(); i += 4u)
            {
                uint8_t px[4] = {tex.rgba[i], tex.rgba[i + 1u], tex.rgba[i + 2u], std::min<uint8_t>(tex.rgba[i + 3u], 0x80u)};
                full = fnv(full, px, 4);
                alpha = fnv(alpha, px + 3, 1);
            }
            for (int k = 0; k < kNumMenuPics; ++k)
                if (kMenuPics[k].w == w && kMenuPics[k].h == h && (kMenuPics[k].full == full || kMenuPics[k].alpha == alpha))
                {
                    id.kind = kMenu;
                    id.id = k;
                    if (ps2xHdFontMode() != 1)
                        startDiscWords(); // port 2810: the other languages' words, for when the language changes
                    std::fprintf(stderr, "[hdpic] main menu picture %s recognised (%dx%d, %s) (port 2802)\n", kMenuPics[k].name, w, h,
                                 kMenuPics[k].full == full ? "every texel" : "by its alpha");
                    return id;
                }
            if (s_unknownLogs < 6)
            {
                ++s_unknownLogs;
                std::fprintf(stderr, "[hdpic] a %dx%d 8-bit texture isn't one of the 24 main menu pictures (hash %016llX, alpha %016llX) (port 2802)\n",
                             w, h, static_cast<unsigned long long>(full), static_cast<unsigned long long>(alpha));
            }
        }
        // port 2803: a button texture (32x32) or Font_EUR (256x64), 8-bit, in one of the BUTTON ICONS sets
        if (bits == 8 && ((w == 32 && h == 32) || (w == 256 && h == 64)) && s_haveSets.load(std::memory_order_acquire))
        {
            std::vector<uint32_t> c(static_cast<size_t>(w) * h);
            std::memcpy(c.data(), tex.rgba.data(), c.size() * 4u);
            const uint64_t sig = colourSig(c, w, h);
            const auto k = s_known.find(sig);
            if (k == s_known.end())
            {
                if (s_btnUnknownLogs < 4)
                {
                    ++s_btnUnknownLogs;
                    std::fprintf(stderr, "[hdbtn] a %dx%d 8-bit texture isn't one of the button pictures (signature %016llX) (port 2803)\n", w, h,
                                 static_cast<unsigned long long>(sig));
                }
                return id;
            }
            id.kind = k->second.kind;
            id.id = k->second.id;
            id.set = k->second.set;
            if (id.kind == kIcon && !alphaBox(tex.rgba.data(), w, 0, 0, w, h, 8u, id.box))
                id.kind = kNothing;
            bool &said = s_btnSaid[std::clamp(id.set, 0, 2)][id.kind == kFontTex ? kNumIconNames : std::clamp(id.id, 0, kNumIconNames - 1)];
            if (!said)
            {
                said = true;
                std::fprintf(stderr, "[hdbtn] %s %s recognised (%dx%d)%s (port 2803)\n", kSetNames[std::clamp(id.set, 0, 2)],
                             id.kind == kFontTex ? "Font_EUR (the font's button glyphs)" : kIconNames[std::clamp(id.id, 0, kNumIconNames - 1)], w, h,
                             id.set == 0 ? ": no HD art for ORIGINAL, left as it is" : "");
            }
        }
        return id;
    }

    void countDrawn()
    {
        const int64_t t = nowMs();
        int64_t at = s_logAt.load(std::memory_order_relaxed);
        if (at == 0)
        {
            s_logAt.compare_exchange_strong(at, t + 5000);
            return;
        }
        if (t < at || !s_logAt.compare_exchange_strong(at, t + 5000))
            return;
        const uint32_t m = s_menuDrawn.exchange(0);
        if (m)
            std::fprintf(stderr, "[hdpic] last 5 s: %u main menu word draws HD (port 2802)\n", m);
        const uint32_t bd = s_btnDrawn.exchange(0); // (port 2803)
        if (bd)
            std::fprintf(stderr, "[hdbtn] last 5 s: %u button picture draws HD (port 2803)\n", bd);
    }

    // ------------------------------------------------------------------------- port 3402: KEYBOARD QUIT HINT
    // A PC addition (not a PS2 change), 12-03: "Yeah show a hint". On the keyboard, the pause screen's "Quit to
    // Main Menu" is Square (key_square in controls.ini, LeftShift by default), but the screen shows only the Square
    // button (the Xbox "X"), so nothing tells a keyboard player which key it is. While the keyboard / mouse was the
    // last thing pressed, every Square button picture (HD BUTTONS: the pause screen's, the menus' and the in-world
    // prompts') is drawn as a key cap with the name of the key bound to Square, read from controls.ini (again when
    // that file changes, so a rebound key shows). A controller press (or a pad script's) puts the button back.
    // PS2X_3402_OFF=1: off (the button picture always).
    std::string keyHintLabel3402()
    {
        static std::string s_label = "Shift";
        static int64_t s_checkedAt = -1;
        static std::filesystem::file_time_type s_mtime{};
        const int64_t now = nowMs();
        if (s_checkedAt >= 0 && now - s_checkedAt < 2000)
            return s_label;
        s_checkedAt = now;
        std::error_code ec;
        const std::filesystem::path path = std::filesystem::path(ps2xUserDir()) / "controls.ini";
        const auto mtime = std::filesystem::last_write_time(path, ec);
        if (ec || mtime == s_mtime)
            return s_label;
        s_mtime = mtime;
        std::ifstream in(path);
        std::string line, key;
        while (std::getline(in, line))
        {
            const size_t a = line.find_first_not_of(" \t");
            if (a == std::string::npos || line.compare(a, 10, "key_square") != 0)
                continue;
            const size_t eq = line.find('=', a);
            if (eq == std::string::npos || line.find_first_not_of(" \t", a + 10) != eq)
                continue;
            std::string v = line.substr(eq + 1);
            v = v.substr(0, v.find('#'));
            v = v.substr(0, v.find(','));
            const size_t b = v.find_first_not_of(" \t\r"), e = v.find_last_not_of(" \t\r");
            key = b == std::string::npos ? std::string() : v.substr(b, e - b + 1);
            break;
        }
        // the name as it is on the key
        static const struct { const char *ini, *cap; } kNames[] = {
            {"LeftShift", "Shift"}, {"RightShift", "Shift"}, {"LeftControl", "Ctrl"}, {"RightControl", "Ctrl"},
            {"LeftAlt", "Alt"}, {"RightAlt", "Alt"}, {"Space", "Space"}, {"Enter", "Enter"}, {"Escape", "Esc"},
            {"Backspace", "Bksp"}, {"Tab", "Tab"}, {"CapsLock", "Caps"}, {"MouseLeft", "LMB"}, {"MouseRight", "RMB"},
            {"MouseMiddle", "MMB"}, {"MouseBack", "M4"}, {"MouseForward", "M5"}, {"Up", "Up"}, {"Down", "Down"},
            {"Left", "Left"}, {"Right", "Right"}, {"Insert", "Ins"}, {"Delete", "Del"}, {"Home", "Home"}, {"End", "End"},
            {"PageUp", "PgUp"}, {"PageDown", "PgDn"}};
        std::string cap;
        for (const auto &nm : kNames)
            if (key == nm.ini)
                cap = nm.cap;
        if (cap.empty() && key.size() == 3 && key.compare(0, 2, "Kp") == 0)
            cap = std::string("Num") + key[2];
        if (cap.empty() && key.size() == 1)
            cap = std::string(1, static_cast<char>(std::toupper(static_cast<unsigned char>(key[0]))));
        if (cap.empty() && !key.empty())
            cap = key.substr(0, 6);
        if (cap.empty())
            cap = "Shift";
        if (cap != s_label || s_checkedAt == now)
            std::fprintf(stderr, "[hdbtn] port 3402: keyboard quit hint: Square's key is \"%s\" (controls.ini key_square=%s)\n",
                         cap.c_str(), key.empty() ? "(not set)" : key.c_str());
        s_label = cap;
        return s_label;
    }

    // whether a button picture is drawn as Square's key now
    bool keyHintWanted3402(const char *hdName)
    {
        static const bool s_off = [] { const char *e = std::getenv("PS2X_3402_OFF"); return e && e[0] == '1'; }();
        return !s_off && hdName && std::strncmp(hdName, "square", 6) == 0 && g_ps2xLastInput3402.load(std::memory_order_relaxed) == 1;
    }

    // under s_mutex: the key cap picture with a key's name (made once a name, kept with the HD pictures)
    std::shared_ptr<const Ps2xUi2DTexture> keyCapLocked3402(const std::string &label)
    {
        const std::string name = "keycap3402:" + label;
        auto it = s_hd.find(name);
        if (it != s_hd.end())
            return it->second;
        constexpr int kSize = 128;
        gfx::Image img = gfx::GenImageColor(kSize, kSize, gfx::kBlank);
        auto roundRect = [&img](int x, int y, int w, int h, int r, gfx::Color c)
        {
            gfx::ImageDrawRectangle(&img, x + r, y, w - 2 * r, h, c);
            gfx::ImageDrawRectangle(&img, x, y + r, w, h - 2 * r, c);
            gfx::ImageDrawCircle(&img, x + r, y + r, r, c);
            gfx::ImageDrawCircle(&img, x + w - r - 1, y + r, r, c);
            gfx::ImageDrawCircle(&img, x + r, y + h - r - 1, r, c);
            gfx::ImageDrawCircle(&img, x + w - r - 1, y + h - r - 1, r, c);
        };
        roundRect(2, 2, kSize - 4, kSize - 4, 20, gfx::Color{30, 30, 30, 255});     // the rim
        roundRect(9, 9, kSize - 18, kSize - 18, 14, gfx::Color{236, 236, 236, 255}); // the key's face
        int fontSize = 64;
        while (fontSize > 12 && gfx::MeasureText(label.c_str(), fontSize) > kSize - 30)
            fontSize -= 2;
        gfx::ImageDrawText(&img, label.c_str(), (kSize - gfx::MeasureText(label.c_str(), fontSize)) / 2, (kSize - fontSize) / 2, fontSize,
                      gfx::Color{16, 16, 16, 255});
        gfx::ImageFormat(&img, gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
        auto t = std::make_shared<Ps2xUi2DTexture>();
        t->key = (fnv(kFnv0 ^ 0x3402u, reinterpret_cast<const uint8_t *>(name.data()), name.size()) & ~0xFFull) | 0x2Bu;
        t->hdFont = true; // (drawn smooth, like the HD button art)
        t->width = img.width;
        t->height = img.height;
        t->rgba.assign(static_cast<const uint8_t *>(img.data), static_cast<const uint8_t *>(img.data) + static_cast<size_t>(img.width) * img.height * 4u);
        for (size_t i = 3; i < t->rgba.size(); i += 4u)
            t->rgba[i] = static_cast<uint8_t>((t->rgba[i] * 128u + 127u) / 255u);
        gfx::UnloadImage(img);
        std::fprintf(stderr, "[hdbtn] port 3402: keyboard quit hint: the Square button is drawn as the \"%s\" key while the "
                             "keyboard is in use (a controller press puts the button back; PS2X_3402_OFF=1: off)\n",
                     label.c_str());
        s_hd.emplace(name, t);
        return t;
    }

    // ------------------------------------------------------------------------- port 7911: KEYBOARD BUTTON ICONS
    // 12-10: "make Keyboard button icons for every key, so that we can have those work in menus as well". With
    // BUTTON ICONS = AUTO (port 7910) and the keyboard / mouse the last thing pressed (port 3402's g_ps2xLastInput3402),
    // every button picture the HD swap draws (the in-world prompts, the struggle prompts, the menus' and pause screen's
    // "[X] : Confirm" text) is drawn as the key bound to that button in controls.ini (the first key of its key_<button>
    // line, read again when the file changes, so a rebound key shows; a button with no key keeps the pad picture).
    // The pictures are a flat key cap / mouse set in the pad sets' style: data/hd_fonts/buttons/keyboard/<Key>_on.png
    // and <Key>_off.png (hd_fonts\buttons\256\keyboard, one for every controls.ini key name: letters, digits, F1-F12,
    // numpad, arrows, Shift / Ctrl / Alt ..., MouseLeft / MouseRight / MouseMiddle / MouseBack / MouseForward); a key
    // without a picture is drawn as port 3402's made key cap with its name. A controller press puts the pad's pictures
    // back. PS2X_7911_OFF=1: off (3402's Square hint as before).
    bool keysWanted7911()
    {
        static const bool s_off = [] { const char *e = std::getenv("PS2X_7911_OFF"); return e && e[0] == '1'; }();
        return !s_off && g_ps2xLastInput3402.load(std::memory_order_relaxed) == 1 && ps2xButtonIconsAuto7911();
    }

    // the controls.ini action a button picture stands for ("cross_on" -> "cross", "dpad_up_on" -> "up")
    std::string actionOf7911(const char *hdName)
    {
        std::string a = hdName ? hdName : "";
        for (const char *suf : {"_on", "_off"})
        {
            const size_t n = std::strlen(suf);
            if (a.size() > n && a.compare(a.size() - n, n, suf) == 0)
            {
                a.erase(a.size() - n);
                break;
            }
        }
        if (a.rfind("dpad_", 0) == 0)
            a.erase(0, 5);
        return a;
    }

    // every key name controls.ini knows (ps2x_controls.cpp keyNames), as the pictures are named
    const std::vector<std::string> &keyNames7911()
    {
        static const std::vector<std::string> s = []
        {
            std::vector<std::string> v = {"Space", "Enter", "Escape", "Tab", "Backspace", "Insert", "Delete", "Home", "End", "PageUp",
                                          "PageDown", "Up", "Down", "Left", "Right", "LeftShift", "RightShift", "LeftCtrl", "RightCtrl",
                                          "LeftAlt", "RightAlt", "CapsLock", "Comma", "Period", "Slash", "Semicolon", "Apostrophe",
                                          "LeftBracket", "RightBracket", "Backslash", "Minus", "Equal", "Grave", "KpEnter", "KpAdd",
                                          "KpSubtract", "KpMultiply", "KpDivide", "KpDecimal", "MouseLeft", "MouseRight", "MouseMiddle",
                                          "MouseBack", "MouseForward",
                                          // port 7914: Japanese (JIS) keyboard keys, the ISO key left of Z
                                          "Henkan", "Muhenkan", "Kana", "Yen", "Ro", "IsoBackslash"};
            for (char c = 'A'; c <= 'Z'; ++c)
                v.emplace_back(1, c);
            for (int i = 0; i < 10; ++i)
            {
                v.emplace_back(1, static_cast<char>('0' + i));
                v.push_back("Kp" + std::to_string(i));
            }
            for (int i = 1; i <= 12; ++i)
                v.push_back("F" + std::to_string(i));
            return v;
        }();
        return s;
    }

    // the key bound first to an action in controls.ini, as its picture's name ("" = no key: the pad picture stays)
    std::string keyFor7911(const std::string &action)
    {
        {
            std::string key8608; // port 8608: in a menu, Enter for ACCEPT and Escape for back
            if (ps2xMenuPromptKey8608(action, key8608))
                return key8608;
        }
        // the defaults (ps2x_controls.cpp kActions), for a controls.ini without the line
        static const std::unordered_map<std::string, std::string> kDefaults = {
            {"up", "Up"}, {"down", "Down"}, {"left", "Left"}, {"right", "Right"}, {"cross", "E"}, {"circle", "F"},
            {"square", "LeftShift"}, {"triangle", "M"}, {"l1", "V"}, {"r1", "MouseRight"}, {"l2", ""}, {"r2", ""},
            {"l3", ""}, {"r3", ""}, {"start", "Escape"}, {"select", "I"}};
        static std::unordered_map<std::string, std::string> s_keys;
        static int64_t s_checkedAt = -1;
        static std::filesystem::file_time_type s_mtime{};
        const int64_t now = nowMs();
        if (s_checkedAt < 0 || now - s_checkedAt >= 2000)
        {
            s_checkedAt = now;
            std::error_code ec;
            const std::filesystem::path path = std::filesystem::path(ps2xUserDir()) / "controls.ini";
            const auto mtime = std::filesystem::last_write_time(path, ec);
            if (!ec && mtime != s_mtime)
            {
                s_mtime = mtime;
                s_keys.clear();
                std::ifstream in(path);
                std::string line;
                auto lower = [](std::string t)
                {
                    for (char &c : t)
                        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
                    return t;
                };
                auto trim = [](const std::string &t)
                {
                    const size_t b = t.find_first_not_of(" \t\r"), e = t.find_last_not_of(" \t\r");
                    return b == std::string::npos ? std::string() : t.substr(b, e - b + 1);
                };
                while (std::getline(in, line))
                {
                    line = line.substr(0, line.find('#'));
                    const size_t eq = line.find('=');
                    if (eq == std::string::npos)
                        continue;
                    const std::string k = lower(trim(line.substr(0, eq)));
                    if (k.rfind("key_", 0) != 0)
                        continue;
                    // the first of its keys that is a key name (as ps2x_controls.cpp, any case)
                    std::string first, list = line.substr(eq + 1);
                    size_t at = 0;
                    while (first.empty() && at <= list.size())
                    {
                        const size_t comma = std::min(list.find(',', at), list.size());
                        const std::string tok = lower(trim(list.substr(at, comma - at)));
                        for (const std::string &nm : keyNames7911())
                            if (!tok.empty() && lower(nm) == tok)
                                first = nm;
                        at = comma + 1;
                    }
                    s_keys[k.substr(4)] = first;
                }
                std::string said;
                for (const char *a : {"cross", "circle", "square", "triangle", "l1", "r1", "start", "select"})
                {
                    const auto it = s_keys.find(a);
                    said += std::string(said.empty() ? "" : ", ") + a + "=" + (it != s_keys.end() ? (it->second.empty() ? "(none)" : it->second) : "(default)");
                }
                std::fprintf(stderr, "[hdbtn] port 7911: keyboard button icons from %s: %s\n", path.string().c_str(), said.c_str());
            }
        }
        const auto it = s_keys.find(action);
        if (it != s_keys.end())
            return it->second;
        const auto d = kDefaults.find(action);
        return d != kDefaults.end() ? d->second : std::string();
    }

    // port 7912 (12-10: "one for every keyboard type, at least the ones on our language list, so it has all of
    // the keys"): controls.ini's keys are places on the keyboard (SDL scancodes, named as on a US keyboard: "Q" is the
    // key left of W, which says A on a French AZERTY one). The picture is of what the player's own keyboard says there:
    // the system's layout is asked which character that place gives (SDL_GetKeyFromScancode, any layout: US / UK,
    // French AZERTY, Italian, German QWERTZ, Spanish ...), drawn from u<HEX>_on/_off.png (every printable ASCII sign
    // and Latin-1 character: é è à ç ù ì ò ß ä ö ü ñ º ¡ ² ´ ...; a-z and ä ö ü ñ as capitals, as printed on the keys).
    // The keys with words (Shift, Ctrl, Enter, Delete ...) are drawn in the game's language: <Key>.<fr|it|de|es>
    // (MAJ / SUPPR, MAIUSC / CANC, UMSCH / STRG / ENTF, MAYÚS / SUPR ...), English as before. PS2X_7912_OFF=1: the
    // US key names and English words, as 7911.
    // the pictures to try for a key, best first (names without _on / _off)
    std::vector<std::string> keyPictures7912(const std::string &key)
    {
        std::vector<std::string> out;
        static const bool s_off = [] { const char *e = std::getenv("PS2X_7912_OFF"); return e && e[0] == '1'; }();
        if (s_off)
        {
            out.push_back(key);
            return out;
        }
#ifdef PS2X_KEYS_LAYOUT_7912
        // the places that carry a character (letters, digits, the signs); the rest are the same on every layout
        SDL_Scancode sc = SDL_SCANCODE_UNKNOWN;
        if (key.size() == 1 && key[0] >= 'A' && key[0] <= 'Z')
            sc = static_cast<SDL_Scancode>(SDL_SCANCODE_A + (key[0] - 'A'));
        else if (key.size() == 1 && key[0] >= '1' && key[0] <= '9')
            sc = static_cast<SDL_Scancode>(SDL_SCANCODE_1 + (key[0] - '1'));
        else if (key == "0")
            sc = SDL_SCANCODE_0;
        else
        {
            static const struct { const char *name; SDL_Scancode sc; } kSigns[] = {
                {"Comma", SDL_SCANCODE_COMMA}, {"Period", SDL_SCANCODE_PERIOD}, {"Slash", SDL_SCANCODE_SLASH},
                {"Semicolon", SDL_SCANCODE_SEMICOLON}, {"Apostrophe", SDL_SCANCODE_APOSTROPHE},
                {"LeftBracket", SDL_SCANCODE_LEFTBRACKET}, {"RightBracket", SDL_SCANCODE_RIGHTBRACKET},
                {"Backslash", SDL_SCANCODE_BACKSLASH}, {"Minus", SDL_SCANCODE_MINUS}, {"Equal", SDL_SCANCODE_EQUALS},
                {"Grave", SDL_SCANCODE_GRAVE},
                // port 7914: the JIS keyboard's ¥ and ろ keys and the ISO key left of Z carry characters too
                {"Yen", SDL_SCANCODE_INTERNATIONAL3}, {"Ro", SDL_SCANCODE_INTERNATIONAL1}, {"IsoBackslash", SDL_SCANCODE_NONUSBACKSLASH}};
            for (const auto &k : kSigns)
                if (key == k.name)
                    sc = k.sc;
        }
        if (sc != SDL_SCANCODE_UNKNOWN)
        {
            SDL_Keycode kc = SDL_GetKeyFromScancode(sc, SDL_KMOD_NONE, false);
            if (kc > 0x20u && kc != 0x7Fu && kc < 0x100u && kc != 0xADu && !(kc > 0x7Eu && kc < 0xA1u))
            {
                if (kc >= 'a' && kc <= 'z')
                    kc -= 0x20u;
                if (kc == 0xE4u || kc == 0xF6u || kc == 0xFCu || kc == 0xF1u) // ä ö ü ñ: printed as capitals
                    kc -= 0x20u;
                char nm[16];
                if ((kc >= 'A' && kc <= 'Z') || (kc >= '0' && kc <= '9'))
                    std::snprintf(nm, sizeof nm, "%c", static_cast<char>(kc));
                else
                    std::snprintf(nm, sizeof nm, "u%04X", static_cast<unsigned>(kc));
                out.push_back(nm);
            }
        }
#endif
        static const char *const kLang[5] = {"", "fr", "it", "de", "es"};
        const int lang = s_menuLang.load(std::memory_order_relaxed);
        if (lang >= 1 && lang <= 4)
            out.push_back(key + "." + kLang[lang]);
        out.push_back(key);
        return out;
    }

    // port 2803, under s_mutex: a button draw from its HD art (set 1 / 2), src = the original's drawn part (texels)
    bool buttonSwapLocked(int set, const char *hdName, const float src[4], const Ps2xUi2DTexture &tex, const float *uv, int n,
                          float *out, std::shared_ptr<const Ps2xUi2DTexture> &hd, bool stretch7211 = false)
    {
        if (set < 1 || set > 2)
            return false;
        if (keysWanted7911()) // port 7911: with AUTO on the keyboard, every button is drawn as its key
        {
            const std::string key = keyFor7911(actionOf7911(hdName));
            if (!key.empty())
            {
                const bool off = std::strlen(hdName) > 4 && std::strcmp(hdName + std::strlen(hdName) - 4, "_off") == 0;
                std::string rel;
                auto bi = s_hdBox.end();
                for (const std::string &pic : keyPictures7912(key)) // port 7912: the player's layout, the game's language
                {
                    rel = "buttons/keyboard/" + pic + (off ? "_off" : "_on") + ".png";
                    hd = loadHdLocked(rel, 0x2Bu);
                    bi = hd ? s_hdBox.find(rel) : s_hdBox.end();
                    if (bi != s_hdBox.end())
                        break;
                }
                static std::atomic<int> said{0};
                if (said.fetch_add(1, std::memory_order_relaxed) < 12)
                    std::fprintf(stderr, "[hdbtn] port 7911: %s drawn as the %s key (%s)\n", hdName, key.c_str(),
                                 bi != s_hdBox.end() ? rel.c_str() : "no picture: a made key cap");
                if (bi != s_hdBox.end())
                {
                    if (stretch7211)
                        return stretchMap7211(src, static_cast<float>(tex.width), static_cast<float>(tex.height), bi->second.data(),
                                              static_cast<float>(hd->width), static_cast<float>(hd->height), uv, n, out);
                    return fitMap(src, static_cast<float>(tex.width), static_cast<float>(tex.height), bi->second.data(),
                                  static_cast<float>(hd->width), static_cast<float>(hd->height), uv, n, out);
                }
                hd = keyCapLocked3402(key.substr(0, 6));
                if (hd)
                {
                    const float cap[4] = {2.0f, 2.0f, static_cast<float>(hd->width - 2), static_cast<float>(hd->height - 2)};
                    return fitMap(src, static_cast<float>(tex.width), static_cast<float>(tex.height), cap, static_cast<float>(hd->width),
                                  static_cast<float>(hd->height), uv, n, out);
                }
            }
        }
        if (keyHintWanted3402(hdName)) // port 3402: on the keyboard, Square is drawn as its key
        {
            hd = keyCapLocked3402(keyHintLabel3402());
            if (hd)
            {
                const float cap[4] = {2.0f, 2.0f, static_cast<float>(hd->width - 2), static_cast<float>(hd->height - 2)};
                return fitMap(src, static_cast<float>(tex.width), static_cast<float>(tex.height), cap, static_cast<float>(hd->width),
                              static_cast<float>(hd->height), uv, n, out);
            }
        }
        const std::string rel = std::string("buttons/") + kSetDirs[set] + "/" + hdName + ".png";
        hd = loadHdLocked(rel, 0x2Bu);
        if (!hd)
            return false;
        const auto bi = s_hdBox.find(rel);
        if (bi == s_hdBox.end())
            return false;
        if (stretch7211) // port 7211
            return stretchMap7211(src, static_cast<float>(tex.width), static_cast<float>(tex.height), bi->second.data(),
                                  static_cast<float>(hd->width), static_cast<float>(hd->height), uv, n, out);
        return fitMap(src, static_cast<float>(tex.width), static_cast<float>(tex.height), bi->second.data(), static_cast<float>(hd->width),
                      static_cast<float>(hd->height), uv, n, out);
    }
} // namespace

bool ps2xHdPicsWanted()
{
    return ps2xHdFontMode() == 1 || s_btnMode.load(std::memory_order_relaxed) == 1 || // (port 2803: or HD BUTTONS)
           s_menuLangLive.load(std::memory_order_relaxed) || // (port 3066: or the language changed while the game runs)
           ps2xButtonIconsChosen7200() != 0; // (port 7200: or a BUTTON ICONS set other than the game's own)
}

void ps2xHdPicsSetMenuLanguage(int lang)
{
    if (lang < 0 || lang > (ps2xLangLive10000() ? 5 : 4)) // (port 10000: Japanese too)
        return;
    const int was = s_menuLang.exchange(lang);
    if (was >= 0 && was != lang && !s_menuLangLive.exchange(true))
        std::fprintf(stderr, "[hdpic] the language changed while the game runs: the main menu's words are drawn from the new "
                             "language's pictures in librw's picture (port 3066)\n");
}

int ps2xHdButtonsMode() { return s_btnMode.load(std::memory_order_relaxed); }
void ps2xHdButtonsSetMode(int mode) { s_btnMode = mode == 1 ? 1 : 0; }

void ps2xHdButtonsAddSet(int set, const char *name, int w, int h, const uint8_t *pix, const uint8_t *pal)
{
    if (!name || !pix || !pal || set < 0 || set > 2 || w <= 0 || h <= 0)
        return;
    Known k;
    k.set = set;
    if (std::strcmp(name, "Font_EUR") == 0)
        k.kind = kFontTex;
    else
        for (int i = 0; i < kNumIconNames; ++i)
            if (std::strcmp(name, kIconNames[i]) == 0)
            {
                k.kind = kIcon;
                k.id = i;
            }
    if (k.kind == kNothing)
        return;
    uint32_t p[256];
    std::memcpy(p, pal, sizeof p);
    std::lock_guard<std::mutex> lock(s_mutex);
    for (int order = 0; order < 2; ++order) // (the palette as the GS reads it with CSM1, and as stored)
    {
        std::vector<uint32_t> c(static_cast<size_t>(w) * h);
        for (size_t i = 0; i < c.size(); ++i)
            c[i] = p[order == 0 ? swap34(pix[i]) : pix[i]];
        const uint64_t sig = colourSig(c, w, h);
        const auto it = s_known.find(sig);
        if (it != s_known.end() && (it->second.kind != k.kind || it->second.id != k.id || it->second.set != k.set))
            std::fprintf(stderr, "[hdbtn] %s %s looks the same as another button picture: that one is taken (port 2803)\n", kSetNames[set], name);
        else
            s_known[sig] = k;
    }
}

void ps2xHdButtonsSetsDone()
{
    size_t n = 0;
    {
        std::lock_guard<std::mutex> lock(s_mutex);
        n = s_known.size();
    }
    s_haveSets.store(true, std::memory_order_release);
    std::fprintf(stderr, "[hdbtn] the button pictures of the three BUTTON ICONS sets known (%zu signatures) (port 2803)\n", n);
}

void ps2xHdButtonsOnFontDrawn(const uint8_t *rdram, uint32_t ramSize, uint32_t font)
{
    if (s_btnMode.load(std::memory_order_relaxed) != 1 || !rdram || ramSize < 0x100000u)
        return;
    // port 10001: guest addresses through the memory window (the fonts live in the game heap at 0x2000000+ since 9713;
    // the old 32 MB mask cut them to other places)
    auto mask = [](uint32_t a) { return ps2xRamOff9711(a); };
    font = mask(font);
    if (font < 0x1000u || font + 0x40u > ramSize)
        return;
    auto rd32 = [&](uint32_t a) { uint32_t v; std::memcpy(&v, rdram + a, 4); return v; };
    const uint32_t table = mask(rd32(font + 0x3Cu));
    if (table < 0x1000u || table + 7u * 4u > ramSize)
        return;
    std::array<std::array<float, 4>, 7> g{};
    std::array<bool, 7> ok{};
    for (int i = 0; i < 7; ++i)
    {
        const uint32_t e = mask(rd32(table + static_cast<uint32_t>(i) * 4u));
        if (e < 0x1000u || e + 24u > ramSize || rdram[e] != 0xFFu || rdram[e + 1u] != 0xFFu) // (a picture glyph: s16 -1 at +0)
            continue;
        std::memcpy(g[i].data(), rdram + e + 8u, 16u);
        ok[i] = g[i][0] >= 0.0f && g[i][2] <= 1.0f && g[i][1] >= 0.0f && g[i][3] <= 1.0f && g[i][2] > g[i][0] && g[i][3] > g[i][1];
    }
    // port 7931: with the game's cross / circle swap (0x33EAEC: the font's slots 0 / 1 point at each other's record,
    // the records at font +0x38) each of the two places keeps its own picture's name (cross_off / circle_off), so the
    // HD picture and the keyboard key shown are the button the game drew. PS2X_7931_OFF=1: by slot, as before.
    {
        static const bool kOn7931 = [] { const char *e = std::getenv("PS2X_7931_OFF"); return !(e && *e && std::atoi(e) != 0); }();
        const uint32_t records = mask(rd32(font + 0x38u));
        if (kOn7931 && records != 0u && mask(rd32(table)) == records + 0x18u && mask(rd32(table + 4u)) == records)
        {
            std::swap(g[0], g[1]);
            std::swap(ok[0], ok[1]);
        }
    }
    std::lock_guard<std::mutex> lock(s_glyphMutex);
    s_glyphs = g;
    s_glyphOk = ok;
}

bool ps2xHdPicSwap(const Ps2xUi2DTexture &tex, int bits, const float *uv, int n, float *out,
                   std::shared_ptr<const Ps2xUi2DTexture> &hd, uint8_t &kind, float &xScale)
{
    xScale = 1.0f;
    if (!uv || !out || n < 1 || tex.width <= 0 || tex.height <= 0)
        return false;
    std::lock_guard<std::mutex> lock(s_mutex);
    auto it = s_seen.find(tex.key);
    Ident id;
    if (it != s_seen.end())
        id = it->second;
    else
    {
        id = identifyLocked(tex, bits);
        // (port 2803: a button-sized texture seen before the button sets are known is looked at again later)
        const bool early = bits == 8 && ((tex.width == 32 && tex.height == 32) || (tex.width == 256 && tex.height == 64)) &&
                           !s_haveSets.load(std::memory_order_acquire);
        if (!early)
        {
            if (s_seen.size() > 8192u)
                s_seen.clear();
            s_seen.emplace(tex.key, id);
        }
    }
    if (id.kind == kMenu)
    {
        // port 3066: which picture: the same-numbered one of the language the text is in now (Japanese's own are left
        // alone), or, for a draw whose u starts at 1 or more (the OPTIONS / EXIT letters, ps2_runtime.cpp), picture
        // floor(u) of that language
        const bool hdOn = ps2xHdFontMode() == 1;
        const int want = menuLangBase(s_menuLang.load(std::memory_order_relaxed));
        const int base = id.id / 4 * 4;
        float umin = uv[0], umax = uv[0];
        for (int k = 1; k < n; ++k)
        {
            umin = std::min(umin, uv[k * 2]);
            umax = std::max(umax, uv[k * 2]);
        }
        int use = id.id;
        bool moved = false;
        for (int k = 0; k < n * 2; ++k) // (the HD picture is the same picture 8x: the same uvs)
            out[k] = uv[k];
        if (want >= 0 && umin >= 0.999f && umin < 4.999f)
        {
            const int pic = std::clamp(static_cast<int>(std::floor(umin + 0.0005f)), 1, 4);
            use = want + pic - 1;
            for (int k = 0; k < n; ++k)
                out[k * 2] = uv[k * 2] - static_cast<float>(pic);
            moved = true;
        }
        else if (want >= 0 && want != base && (base != 16 || ps2xLangLive10000())) // (port 10000: Japanese's own too)
        {
            use = want + id.id % 4;
            if (umax - umin > 0.9f) // the whole word: its rectangle as wide as that picture is at the same scale
                xScale = static_cast<float>(kMenuPics[use].w) / static_cast<float>(kMenuPics[id.id].w);
            moved = true;
        }
        if (!moved && !hdOn)
            return false;
        hd = hdOn ? loadHdLocked(std::string("main_menu/") + kMenuPics[use].name + ".png", 0x29u)
                  : loadHdLocked(std::string("main_menu/") + kMenuPics[use].name + ".png", 0x29u, kMenuPics[use].w, kMenuPics[use].h);
        if (!hd)
        {
            xScale = 1.0f;
            return false;
        }
        kind = moved ? 4 : 1;
        s_menuDrawn.fetch_add(1, std::memory_order_relaxed);
        countDrawn();
        return true;
    }
    // port 2803: HD BUTTONS
    // port 7200: the struggle prompts when Travis is grabbed ("tap X") draw cross_on / cross_off etc. from a second
    // copy of the button textures that a later dictionary brings in; 0165 writes the chosen set only over the copy it
    // found when GlobalStream was read, so these kept the PS2 pictures (12-05, Xbox 360 pad; 12-05 playthrough
    // log: "ORIGINAL cross_on recognised" in gameplay while BUTTON ICONS = XBOX 360). An ORIGINAL button picture is
    // now drawn as the picked set's HD art (whatever HD BUTTONS is: the small picture of that set isn't a texture
    // here). PS2X_7200_OFF=1: left as the game has it.
    static const bool off7200 = [] { const char *e = std::getenv("PS2X_7200_OFF"); return e && *e == '1'; }();
    if (id.kind == kIcon && id.set == 0 && !off7200)
    {
        const int chosen = ps2xButtonIconsChosen7200();
        if (chosen == 0)
            return false;
        static const bool off7211 = [] { const char *e = std::getenv("PS2X_7211_OFF"); return e && *e == '1'; }();
        if (!buttonSwapLocked(chosen, kIconNames[id.id], id.box, tex, uv, n, out, hd, !off7211)) // (port 7211: stretched)
            return false;
        static std::atomic<bool> said7211{false};
        if (!off7211 && !said7211.exchange(true))
            std::fprintf(stderr, "[hdbtn] port 7211: ORIGINAL %s drawn part %.0f,%.0f..%.0f,%.0f of %dx%d: the HD art stretched onto it (PS2X_7211_OFF=1: as 7200)\n",
                         kIconNames[id.id], id.box[0], id.box[1], id.box[2], id.box[3], tex.width, tex.height);
        static std::atomic<bool> said7200{false};
        if (!said7200.exchange(true))
            std::fprintf(stderr, "[hdbtn] port 7200: an ORIGINAL button picture (%s) drawn as the %s set's (the game's second copy, not rewritten by 0165)\n",
                         kIconNames[id.id], kSetNames[chosen]);
        kind = 2;
        s_btnDrawn.fetch_add(1, std::memory_order_relaxed);
        countDrawn();
        return true;
    }
    if ((id.kind != kIcon && id.kind != kFontTex) || id.set == 0 || s_btnMode.load(std::memory_order_relaxed) != 1)
        return false;
    if (id.kind == kIcon)
    {
        if (!buttonSwapLocked(id.set, kIconNames[id.id], id.box, tex, uv, n, out, hd))
            return false;
    }
    else
    {
        // which of the glyphs 1-7 the draw's uvs are (to within a texel of its place in the glyph table)
        float b[4] = {1e9f, 1e9f, -1e9f, -1e9f};
        for (int k = 0; k < n; ++k)
        {
            b[0] = std::min(b[0], uv[k * 2] * tex.width);
            b[1] = std::min(b[1], uv[k * 2 + 1] * tex.height);
            b[2] = std::max(b[2], uv[k * 2] * tex.width);
            b[3] = std::max(b[3], uv[k * 2 + 1] * tex.height);
        }
        int glyph = -1;
        float r[4] = {};
        {
            std::lock_guard<std::mutex> gl(s_glyphMutex);
            for (int i = 0; i < 7 && glyph < 0; ++i)
            {
                if (!s_glyphOk[i])
                    continue;
                const float gr[4] = {s_glyphs[i][0] * tex.width, s_glyphs[i][1] * tex.height, s_glyphs[i][2] * tex.width, s_glyphs[i][3] * tex.height};
                if (std::fabs(gr[0] - b[0]) <= 1.0f && std::fabs(gr[1] - b[1]) <= 1.0f && std::fabs(gr[2] - b[2]) <= 1.0f && std::fabs(gr[3] - b[3]) <= 1.0f)
                {
                    glyph = i;
                    std::memcpy(r, gr, sizeof r);
                }
            }
        }
        if (glyph < 0)
            return false;
        // the glyph's drawn part in this texture (the texels with alpha inside its place)
        const uint64_t gk = tex.key ^ (0x9E3779B97F4A7C15ull * static_cast<uint64_t>(glyph + 1));
        auto gi = s_glyphBox.find(gk);
        if (gi == s_glyphBox.end())
        {
            std::array<float, 4> box{-1.0f, -1.0f, -1.0f, -1.0f};
            float bx[4];
            const int x0 = std::max(0, static_cast<int>(std::floor(r[0]))), y0 = std::max(0, static_cast<int>(std::floor(r[1])));
            const int x1 = std::min(tex.width, static_cast<int>(std::ceil(r[2]))), y1 = std::min(tex.height, static_cast<int>(std::ceil(r[3])));
            if (alphaBox(tex.rgba.data(), tex.width, x0, y0, x1, y1, 8u, bx))
                box = {bx[0], bx[1], bx[2], bx[3]};
            if (s_glyphBox.size() > 1024u)
                s_glyphBox.clear();
            gi = s_glyphBox.emplace(gk, box).first;
        }
        if (gi->second[0] < 0.0f || !buttonSwapLocked(id.set, kGlyphHd[glyph], gi->second.data(), tex, uv, n, out, hd))
            return false;
    }
    kind = 2;
    s_btnDrawn.fetch_add(1, std::memory_order_relaxed);
    countDrawn();
    return true;
}

// port 7940: the in-game CONTROLS page (ps2_runtime.cpp) shows each bound key as its 7911 key cap: the file for a
// controls.ini key name ("E", "LeftShift", "MouseLeft" ...), the player's own layout and the game's language first as
// 7912 picks them; "" when there's no picture for it (the page writes its name instead)
std::string ps2xKeyPicture7940(const std::string &key)
{
    for (const std::string &pic : keyPictures7912(key))
    {
        const std::string path = ps2xHdFile("buttons/keyboard/" + pic + "_on.png", "[hdbtn]");
        if (!path.empty())
            return path;
    }
    return std::string();
}
