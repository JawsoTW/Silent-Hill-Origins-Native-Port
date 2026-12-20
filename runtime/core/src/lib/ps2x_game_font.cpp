// port 2700: the game's own letters for text the PC port draws (see ps2x_game_font.h)
#include "ps2x_game_font.h"
#include "runtime/ps2_memory_constants.h" // port 9713: ps2xRamOff9711 / g_ps2xRamBytes9711

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <map>
#include <mutex>
#include <unordered_map>

namespace ps2xfont
{
    namespace
    {
        struct Letter
        {
            uint16_t code = 0, adv = 0;
            int8_t xoff = 0, yoff = 0; // from the pen and the baseline (negative = up), game pixels
            uint8_t w = 0, h = 0;
            float u0 = 0, v0 = 0, u1 = 0, v1 = 0; // in the atlas
            bool inAtlas = false;
            int ax = 0, ay = 0; // port 2800: its place in the 1x atlas (texels)
        };

        std::mutex g_mutex;
        bool g_ready = false;
        int g_lineHeight = 22;
        std::unordered_map<uint32_t, Letter> g_letters;
        std::map<std::pair<uint16_t, uint16_t>, int16_t> g_kern;
        std::vector<uint8_t> g_atlas;
        int g_atlasW = 0, g_atlasH = 0;
        std::vector<uint8_t> g_atlas1x; // port 2800: the 1x atlas, kept for RestoreAtlas / Glyphs
        int g_atlas1xH = 0;
        uint32_t g_sectionAt = 0;
        float g_texelScale = 1.0f;
        uint32_t g_generation = 0;
        std::chrono::steady_clock::time_point g_lastMiss{};
        bool g_missed = false;
        // port 2702: the font the game last drew with (FontDrawLine's a0): its letters' header (+0x54) and entries (+0x58)
        uint32_t g_hintHeader = 0, g_hintEntries = 0;
        int g_missLogs = 0;

        uint16_t rd16(const uint8_t *p) { return static_cast<uint16_t>(p[0] | (p[1] << 8)); }
        uint32_t rd32(const uint8_t *p) { return static_cast<uint32_t>(p[0] | (p[1] << 8) | (p[2] << 16) | (static_cast<uint32_t>(p[3]) << 24)); }

        // a KFONT section header (u16 type, u16 version 1, u32 size, u32 count) at o
        struct Section
        {
            uint32_t at = 0, size = 0, count = 0;
            uint32_t entries = 0; // port 2702: the 16-byte letter entries (in the file: at + 16)
        };

        // port 2702: where a letter's packed bitmap is. In the file its u32 is an offset from the bitmaps; the game
        // may have made it an EE address when it loaded the font, so that is taken too.
        bool bitsAt(uint32_t ramSize, uint32_t bitmaps, uint32_t end, uint32_t off, uint32_t packed, uint32_t &at)
        {
            if (static_cast<uint64_t>(bitmaps) + off + packed <= end)
            {
                at = bitmaps + off;
                return true;
            }
            const uint32_t a = ps2xRamOff9711(off);
            if (off >= 0x100000u && a >= 0x1000u && static_cast<uint64_t>(a) + packed <= ramSize)
            {
                at = a;
                return true;
            }
            return false;
        }

        // the letters' section (type 4) at o, checked: line height 8..64, 16..4096 letters, the u32 17 after the
        // header, every letter's packed bitmap inside the section
        // (port 2702: entries = 0: right after the header and its 17, as in the file; else where the game keeps them,
        // and the 17 isn't asked for)
        bool letterSectionAt(const uint8_t *ram, uint32_t ramSize, uint32_t o, Section &s, uint32_t entries = 0)
        {
            if (static_cast<uint64_t>(o) + 16u > ramSize || rd16(ram + o) != 4u || rd16(ram + o + 2u) != 1u)
                return false;
            s.at = o;
            s.size = rd32(ram + o + 4u);
            s.count = rd32(ram + o + 8u);
            s.entries = entries ? entries : o + 16u;
            const uint32_t n = s.count & 0xFFFFu, lh = s.count >> 16;
            if (lh < 8u || lh > 64u || n < 16u || n > 4096u || (!entries && rd32(ram + o + 12u) != 17u))
                return false;
            // (the section's size counts from after the 17: its entries and their bitmaps)
            if (s.size < 16u * n || static_cast<uint64_t>(s.entries) + s.size > ramSize)
                return false;
            const uint32_t bitmaps = s.entries + 16u * n, end = s.entries + s.size;
            for (uint32_t i = 0; i < n; ++i)
            {
                const uint8_t *e = ram + s.entries + 16u * i;
                uint32_t at = 0;
                if (!bitsAt(ramSize, bitmaps, end, rd32(e + 8u), rd16(e + 12u), at) || e[6] > 128u || e[7] > 128u)
                    return false;
            }
            return true;
        }

        // PackBits (k < 128: k bytes as they are; k >= 128: the next byte 256 - k times) into 4-bit alpha rows
        std::vector<uint8_t> unpack(const uint8_t *p, uint32_t packed, int w, int h)
        {
            const size_t rowBytes = static_cast<size_t>((w + 1) / 2), want = rowBytes * static_cast<size_t>(h);
            std::vector<uint8_t> out;
            out.reserve(want);
            uint32_t i = 0;
            while (i < packed && out.size() < want)
            {
                const uint8_t k = p[i++];
                if (k < 128u)
                {
                    for (uint32_t j = 0; j < k && i < packed; ++j)
                        out.push_back(p[i++]);
                }
                else if (i < packed)
                {
                    out.insert(out.end(), 256u - k, p[i]);
                    ++i;
                }
            }
            out.resize(want, 0u);
            std::vector<uint8_t> alpha(static_cast<size_t>(w) * static_cast<size_t>(h));
            for (int y = 0; y < h; ++y)
                for (int x = 0; x < w; ++x)
                {
                    const uint8_t b = out[static_cast<size_t>(y) * rowBytes + static_cast<size_t>(x / 2)];
                    alpha[static_cast<size_t>(y * w + x)] = static_cast<uint8_t>(((x & 1) ? (b >> 4) : (b & 15u)) * 17u);
                }
            return alpha;
        }

        void decodeUtf8(const std::string &s, std::vector<uint32_t> &out)
        {
            out.clear();
            for (size_t i = 0; i < s.size();)
            {
                const uint8_t c = static_cast<uint8_t>(s[i]);
                uint32_t cp = c;
                int extra = 0;
                if (c >= 0xF0u)
                {
                    cp = c & 7u;
                    extra = 3;
                }
                else if (c >= 0xE0u)
                {
                    cp = c & 15u;
                    extra = 2;
                }
                else if (c >= 0xC0u)
                {
                    cp = c & 31u;
                    extra = 1;
                }
                ++i;
                for (int k = 0; k < extra && i < s.size(); ++k, ++i)
                    cp = (cp << 6) | (static_cast<uint8_t>(s[i]) & 63u);
                out.push_back(cp);
            }
        }

        const Letter *find(uint32_t cp)
        {
            auto it = g_letters.find(cp);
            if (it == g_letters.end())
                it = g_letters.find('?');
            return it == g_letters.end() ? nullptr : &it->second;
        }
    } // namespace

    bool LoadFromRam(const uint8_t *ram, uint32_t ramSize)
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        if (g_ready)
            return true;
        if (!ram)
            return false;
        const auto now = std::chrono::steady_clock::now();
        if (g_missed && now - g_lastMiss < std::chrono::seconds(2))
            return false;
        // the type-4 section: "04 00 01 00" + size + count, then 17 (the game's own copy of the file's KFONT)
        Section letters;
        bool found = false;
        // port 2702: first the font the game draws with (its own pointers), then a search from 0x1000 (was 0x100000)
        if (g_hintHeader != 0u)
            found = letterSectionAt(ram, ramSize, g_hintHeader, letters, g_hintEntries) ||
                    letterSectionAt(ram, ramSize, g_hintHeader, letters);
        if (!found && ramSize > 0x1000u + 16u)
        {
            const uint8_t *p = ram + 0x1000u, *const end = ram + ramSize - 16u;
            while (p < end)
            {
                p = static_cast<const uint8_t *>(std::memchr(p, 4, static_cast<size_t>(end - p)));
                if (!p)
                    break;
                if (p[1] == 0u && p[2] == 1u && p[3] == 0u &&
                    letterSectionAt(ram, ramSize, static_cast<uint32_t>(p - ram), letters))
                {
                    found = true;
                    break;
                }
                ++p;
            }
        }
        if (!found)
        {
            g_missed = true;
            g_lastMiss = now;
            std::fprintf(stderr, "[font] the game's letters (KFONT type 4) not found in EE RAM yet (port 2700)\n");
            // port 2702: what the drawn font points at, for the log (a few times)
            if (g_hintHeader != 0u && g_missLogs < 3 && static_cast<uint64_t>(g_hintHeader) + 32u <= ramSize &&
                static_cast<uint64_t>(g_hintEntries) + 32u <= ramSize)
            {
                ++g_missLogs;
                std::fprintf(stderr, "[font] drawn font: letters header 0x%X:", g_hintHeader);
                for (int i = 0; i < 32; ++i)
                    std::fprintf(stderr, " %02X", ram[g_hintHeader + i]);
                std::fprintf(stderr, " | entries 0x%X:", g_hintEntries);
                for (int i = 0; i < 32; ++i)
                    std::fprintf(stderr, " %02X", ram[g_hintEntries + i]);
                std::fprintf(stderr, " (port 2702)\n");
            }
            return false;
        }
        const uint32_t n = letters.count & 0xFFFFu;
        g_lineHeight = static_cast<int>(letters.count >> 16);
        // the kerning section (type 3, 6 bytes each: left, right, adjust) ends where the letters' starts
        g_kern.clear();
        for (uint32_t back = 12u; back <= 0x4000u && back <= letters.at; back += 2u)
        {
            const uint32_t k = letters.at - back;
            if (rd16(ram + k) == 3u && rd16(ram + k + 2u) == 1u && k + 12u + rd32(ram + k + 4u) == letters.at &&
                rd32(ram + k + 4u) == rd32(ram + k + 8u) * 6u)
            {
                const uint32_t pairs = rd32(ram + k + 8u);
                for (uint32_t i = 0; i < pairs; ++i)
                {
                    const uint8_t *p = ram + k + 12u + 6u * i;
                    g_kern[{rd16(p), rd16(p + 2u)}] = static_cast<int16_t>(rd16(p + 4u));
                }
                break;
            }
        }
        // every letter unpacked into one atlas: rows of letters, 2 texels apart (bilinear sampling stays inside)
        g_letters.clear();
        constexpr int kAtlasW = 512, kPad = 2;
        struct Unpacked
        {
            Letter l;
            std::vector<uint8_t> alpha;
        };
        std::vector<Unpacked> all;
        all.reserve(n);
        const uint32_t bitmaps = letters.entries + 16u * n, bitsEnd = letters.entries + letters.size; // (port 2702)
        for (uint32_t i = 0; i < n; ++i)
        {
            const uint8_t *e = ram + letters.entries + 16u * i;
            Unpacked u;
            u.l.code = rd16(e);
            u.l.adv = rd16(e + 2u);
            u.l.xoff = static_cast<int8_t>(e[4]);
            u.l.yoff = static_cast<int8_t>(e[5]);
            u.l.w = e[6];
            u.l.h = e[7];
            uint32_t bits = 0;
            if (u.l.w && u.l.h && bitsAt(ramSize, bitmaps, bitsEnd, rd32(e + 8u), rd16(e + 12u), bits))
                u.alpha = unpack(ram + bits, rd16(e + 12u), u.l.w, u.l.h);
            else if (u.l.w && u.l.h)
                u.alpha.assign(static_cast<size_t>(u.l.w) * u.l.h, 0u);
            all.push_back(std::move(u));
        }
        int x = kPad, y = kPad, rowH = 0;
        for (auto &u : all)
        {
            if (!u.l.w || !u.l.h)
                continue;
            if (x + u.l.w + kPad > kAtlasW)
            {
                x = kPad;
                y += rowH + kPad;
                rowH = 0;
            }
            u.l.u0 = static_cast<float>(x);
            u.l.v0 = static_cast<float>(y);
            x += u.l.w + kPad;
            rowH = std::max(rowH, static_cast<int>(u.l.h));
        }
        int atlasH = 16;
        while (atlasH < y + rowH + kPad)
            atlasH *= 2;
        g_atlas.assign(static_cast<size_t>(kAtlasW) * static_cast<size_t>(atlasH) * 4u, 0u);
        for (size_t i = 0; i < g_atlas.size(); i += 4u)
            g_atlas[i] = g_atlas[i + 1u] = g_atlas[i + 2u] = 255u; // white; the letter is the alpha
        for (auto &u : all)
        {
            Letter l = u.l;
            if (l.w && l.h)
            {
                const int ax = static_cast<int>(l.u0), ay = static_cast<int>(l.v0);
                for (int yy = 0; yy < l.h; ++yy)
                    for (int xx = 0; xx < l.w; ++xx)
                        g_atlas[(static_cast<size_t>(ay + yy) * kAtlasW + static_cast<size_t>(ax + xx)) * 4u + 3u] =
                            u.alpha[static_cast<size_t>(yy * l.w + xx)];
                l.u0 = static_cast<float>(ax) / kAtlasW;
                l.v0 = static_cast<float>(ay) / static_cast<float>(atlasH);
                l.u1 = static_cast<float>(ax + l.w) / kAtlasW;
                l.v1 = static_cast<float>(ay + l.h) / static_cast<float>(atlasH);
                l.inAtlas = true;
                l.ax = ax;
                l.ay = ay;
            }
            g_letters[l.code] = l;
        }
        g_atlasW = kAtlasW;
        g_atlasH = atlasH;
        g_atlas1x = g_atlas; // port 2800
        g_atlas1xH = atlasH;
        g_sectionAt = letters.at;
        g_texelScale = 1.0f;
        ++g_generation;
        g_ready = true;
        std::fprintf(stderr, "[font] the game's letters found at 0x%X: %u letters, line height %d, %zu kerning pairs, atlas %dx%d (port 2700)\n",
                     letters.at, n, g_lineHeight, g_kern.size(), g_atlasW, g_atlasH);
        return true;
    }

    void NoteFont(const uint8_t *ram, uint32_t ramSize, uint32_t font)
    {
        font = ps2xRamOff9711(font);
        if (!ram || font < 0x1000u || static_cast<uint64_t>(font) + 0x5Cu > ramSize)
            return;
        const uint32_t header = ps2xRamOff9711(rd32(ram + font + 0x54u)), entries = ps2xRamOff9711(rd32(ram + font + 0x58u));
        std::lock_guard<std::mutex> lock(g_mutex);
        if (g_ready || g_hintHeader != 0u) // (the first font drawn is FontEUR in every language but Japanese)
            return;
        if (header >= 0x1000u && header + 16u <= ramSize && entries >= 0x1000u && entries + 16u <= ramSize)
        {
            g_hintHeader = header;
            g_hintEntries = entries;
            g_missed = false; // (look again at once)
        }
    }

    // port 10000: another font: everything read from the old one let go, the new one's letters found from its object
    namespace
    {
        uint32_t g_switches10000 = 0;
    }
    void Forget10000(const uint8_t *ram, uint32_t ramSize, uint32_t font)
    {
        {
            std::lock_guard<std::mutex> lock(g_mutex);
            g_ready = false;
            g_letters.clear();
            g_kern.clear();
            g_hintHeader = 0u;
            g_hintEntries = 0u;
            g_missed = false;
            g_missLogs = 0;
            ++g_switches10000;
        }
        NoteFont(ram, ramSize, font); // (where its letters are, for LoadFromRam to look first)
        std::fprintf(stderr, "[font] port 10000: the game draws with another font (0x%X): its letters read again\n", font);
    }
    uint32_t Switches10000()
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        return g_switches10000;
    }

    bool Ready()
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        return g_ready;
    }

    int LineHeight()
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        return g_lineHeight;
    }

    float Measure(const std::string &utf8, float scale)
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        static thread_local std::vector<uint32_t> cps;
        decodeUtf8(utf8, cps);
        float w = 0.0f;
        uint32_t prev = 0;
        for (uint32_t cp : cps)
        {
            const Letter *l = find(cp);
            if (!l)
                continue;
            if (prev)
            {
                const auto k = g_kern.find({static_cast<uint16_t>(prev), static_cast<uint16_t>(l->code)});
                if (k != g_kern.end())
                    w += k->second;
            }
            w += l->adv;
            prev = l->code;
        }
        return w * scale;
    }

    void Layout(const std::string &utf8, float x, float baseline, float scale, std::vector<Quad> &out)
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        static thread_local std::vector<uint32_t> cps;
        decodeUtf8(utf8, cps);
        float pen = 0.0f; // game pixels
        uint32_t prev = 0;
        for (uint32_t cp : cps)
        {
            const Letter *l = find(cp);
            if (!l)
                continue;
            if (prev)
            {
                const auto k = g_kern.find({static_cast<uint16_t>(prev), static_cast<uint16_t>(l->code)});
                if (k != g_kern.end())
                    pen += k->second;
            }
            if (l->inAtlas)
            {
                Quad q;
                q.x0 = x + (pen + l->xoff) * scale;
                q.y0 = baseline + l->yoff * scale;
                q.x1 = q.x0 + l->w * scale;
                q.y1 = q.y0 + l->h * scale;
                q.u0 = l->u0;
                q.v0 = l->v0;
                q.u1 = l->u1;
                q.v1 = l->v1;
                out.push_back(q);
            }
            pen += l->adv;
            prev = l->code;
        }
    }

    uint32_t AtlasGeneration()
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        return g_generation;
    }

    bool AtlasCopy(std::vector<uint8_t> &rgba, int &w, int &h)
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        if (g_atlas.empty())
            return false;
        rgba = g_atlas;
        w = g_atlasW;
        h = g_atlasH;
        return true;
    }

    void SetAtlas(const uint8_t *rgba, int w, int h, const std::vector<AtlasUv> &uvs, float texelScale)
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        if (!rgba || w <= 0 || h <= 0)
            return;
        g_atlas.assign(rgba, rgba + static_cast<size_t>(w) * static_cast<size_t>(h) * 4u);
        g_atlasW = w;
        g_atlasH = h;
        g_texelScale = texelScale > 0.0f ? texelScale : 1.0f;
        for (auto &kv : g_letters)
            kv.second.inAtlas = false;
        for (const AtlasUv &uv : uvs)
        {
            auto it = g_letters.find(uv.code);
            if (it == g_letters.end())
                continue;
            it->second.u0 = uv.u0;
            it->second.v0 = uv.v0;
            it->second.u1 = uv.u1;
            it->second.v1 = uv.v1;
            it->second.inAtlas = it->second.w && it->second.h;
        }
        ++g_generation;
        std::fprintf(stderr, "[font] atlas swapped: %dx%d, %zu letters, %.2f texels per game pixel (port 2700)\n", w, h, uvs.size(),
                     g_texelScale);
    }

    float AtlasTexelScale()
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        return g_texelScale;
    }

    // port 2800
    void RestoreAtlas()
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        if (!g_ready || g_atlas1x.empty())
            return;
        g_atlas = g_atlas1x;
        g_atlasW = 512;
        g_atlasH = g_atlas1xH;
        g_texelScale = 1.0f;
        for (auto &kv : g_letters)
        {
            Letter &l = kv.second;
            l.inAtlas = l.w && l.h;
            if (!l.inAtlas)
                continue;
            l.u0 = static_cast<float>(l.ax) / 512.0f;
            l.v0 = static_cast<float>(l.ay) / static_cast<float>(g_atlas1xH);
            l.u1 = static_cast<float>(l.ax + l.w) / 512.0f;
            l.v1 = static_cast<float>(l.ay + l.h) / static_cast<float>(g_atlas1xH);
        }
        ++g_generation;
        std::fprintf(stderr, "[font] atlas back to the game's own 1x letters (port 2800)\n");
    }

    bool Glyphs(std::vector<GlyphBits> &out, uint32_t &sectionAt, int &lineHeight)
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        out.clear();
        if (!g_ready || g_atlas1x.empty())
            return false;
        sectionAt = g_sectionAt;
        lineHeight = g_lineHeight;
        out.reserve(g_letters.size());
        for (const auto &kv : g_letters)
        {
            const Letter &l = kv.second;
            GlyphBits g;
            g.code = l.code;
            g.w = l.w;
            g.h = l.h;
            if (l.w && l.h)
            {
                g.nib.resize(static_cast<size_t>(l.w) * l.h);
                for (int y = 0; y < l.h; ++y)
                    for (int x = 0; x < l.w; ++x)
                        g.nib[static_cast<size_t>(y * l.w + x)] = static_cast<uint8_t>(
                            g_atlas1x[(static_cast<size_t>(l.ay + y) * 512u + static_cast<size_t>(l.ax + x)) * 4u + 3u] / 17u);
            }
            out.push_back(std::move(g));
        }
        return true;
    }

    // port 2801
    bool GlyphsAt(const uint8_t *ram, uint32_t ramSize, uint32_t header, uint32_t entries, std::vector<GlyphBits> &out,
                  int &lineHeight)
    {
        out.clear();
        header = ps2xRamOff9711(header);
        entries = ps2xRamOff9711(entries);
        if (!ram || header < 0x1000u || static_cast<uint64_t>(header) + 16u > ramSize)
            return false;
        Section s;
        if (!(entries >= 0x1000u && letterSectionAt(ram, ramSize, header, s, entries)) && !letterSectionAt(ram, ramSize, header, s))
            return false;
        const uint32_t n = s.count & 0xFFFFu;
        lineHeight = static_cast<int>(s.count >> 16);
        const uint32_t bitmaps = s.entries + 16u * n, bitsEnd = s.entries + s.size;
        out.reserve(n);
        for (uint32_t i = 0; i < n; ++i)
        {
            const uint8_t *e = ram + s.entries + 16u * i;
            GlyphBits g;
            g.code = rd16(e);
            g.w = e[6];
            g.h = e[7];
            uint32_t bits = 0;
            if (g.w && g.h && bitsAt(ramSize, bitmaps, bitsEnd, rd32(e + 8u), rd16(e + 12u), bits))
            {
                g.nib = unpack(ram + bits, rd16(e + 12u), g.w, g.h);
                for (uint8_t &v : g.nib)
                    v = static_cast<uint8_t>(v / 17u);
            }
            out.push_back(std::move(g));
        }
        return true;
    }
} // namespace ps2xfont
