// sho patch 0173: the game's 2D for the librw picture (see runtime/ps2x_ui2d.h)
#include "runtime/ps2x_ui2d.h"
#include "ps2x_debug_tools.h" // port 6405: repeated diagnostic lines only with debug\sho_debug.dll
#include "ps2x_hd_font.h" // port 2800
#include "ps2x_hd_pics.h" // port 2802
#include "ps2x_hd_bg.h" // port 2804

#include "runtime/gs/gs_types.h"
#include "runtime/gs/ps2_gs_memory.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <deque>
#include <functional>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <memory>
#include <mutex>
#include <unordered_map>

bool ps2xPcRendererLibrw(); // ps2_runtime.cpp: RENDERER = GPU + LIBRW

#include "runtime/ps2x_movie_frames.h" // port 4801
#if __has_include("ps2x_mem_5900.h") // port 8205: the room-load count (port 5908)
#include "ps2x_mem_5900.h"
#define PS2X_UI2D_8205 1
#endif
bool ps2xNativeMovieShowing4825(uint64_t &serial); // port 4825 (Kernel/Stubs/MPEG.cpp)

namespace
{
    constexpr uint32_t kMem = 4u * 1024u * 1024u;
    constexpr uint32_t kPages = kMem / 8192u;

    bool envOff(const char *name)
    {
        const char *e = std::getenv(name);
        return e && e[0] == '0';
    }

    // ---------------------------------------------------------------- the CPU copy of GS memory (uploads only)
    std::vector<uint8_t> s_mem;     // kMem bytes, made at the first upload
    uint64_t s_event = 0;           // counts uploads and draws, for the pages' "last written by"
    uint64_t s_pageUpload[kPages] = {};
    uint64_t s_pageDraw[kPages] = {};
    // sho patch 0185: draws that also wrote the top byte of 32-bit words (not a 24-bit frame / depth buffer, top byte
    // not masked): the only ones that touch what 8H / 4HL / 4HH textures keep there
    uint64_t s_pageDrawHigh[kPages] = {};
    uint64_t s_pageHash[kPages] = {};
    uint64_t s_pageHashAt[kPages] = {}; // s_pageUpload when s_pageHash was taken (0: never)

    GSTransferCommand s_xfer{};
    uint32_t s_xferX = 0, s_xferY = 0, s_xferDone = 0, s_xferTotal = 0;
    bool s_xferOn = false;

    struct PageGeom
    {
        uint32_t w, h;
    };
    PageGeom pageGeom(uint32_t psm)
    {
        switch (psm)
        {
        case GS_PSM_CT16: case GS_PSM_CT16S: case GS_PSM_Z16: case GS_PSM_Z16S: return {64u, 64u};
        case GS_PSM_T8: return {128u, 64u};
        case GS_PSM_T4: return {128u, 128u};
        default: return {64u, 32u}; // 32 / 24-bit and the 8H / 4HL / 4HH ones (32-bit layout)
        }
    }
    // the pages a rectangle of a buffer lies in (bp in 256-byte blocks, bw in 64-pixel units)
    template <typename F>
    void forPages(uint32_t bp, uint32_t bw, uint32_t psm, uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1, F &&f)
    {
        const PageGeom g = pageGeom(psm);
        const uint32_t wide = std::max(1u, (std::max(1u, bw) * 64u + g.w - 1u) / g.w);
        const uint32_t first = bp / 32u, extra = (bp % 32u) != 0u ? 1u : 0u;
        x1 = std::min(x1, 2047u);
        y1 = std::min(y1, 2047u);
        for (uint32_t py = y0 / g.h; py <= y1 / g.h; ++py)
            for (uint32_t px = x0 / g.w; px <= x1 / g.w + extra; ++px)
                f((first + py * wide + px) % kPages);
    }
    void markUpload(uint32_t bp, uint32_t bw, uint32_t psm, uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1)
    {
        const uint64_t e = ++s_event;
        forPages(bp, bw, psm, x0, y0, x1, y1, [&](uint32_t p) { s_pageUpload[p] = e; });
    }
    // sho patch 0195: what last drew into each page, for the log of textures left out (0x1nnnn FRAME fbp, 0x2nnnn Z
    // zbp, 0x3nnnn a GS->GS copy from block page nnnn, 0x4nnnn a clear of fbp)
    uint32_t s_pageWho[kPages] = {};
    uint32_t s_who = 0;
    uint8_t s_fbpFbw[512] = {}; // sho patch 0212: each FRAME's width (64-pixel units) when it was last drawn / cleared
    void markDraw(uint32_t bp, uint32_t bw, uint32_t psm, uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1, bool topByte = true)
    {
        const uint64_t e = ++s_event;
        const uint32_t who = s_who;
        // (sho patch 0203) a draw never goes past its buffer's width (the GS clips to the scissor, which games keep
        // inside it); past it, forPages would count pages of the next row
        x1 = std::min(x1, std::max(1u, bw) * 64u - 1u);
        if (x0 > x1)
            return;
        if (psm == GS_PSM_CT24 || psm == GS_PSM_Z24)
            topByte = false;
        forPages(bp, bw, psm, x0, y0, x1, y1, [&](uint32_t p)
        {
            s_pageDraw[p] = e;
            s_pageWho[p] = who;
            if (topByte)
                s_pageDrawHigh[p] = e;
        });
    }
    bool highBytePsm(uint32_t psm) { return psm == GS_PSM_T8H || psm == GS_PSM_T4HL || psm == GS_PSM_T4HH; }
    bool pagesUploaded(uint32_t bp, uint32_t bw, uint32_t psm, uint32_t w, uint32_t h)
    {
        bool ok = true;
        // (sho patch 0185: a texture kept in the top byte (8H / 4HL / 4HH: fonts often sit there, over a 24-bit frame or
        // depth buffer) only cares about draws that wrote that byte)
        const uint64_t *drawn = highBytePsm(psm) ? s_pageDrawHigh : s_pageDraw;
        forPages(bp, bw, psm, 0u, 0u, w - 1u, h - 1u, [&](uint32_t p) { ok = ok && drawn[p] < s_pageUpload[p] + (s_pageUpload[p] == 0u && drawn[p] == 0u ? 1u : 0u); });
        return ok;
    }
    // (sho patch 0195) the first page that keeps a texture out: drawn by the GS since its upload, or never uploaded
    int blockingPage(uint32_t bp, uint32_t bw, uint32_t psm, uint32_t w, uint32_t h)
    {
        int found = -1;
        const uint64_t *drawn = highBytePsm(psm) ? s_pageDrawHigh : s_pageDraw;
        forPages(bp, bw, psm, 0u, 0u, w - 1u, h - 1u, [&](uint32_t p)
        {
            if (found < 0 && !(drawn[p] < s_pageUpload[p] + (s_pageUpload[p] == 0u && drawn[p] == 0u ? 1u : 0u)))
                found = static_cast<int>(p);
        });
        return found;
    }
    struct SkipInfo
    {
        uint64_t count = 0;
        int page = -1;
        uint32_t who = 0;
        bool neverUploaded = false;
    };
    struct FrameCopy // sho patch 0277: a GS->GS copy out of a frame buffer
    {
        uint32_t srcFbp, dbp, dbw, sx, sy, dx, dy, w, h;
        uint64_t at;
    };
    std::vector<FrameCopy> s_frameCopies;
    uint64_t s_logFrameCopyDraws = 0;
    std::unordered_map<uint64_t, SkipInfo> s_skips; // by texture (tbp, tbw, psm, size), for the log
    uint64_t pageHash(uint32_t p)
    {
        if (s_pageHashAt[p] != s_pageUpload[p] + 1u)
        {
            uint64_t h = 1469598103934665603ull;
            const uint64_t *q = reinterpret_cast<const uint64_t *>(s_mem.data() + static_cast<size_t>(p) * 8192u);
            for (int i = 0; i < 1024; ++i)
                h = (h ^ q[i]) * 1099511628211ull;
            s_pageHash[p] = h;
            s_pageHashAt[p] = s_pageUpload[p] + 1u;
        }
        return s_pageHash[p];
    }
    uint64_t mix(uint64_t h, uint64_t v) { return (h ^ (v + 0x9E3779B97F4A7C15ull + (h << 6) + (h >> 2))) * 1099511628211ull; }

    void writePixel(uint32_t psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y, uint32_t v)
    {
        uint8_t *m = s_mem.data();
        x &= 2047u;
        y &= 2047u;
        switch (psm)
        {
        case GS_PSM_CT32: GSMem::WriteCT32(m, bp, bw, x, y, v); break;
        case GS_PSM_Z32: GSMem::WriteZ32(m, bp, bw, x, y, v); break;
        case GS_PSM_CT24: GSMem::WriteCT24(m, bp, bw, x, y, v); break;
        case GS_PSM_Z24: GSMem::WriteZ24(m, bp, bw, x, y, v); break;
        case GS_PSM_CT16: GSMem::WriteCT16(m, bp, bw, x, y, v); break;
        case GS_PSM_CT16S: GSMem::WriteCT16S(m, bp, bw, x, y, v); break;
        case GS_PSM_Z16: GSMem::WriteZ16(m, bp, bw, x, y, v); break;
        case GS_PSM_Z16S: GSMem::WriteZ16S(m, bp, bw, x, y, v); break;
        case GS_PSM_T8: GSMem::WriteP8(m, bp, bw, x, y, v); break;
        case GS_PSM_T8H: GSMem::WriteP8H(m, bp, bw, x, y, v); break;
        case GS_PSM_T4: GSMem::WriteP4(m, bp, bw, x, y, v); break;
        case GS_PSM_T4HL: GSMem::WriteP4HL(m, bp, bw, x, y, v); break;
        case GS_PSM_T4HH: GSMem::WriteP4HH(m, bp, bw, x, y, v); break;
        default: break;
        }
    }
    uint32_t readPixelIn(uint8_t *m, uint32_t psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y);
    uint32_t readPixel(uint32_t psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y)
    {
        return readPixelIn(s_mem.data(), psm, bp, bw, x, y);
    }
    // sho patch 0262: the same, from any copy of GS memory (the GPU's, read back)
    uint32_t readPixelIn(uint8_t *m, uint32_t psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y)
    {
        x &= 2047u;
        y &= 2047u;
        switch (psm)
        {
        case GS_PSM_CT32: return GSMem::ReadCT32(m, bp, bw, x, y);
        case GS_PSM_Z32: return GSMem::ReadZ32(m, bp, bw, x, y);
        case GS_PSM_CT24: return GSMem::ReadCT24(m, bp, bw, x, y);
        case GS_PSM_Z24: return GSMem::ReadZ24(m, bp, bw, x, y);
        case GS_PSM_CT16: return GSMem::ReadCT16(m, bp, bw, x, y);
        case GS_PSM_CT16S: return GSMem::ReadCT16S(m, bp, bw, x, y);
        case GS_PSM_Z16: return GSMem::ReadZ16(m, bp, bw, x, y);
        case GS_PSM_Z16S: return GSMem::ReadZ16S(m, bp, bw, x, y);
        case GS_PSM_T8: return GSMem::ReadP8(m, bp, bw, x, y);
        case GS_PSM_T8H: return GSMem::ReadP8H(m, bp, bw, x, y);
        case GS_PSM_T4: return GSMem::ReadP4(m, bp, bw, x, y);
        case GS_PSM_T4HL: return GSMem::ReadP4HL(m, bp, bw, x, y);
        case GS_PSM_T4HH: return GSMem::ReadP4HH(m, bp, bw, x, y);
        default: return 0u;
        }
    }

    // ---------------------------------------------------------------- textures, decoded from the copy
    struct TexEntry
    {
        std::shared_ptr<const Ps2xUi2DTexture> tex;
        uint64_t lastUsed = 0;
    };
    std::unordered_map<uint64_t, TexEntry> s_texCache;
    size_t s_texBytes = 0;
    uint64_t s_presents = 0;
    uint32_t s_newTextures = 0;
    double s_decodeMs = 0.0;

    bool indexed(uint32_t psm) { return psm == GS_PSM_T8 || psm == GS_PSM_T8H || psm == GS_PSM_T4 || psm == GS_PSM_T4HL || psm == GS_PSM_T4HH; }
    bool fourBit(uint32_t psm) { return psm == GS_PSM_T4 || psm == GS_PSM_T4HL || psm == GS_PSM_T4HH; }

    uint32_t expand(uint32_t psm, uint32_t raw, const GSTexaReg &texa)
    {
        if (psm == GS_PSM_CT16 || psm == GS_PSM_CT16S)
        {
            const uint32_t r = (raw & 31u) << 3, g = ((raw >> 5) & 31u) << 3, b = ((raw >> 10) & 31u) << 3;
            const uint32_t a = (raw & 0x8000u) ? texa.ta1 : ((texa.aem && (raw & 0x7FFFu) == 0u) ? 0u : texa.ta0);
            return r | (g << 8) | (b << 16) | (a << 24);
        }
        if (psm == GS_PSM_CT24)
        {
            const uint32_t a = (texa.aem && (raw & 0xFFFFFFu) == 0u) ? 0u : texa.ta0;
            return (raw & 0xFFFFFFu) | (a << 24);
        }
        return raw;
    }

    // the key: what the texture is (TEX0, TEXA, CLUT) and what its memory holds now
    uint64_t textureKey(const GSDrawState &st, uint32_t w, uint32_t h)
    {
        const GSTex0Reg &t = st.context.tex0;
        uint64_t k = mix(0x5A17u, t.tbp0 | (static_cast<uint64_t>(t.tbw) << 20) | (static_cast<uint64_t>(t.psm) << 28) |
                                      (static_cast<uint64_t>(t.tw) << 36) | (static_cast<uint64_t>(t.th) << 40));
        if (indexed(t.psm))
        {
            k = mix(k, t.cbp | (static_cast<uint64_t>(t.cpsm) << 20) | (static_cast<uint64_t>(t.csm) << 26) | (static_cast<uint64_t>(t.csa) << 28) |
                           (static_cast<uint64_t>(st.texclut.cbw) << 36) | (static_cast<uint64_t>(st.texclut.cou) << 44) | (static_cast<uint64_t>(st.texclut.cov) << 50));
            forPages(t.cbp, std::max<uint32_t>(1u, st.texclut.cbw), t.cpsm, 0u, 0u, 15u, 15u + st.texclut.cov, [&](uint32_t p) { k = mix(k, pageHash(p)); });
        }
        const uint32_t cps = indexed(t.psm) ? t.cpsm : t.psm;
        if (cps == GS_PSM_CT16 || cps == GS_PSM_CT16S || cps == GS_PSM_CT24)
            k = mix(k, st.texa.ta0 | (static_cast<uint32_t>(st.texa.ta1) << 8) | (st.texa.aem ? 0x10000u : 0u));
        forPages(t.tbp0, t.tbw, t.psm, 0u, 0u, w - 1u, h - 1u, [&](uint32_t p) { k = mix(k, pageHash(p)); });
        return k | 1u;
    }

    std::shared_ptr<const Ps2xUi2DTexture> decodeTexture(const GSDrawState &st, uint32_t w, uint32_t h, uint64_t key)
    {
        auto it = s_texCache.find(key);
        if (it != s_texCache.end())
        {
            it->second.lastUsed = s_presents;
            return it->second.tex;
        }
        const auto t0 = std::chrono::steady_clock::now();
        const GSTex0Reg &t = st.context.tex0;
        auto out = std::make_shared<Ps2xUi2DTexture>();
        out->key = key;
        out->width = static_cast<int>(w);
        out->height = static_cast<int>(h);
        out->rgba.resize(static_cast<size_t>(w) * h * 4u);
        uint32_t clut[256] = {};
        if (indexed(t.psm))
        {
            // as GSCpuBackend::LoadClutUnlocked reads it from memory (CSM1: bits 3 and 4 of the index swapped)
            const uint32_t n = fourBit(t.psm) ? 16u : 256u;
            for (uint32_t e = 0; e < n; ++e)
            {
                uint32_t sx, sy, sw = 1u;
                if (t.csm == 0u)
                {
                    const uint32_t si = (e & ~0x18u) | ((e & 0x08u) << 1u) | ((e & 0x10u) >> 1u);
                    sx = si & 0x0Fu;
                    sy = si >> 4u;
                }
                else
                {
                    sw = st.texclut.cbw ? st.texclut.cbw : 1u;
                    sx = (static_cast<uint32_t>(st.texclut.cou) << 4u) + e;
                    sy = st.texclut.cov;
                }
                clut[e] = expand(t.cpsm, readPixel(t.cpsm, t.cbp, sw, sx, sy), st.texa);
            }
        }
        const uint32_t bw = std::max<uint32_t>(1u, t.tbw);
        uint8_t *o = out->rgba.data();
        for (uint32_t y = 0; y < h; ++y)
            for (uint32_t x = 0; x < w; ++x, o += 4)
            {
                const uint32_t raw = readPixel(t.psm, t.tbp0, bw, x, y);
                const uint32_t c = indexed(t.psm) ? clut[raw & (fourBit(t.psm) ? 15u : 255u)] : expand(t.psm, raw, st.texa);
                std::memcpy(o, &c, 4);
            }
        s_texBytes += out->rgba.size();
        s_texCache[key] = TexEntry{out, s_presents};
        ++s_newTextures;
        s_decodeMs += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
        return out;
    }
    // ---------------------------------------------------------------- port 2800: HD FONTS
    // the 16 palette entries of a 4-bit texture, read as decodeTexture reads them
    void readClut16(const GSDrawState &st, uint32_t clut[16])
    {
        const GSTex0Reg &t = st.context.tex0;
        for (uint32_t e = 0; e < 16u; ++e)
        {
            uint32_t sx, sy, sw = 1u;
            if (t.csm == 0u)
            {
                const uint32_t si = (e & ~0x18u) | ((e & 0x08u) << 1u) | ((e & 0x10u) >> 1u);
                sx = si & 0x0Fu;
                sy = si >> 4u;
            }
            else
            {
                sw = st.texclut.cbw ? st.texclut.cbw : 1u;
                sx = (static_cast<uint32_t>(st.texclut.cou) << 4u) + e;
                sy = st.texclut.cov;
            }
            clut[e] = expand(t.cpsm, readPixel(t.cpsm, t.cbp, sw, sx, sy), st.texa);
        }
    }
    struct HdTexels
    {
        uint32_t psm, tbp0, tbw;
    };
    uint32_t hdTexel(const void *ctx, uint32_t x, uint32_t y)
    {
        const HdTexels &t = *static_cast<const HdTexels *>(ctx);
        return readPixel(t.psm, t.tbp0, t.tbw, x, y) & 15u;
    }
    // what each glyph cache texture and each letter quad on it turned out to be (by texture key, and its uvs)
    struct HdSeen
    {
        bool ok = false;
        float out[3][2] = {};
        int atlas = 0; // port 2801: 0 FontEUR's HD atlas, 1 FontJAP's
    };
    std::unordered_map<uint64_t, HdSeen> s_hdSeen;
    // port 2801: a texture key -> whether it has the glyph cache's palette, that palette, and its HD texture's key in
    // each atlas (0: not made yet; FontJAP's atlas is read later, on its own thread)
    struct HdTexOf
    {
        bool grey = false;
        uint32_t clut[16] = {};
        uint64_t key[2] = {0, 0};
    };
    std::unordered_map<uint64_t, HdTexOf> s_hdTexOf;
    std::unordered_map<uint64_t, std::shared_ptr<const Ps2xUi2DTexture>> s_hdTex;

    void trimTextures()
    {
        // port 8205: AT A LOADING SCREEN THE 2D PICTURES NOT IN USE GO (12-10: "less ram"; 5908's rule for the
        // other caches, "free what's not used ... there are per room loading screens"). The 2D cache's pictures (CPU
        // copies of the game's 2D textures, ~9 MB in a 12-10 run) otherwise stay up to 600 presents after their last use;
        // at a new room load (5908's count) every one not used in the last 2 presents is let go, made again from GS
        // memory if the game draws it again (as after the 600-present trim). PS2X_8205_OFF=1: as before
        bool roomLoad8205 = false;
#ifdef PS2X_UI2D_8205
        {
            static const bool on8205 = []
            {
                const char *e = std::getenv("PS2X_8205_OFF");
                const bool o = !(e && *e == '1');
                std::fprintf(stderr, "[ui2d] port 8205: 2D pictures not in use let go at loading screens%s\n", o ? " (PS2X_8205_OFF=1: kept)" : " - OFF");
                return o;
            }();
            static uint64_t s_loads8205 = 0;
            const uint64_t loads = on8205 ? ps2xRoomLoadCount5908() : 0u;
            if (on8205 && loads != s_loads8205)
            {
                s_loads8205 = loads;
                roomLoad8205 = true;
            }
        }
#endif
        const size_t before8205 = s_texBytes;
        for (auto it = s_texCache.begin(); it != s_texCache.end();)
        {
            const bool old = it->second.lastUsed + 600u < s_presents || ((s_texBytes > (384u << 20) || roomLoad8205) && it->second.lastUsed + 2u < s_presents);
            if (old)
            {
                s_texBytes -= it->second.tex->rgba.size();
                it = s_texCache.erase(it);
            }
            else
                ++it;
        }
        if (roomLoad8205)
            std::fprintf(stderr, "[ui2d] port 8205: loading screen: %.1f MB of 2D pictures let go (%.1f MB kept)\n",
                         (before8205 - s_texBytes) / 1048576.0, s_texBytes / 1048576.0);
    }

    // ---------------------------------------------------------------- the frames being drawn
    // sho patch 0202 (the frame assembly): one ordered stream per frame buffer being drawn: every flat draw, clear and
    // uploaded picture in the order the GS got them, and the place of the game's 3D among them (sceneAt: the index the
    // first screen-sized 3D batch landed at). Nothing is decided while recording; when the buffer is shown the stream
    // is handed over as a Ps2xUi2DFrame and ps2xUi2DAssignPasses decides, from each draw's place against the 3D, which
    // pass of librw's picture draws it (under its 3D, over it, alone, or not at all). 0173-0201's flags set while
    // recording (behind3D, clearLike, any3D, had3D) and the rules spread over the recorder and the window are gone.
    struct Stream
    {
        std::shared_ptr<Ps2xUi2DFrame> f;
        std::unordered_map<uint64_t, std::shared_ptr<const Ps2xUi2DTexture>> tex;
        int32_t sceneAt = -1;   // f->draws.size() when the scene's first screen-sized 3D batch was drawn; -1 none yet
        uint32_t scene3D = 0, small3D = 0;
        // sho patch 0203: every place screen-sized 3D was drawn (f->draws.size() then, once per place), and the last
        // one; resolveScene picks the scene from them at the hand-over (after the frame's last wipe that 3D followed)
        std::vector<int32_t> marks;
        int32_t lastMarkAt = -1;
        uint32_t sceneRestarts = 0;
        uint64_t touched = 0; // sho patch 0195: the present it was last drawn into (lists of buffers not shown yet go stale)
        // sho patch 0225: the frame finished in this buffer, closed when the game flipped the display onto it (the
        // stream as it stood then); the fields above go on with the next frame drawn into the buffer. The window
        // asks for its picture on its own clock: by the time it does, the game may have flipped and begun the next
        // frame into the very buffer it names, so the live stream is half a frame (a clear alone, or no HUD yet);
        // handed over, that half was shown for a window frame: words and fills flickered in and out (the loading
        // screens, the HUD, the burning house). The shown buffer's list is now the one closed at its flip.
        std::unique_ptr<Stream> done;
        bool elsewhere = false;    // (done only) 3D had been drawn into another buffer when it closed
        // sho patch 0295: the game thread's display flip count (see ps2xUi2DDisplayFlip) the GS had been given when
        // this stream was last drawn into: its tag, as the librw bridge tags a frame's models by the count when its
        // last model was drawn (both are the flips before the frame's end, whenever the flip itself comes)
        uint64_t flipNo = 0;
        bool hasScene() const { return sceneAt >= 0; }
        bool drawn() const { return (f && (!f->verts.empty() || f->skippedDrawnTex != 0u || f->skippedMasked != 0u)) || !marks.empty() || small3D != 0u; }
    };
    std::unordered_map<uint32_t, Stream> s_build;         // by FRAME's fbp
    // sho patch 0225: the game's display flips, in the GS's order. ps2xUi2DDisplayFlip is called from the privileged
    // register write (the GS thread, outside the backend's lock), so it only queues; the queue is taken, under that
    // lock, at the next draw, clear or present -- before them in the GS's order, since the GS thread runs the write
    // and its later draws one after the other.
    std::mutex s_flipMutex;
    struct FlipQueued // sho patch 0295 (was circuit, fbp)
    {
        uint8_t circuit;
        uint32_t fbp;
        uint64_t flipNo;
    };
    std::vector<FlipQueued> s_flipQueue;
    uint64_t s_flipNoSeen = 0; // sho patch 0295: the newest flip number taken (the GS's order)
    uint32_t s_dispFbp[2] = {~0u, ~0u};                    // what each circuit shows, as the GS has it
    uint64_t s_lastFlipAt = 0;                             // s_presents + 1 when a flip was last taken (0: never)
    uint64_t s_logFlips = 0, s_logDoneShown = 0, s_logHeldBack = 0, s_logQuietShown = 0;
    std::unordered_map<uint32_t, uint64_t> s_shownFbp;    // fbp -> the present it was last shown at
    bool s_sceneElsewhere = false; // screen-sized 3D drawn into any buffer since the last frame was handed over
    Stream &streamOf(uint32_t fbp)
    {
        auto bit = s_build.find(fbp);
        if (bit == s_build.end())
            bit = s_build.emplace(fbp, Stream{}).first;
        Stream &b = bit->second;
        if (!b.f)
            b.f = std::make_shared<Ps2xUi2DFrame>();
        b.touched = s_presents;
        b.flipNo = s_flipNoSeen; // sho patch 0295
        return b;
    }
    // sho patch 0225: the flips queued since, in order: a circuit shown another frame buffer closes that buffer's
    // stream (the frame the game just finished in it); what the game draws into it next starts a fresh one
    void takeFlips()
    {
        // port 12429: the taken flips' list is kept and handed back empty to the queue next time, so neither list is
        // made anew on the PC heap each frame (run 130 call chains #3). Same flips, same order. PS2X_12429_OFF=1: a
        // new list each time, as before.
        static const bool s_on12429 = [] {
            const char *e = std::getenv("PS2X_12429_OFF");
            return !(e && e[0] == '1');
        }();
        static thread_local std::vector<FlipQueued> t_taken12429;
        std::vector<FlipQueued> fresh;
        std::vector<FlipQueued> &q = s_on12429 ? t_taken12429 : fresh;
        q.clear();
        {
            std::lock_guard<std::mutex> lock(s_flipMutex);
            q.swap(s_flipQueue);
        }
        for (const FlipQueued &fq : q)
        {
            const uint8_t circuit = fq.circuit;
            const uint32_t fbp = fq.fbp;
            s_flipNoSeen = std::max(s_flipNoSeen, fq.flipNo); // sho patch 0295
            if (circuit > 1u || s_dispFbp[circuit] == fbp)
                continue;
            s_dispFbp[circuit] = fbp;
            s_lastFlipAt = s_presents + 1u;
            ++s_logFlips;
            auto bit = s_build.find(fbp);
            if (bit == s_build.end() || !bit->second.drawn())
                continue; // (nothing drawn into it since it was last handed over: nothing to close)
            Stream &b = bit->second;
            std::unique_ptr<Stream> closed = std::make_unique<Stream>(std::move(b));
            closed->done.reset(); // (an older closed frame the window never asked for: gone, as on the GS)
            closed->elsewhere = s_sceneElsewhere;
            s_sceneElsewhere = false;
            b = Stream{};
            b.touched = s_presents;
            b.done = std::move(closed);
            ++s_event; // (0189's "nothing new since the last present" must not keep the old list past this flip)
        }
    }
    uint64_t s_lastBgUpload[kPages] = {};                 // per page: s_event when it was last shown (uploads since: fresh)

    std::mutex s_pubMutex;
    std::shared_ptr<const Ps2xUi2DFrame> s_latest;
    // sho patch 0295: the last lists handed over (newest last), for the one that goes with librw's 3D (under s_pubMutex)
    std::deque<std::shared_ptr<const Ps2xUi2DFrame>> s_recent;
    void publishLatest(std::shared_ptr<const Ps2xUi2DFrame> f)
    {
        s_latest = f;
        s_recent.push_back(std::move(f));
        while (s_recent.size() > 6u)
            s_recent.pop_front();
    }
    // sho patch 0241: the last list handed over for each frame buffer (shown again when nothing new went into it)
    std::unordered_map<uint32_t, std::pair<std::shared_ptr<const Ps2xUi2DFrame>, uint64_t>> s_lastOf; // (and the present)
    std::unordered_map<uint64_t, bool> s_movieKeys4850; // port 4850: backgrounds that were the PC's movie picture
    uint64_t s_logMovieAgain4850 = 0;             // port 4850: lists shown again with a new movie picture
    uint64_t s_logKeptOf = 0;
    std::atomic<uint64_t> s_serial{0};

    // log, every 5 s
    std::chrono::steady_clock::time_point s_lastLog{};
    uint64_t s_logFrames = 0, s_logSprites = 0, s_logTris = 0, s_logDraws = 0, s_logSkipDrawn = 0, s_logSkipMasked = 0,
             s_logBg = 0, s_log3D = 0;
    uint64_t s_logUnder = 0, s_logOver = 0, s_logSkipClear = 0, s_logSkipDepth = 0, s_logSmall3D = 0; // sho patch 0202
    uint64_t s_logRestarts = 0; // sho patch 0203: frames whose scene came after a wipe that followed earlier 3D

    // ---------------------------------------------------------------- sho patch 0185: pictures uploaded into a frame buffer
    // The boot screens (memory card checks, the language choice) and some stills don't draw their words and pictures:
    // the game uploads them as small image tiles straight into the frame buffer it shows, and leaves them there for
    // as long as the screen is up. Each run of such uploads becomes a picture in the frame's list, in its place among
    // the draws, and stays (for the next frames too) until something opaque is drawn over it or 3D covers the frame.
    struct FbRect
    {
        uint32_t x0, y0, x1, y1; // inclusive, PS2 pixels
    };
    struct FbPicture
    {
        FbRect r;
        std::shared_ptr<const Ps2xUi2DTexture> tex;
        bool thisFrame = false; // already in this frame's list
        // sho patch 0233: which of its pixels opaque draws (any shape) have covered since it was uploaded; when all
        // are, it's gone from the frame buffer, as on the GS (0185 only dropped it under one opaque sprite)
        std::vector<uint8_t> cov;
        uint32_t covered = 0;
        // sho patch 0240: cov is now how much of each pixel is still the picture's (255 = all, 0 = drawn over): a
        // see-through draw over it (a fade to black) leaves its share, (1 - alpha), on the GS, and the next frame's
        // fade draws over that again, so on the GS it goes dark within a few frames. librw drew the kept picture
        // fresh every frame under only that frame's fade: the main menu's last picture (the Silent Hill logo) stayed
        // on the loading screen. Now it's drawn at what's left of it (dim) and goes once nothing of it is left.
        float dim = 1.0f;     // what's left of it at the last present (the brightest pixel), drawn as its colour
        bool touched = false; // drawn over since the last present
        bool tinted = false;  // a colour (not black) was drawn into it: not dimmed, only dropped when gone
    };
    struct FbLayer
    {
        uint32_t fbw = 8, psm = GS_PSM_CT32;
        std::vector<FbRect> pending; // uploaded, not turned into pictures yet
        std::vector<FbPicture> pics;
        uint32_t added = 0;          // pictures made since the last present
    };
    std::unordered_map<uint32_t, FbLayer> s_fbLayer;     // by fbp
    std::unordered_map<uint32_t, uint64_t> s_frameTarget; // fbp -> present it was last drawn into (512+ wide)
    uint64_t s_logFbPics = 0;
    uint64_t s_logCopies2D = 0, s_logClears = 0; // sho patch 0195
    uint64_t s_logRepeats = 0; // sho patch 0189: presents of a frame already handed over (nothing new drawn)

    // (sho patch 0195) the other buffer of a double-buffered pair: one frame's size away from a shown one, as wide
    uint32_t s_shownH = 448u, s_shownFbw = 8u;
    bool otherOfPair(uint32_t fbp, uint32_t fbw);
    bool frameFormat(uint32_t psm) { return psm == GS_PSM_CT32 || psm == GS_PSM_CT24 || psm == GS_PSM_CT16 || psm == GS_PSM_CT16S; }
    bool inside(const FbRect &a, const FbRect &b) { return a.x0 >= b.x0 && a.y0 >= b.y0 && a.x1 <= b.x1 && a.y1 <= b.y1; }
    // one rectangle when two make one (side by side with the same rows, or stacked with the same columns, or one in the other)
    bool joinRects(FbRect &a, const FbRect &b)
    {
        if (inside(b, a))
            return true;
        if (inside(a, b)) { a = b; return true; }
        if (a.y0 == b.y0 && a.y1 == b.y1 && b.x0 <= a.x1 + 1u && a.x0 <= b.x1 + 1u)
        {
            a.x0 = std::min(a.x0, b.x0); a.x1 = std::max(a.x1, b.x1);
            return true;
        }
        if (a.x0 == b.x0 && a.x1 == b.x1 && b.y0 <= a.y1 + 1u && a.y0 <= b.y1 + 1u)
        {
            a.y0 = std::min(a.y0, b.y0); a.y1 = std::max(a.y1, b.y1);
            return true;
        }
        return false;
    }
    void fbUploaded(uint32_t fbp, uint32_t fbw, uint32_t psm, FbRect r)
    {
        FbLayer &l = s_fbLayer[fbp];
        if (!l.pending.empty() && (l.fbw != fbw || l.psm != psm))
            l.pending.clear();
        l.fbw = fbw;
        l.psm = psm;
        if (l.pending.size() >= 4096u)
            return;
        l.pending.push_back(r);
        // tiles of a grid: rows join into strips, strips into the block
        while (l.pending.size() >= 2u && joinRects(l.pending[l.pending.size() - 2u], l.pending.back()))
            l.pending.pop_back();
    }
    bool movie4801(Ps2xUi2DTexture &t, uint32_t psm, uint32_t w, uint32_t h, const GSTexaReg &texa, const std::function<void()> &readGs); // port 4803
    std::shared_ptr<const Ps2xUi2DTexture> fbPictureTexture(uint32_t fbp, const FbLayer &l, const FbRect &r)
    {
        const uint32_t w = r.x1 - r.x0 + 1u, h = r.y1 - r.y0 + 1u;
        uint64_t k = mix(0xF8B1u, fbp | (static_cast<uint64_t>(l.psm) << 12) | (static_cast<uint64_t>(l.fbw) << 18));
        k = mix(k, r.x0 | (static_cast<uint64_t>(r.y0) << 16) | (static_cast<uint64_t>(r.x1) << 32) | (static_cast<uint64_t>(r.y1) << 48));
        forPages(fbp * 32u, l.fbw, l.psm, r.x0, r.y0, r.x1, r.y1, [&](uint32_t p) { k = mix(k, pageHash(p)); });
        k |= 1u;
        auto it = s_texCache.find(k);
        if (it != s_texCache.end())
        {
            it->second.lastUsed = s_presents;
            return it->second.tex;
        }
        const auto t0 = std::chrono::steady_clock::now();
        auto t = std::make_shared<Ps2xUi2DTexture>();
        t->key = k;
        t->width = static_cast<int>(w);
        t->height = static_cast<int>(h);
        t->rgba.resize(static_cast<size_t>(w) * h * 4u);
        GSTexaReg texa{};
        texa.ta0 = 0x80u;
        texa.ta1 = 0x80u;
        // port 4803: movies come here (the 16 x 16 tiles the game uploads into the shown frame, joined), not the
        // whole-frame path above, so 4801's check of the decoder's pictures is made here too
        movie4801(*t, l.psm, w, h, texa, [&]
        {
            for (uint32_t y = 0; y < h; ++y)
                for (uint32_t x = 0; x < w; ++x)
                {
                    const uint32_t c = (expand(l.psm, readPixel(l.psm, fbp * 32u, std::max(1u, l.fbw), r.x0 + x, r.y0 + y), texa) & 0xFFFFFFu) | 0x80000000u;
                    std::memcpy(&t->rgba[(static_cast<size_t>(y) * w + x) * 4u], &c, 4);
                }
        });
        s_texBytes += t->rgba.size();
        s_texCache[k] = TexEntry{t, s_presents};
        ++s_newTextures;
        s_decodeMs += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
        return t;
    }
    // a picture as an opaque quad at the end of a list
    void pushPicture(Ps2xUi2DFrame &f, std::unordered_map<uint64_t, std::shared_ptr<const Ps2xUi2DTexture>> *have, const FbPicture &pic)
    {
        Ps2xUi2DDraw d;
        d.kind = Ps2xUi2DDraw::kPicture; // sho patch 0202
        d.texKey = pic.tex->key;
        d.tfx = 1; // DECAL: the picture's own colours
        d.tcc = 0;
        // sho patch 0240: faded by see-through dark draws in earlier frames: MODULATE by what's left of it
        const uint8_t lv = pic.dim < 0.995f ? static_cast<uint8_t>(std::lround(std::clamp(pic.dim, 0.0f, 1.0f) * 128.0f)) : 128u;
        if (lv != 128u)
            d.tfx = 0;
        d.abe = false;
        d.linear = true; // (as 0173's movie picture: smooth when the window scales it)
        d.wms = d.wmt = 1;
        bool known = false;
        if (have)
            known = !have->emplace(d.texKey, pic.tex).second;
        else
            for (const auto &t : f.textures)
                known = known || t->key == d.texKey;
        if (!known)
            f.textures.push_back(pic.tex);
        const float x0 = static_cast<float>(pic.r.x0), y0 = static_cast<float>(pic.r.y0);
        const float x1 = static_cast<float>(pic.r.x1 + 1u), y1 = static_cast<float>(pic.r.y1 + 1u);
        Ps2xUi2DVertex c[4] = {{x0, y0, 0.f, 0.f, {lv, lv, lv, 128}}, {x1, y0, 1.f, 0.f, {lv, lv, lv, 128}},
                               {x0, y1, 0.f, 1.f, {lv, lv, lv, 128}}, {x1, y1, 1.f, 1.f, {lv, lv, lv, 128}}};
        d.first = static_cast<uint32_t>(f.verts.size());
        d.count = 6u;
        f.verts.push_back(c[0]); f.verts.push_back(c[1]); f.verts.push_back(c[2]);
        f.verts.push_back(c[1]); f.verts.push_back(c[3]); f.verts.push_back(c[2]);
        f.draws.push_back(d);
    }

    bool otherOfPair(uint32_t fbp, uint32_t fbw)
    {
        if (fbw != s_shownFbw)
            return false;
        const uint32_t pages = (s_shownH + 31u) / 32u * fbw;
        for (const auto &e : s_shownFbp)
            if (fbp == e.first + pages || fbp + pages == e.first)
                return true;
        return false;
    }
    // the uploads waiting on a frame buffer become pictures (before the next draw into it, or when it's shown)
    void fbFinish(uint32_t fbp)
    {
        auto lit = s_fbLayer.find(fbp);
        if (lit == s_fbLayer.end() || lit->second.pending.empty() || s_mem.empty())
            return;
        FbLayer &l = lit->second;
        // (sho patch 0195: also a buffer not shown yet: the next one the game shows, drawn while the other is up)
        Stream *b = &streamOf(fbp);
        for (const FbRect &r : l.pending)
        {
            FbPicture pic;
            pic.r = r;
            pic.tex = fbPictureTexture(fbp, l, r);
            pic.thisFrame = b != nullptr;
            l.pics.erase(std::remove_if(l.pics.begin(), l.pics.end(), [&](const FbPicture &o) { return inside(o.r, r); }), l.pics.end());
            if (l.pics.size() >= 2048u)
                l.pics.erase(l.pics.begin());
            l.pics.push_back(pic);
            ++l.added;
            if (b && b->f->verts.size() < 600000u)
                pushPicture(*b->f, &b->tex, pic);
        }
        l.pending.clear();
    }

    // ---------------------------------------------------------------- sho patch 0195: copies out of 2D the GS drew
    // The menus' highlighted word (and other glows) are made on the GS: the game draws the word into a corner of the
    // frame, copies that corner's alpha out as a 4-bit texture (GS->GS copy T4HH -> T4 into 0x3E40 / 0x3E80), and
    // draws the glow with it. The CPU copy of GS memory never sees that drawing, so the texture was left out. When
    // everything drawn into the frame this frame is in its 2D list (no 3D), the copied corner is drawn again here on
    // the CPU from that list (what the shader does, at the GS's own pixels) and the copy is made from that.
    uint32_t texel(const Ps2xUi2DTexture &t, float u, float v, uint8_t wms, uint8_t wmt)
    {
        int x = static_cast<int>(std::floor(u * t.width)), y = static_cast<int>(std::floor(v * t.height));
        auto wrap = [](int a, int n, uint8_t mode) { return mode == 0u || mode == 3u ? ((a % n) + n) % n : std::clamp(a, 0, n - 1); };
        x = wrap(x, t.width, wms);
        y = wrap(y, t.height, wmt);
        uint32_t c;
        std::memcpy(&c, &t.rgba[(static_cast<size_t>(y) * t.width + x) * 4u], 4);
        return c;
    }

    // ---------------------------------------------------------------- sho patch 0240: pictures drawn over
    // How much of each pixel of the frame's kept pictures a draw leaves, worked out per pixel the way the GS blends:
    // (A - B) * C + D leaves k = ((A==Cd) - (B==Cd)) * C + (D==Cd) of what was there. k ~ 0 (no blending, Cs, a fade
    // at alpha 0x80) covers it (as 0233); 0 < k < 1 (a see-through fade) leaves k of it. The colour comes from the
    // vertices and, for a textured draw, the texture at that pixel; the alpha test is done per pixel too.
    uint64_t s_logPicsDimmed = 0, s_logPicsFaded = 0;
    void coverPictures(FbLayer &l, const GSDrawState &st, const GSVertex *v, bool sprite, int sx0, int sy0, int sx1, int sy1,
                       const Ps2xUi2DTexture *tex, uint32_t tw, uint32_t th)
    {
        const GSContext &ctx = st.context;
        if (l.pics.empty() || envOff("PS2X_UI2D_COVER") || (ctx.frame.fbmsk & 0x00FFFFFFu) != 0u || ((ctx.test >> 14) & 1u))
            return; // (some colour bits kept, or the destination alpha test: which pixels change isn't known here)
        const bool abe = st.prim.abe;
        const uint32_t A = ctx.alpha & 3u, B = (ctx.alpha >> 2) & 3u, C = (ctx.alpha >> 4) & 3u, D = (ctx.alpha >> 6) & 3u;
        const float fix = static_cast<float>((ctx.alpha >> 32) & 0xFFu) / 128.0f;
        if (abe && C == 1u)
            return; // (C = the frame's alpha: not known here)
        const bool ate = ctx.test & 1u;
        const uint32_t atst = (ctx.test >> 1) & 7u, aref = (ctx.test >> 4) & 0xFFu, afail = (ctx.test >> 12) & 3u;
        const bool tme = st.prim.tme;
        if (tme && !tex)
            return;
        const int n = sprite ? 2 : 3;
        const float ofx = static_cast<float>(ctx.xyoffset.ofx >> 4), ofy = static_cast<float>(ctx.xyoffset.ofy >> 4);
        float px[3] = {0, 0, 0}, py[3] = {0, 0, 0};
        for (int k = 0; k < n; ++k)
        {
            px[k] = v[k].x - ofx;
            py[k] = v[k].y - ofy;
        }
        const float area = sprite ? 1.0f : (px[1] - px[0]) * (py[2] - py[0]) - (px[2] - px[0]) * (py[1] - py[0]);
        if (!sprite && std::fabs(area) < 1e-6f)
            return;
        const float sgn = area > 0 ? 1.0f : -1.0f, aa = std::fabs(area);
        const float sxa = std::min(px[0], sprite ? px[1] : px[0]), sxb = std::max(px[0], sprite ? px[1] : px[0]);
        const float sya = std::min(py[0], sprite ? py[1] : py[0]), syb = std::max(py[0], sprite ? py[1] : py[0]);
        const bool iip = st.prim.iip;
        const uint8_t wms = ctx.clamp & 3u, wmt = (ctx.clamp >> 2) & 3u;
        // what is left of what was there at this pixel (1 = all of it; < 0 = the pixel isn't drawn); dark: no colour added
        auto leaves = [&](float x, float y, bool &dark) -> float
        {
            if (x < ctx.scissor.x0 || x > ctx.scissor.x1 + 1.0f || y < ctx.scissor.y0 || y > ctx.scissor.y1 + 1.0f)
                return -1.0f;
            float l0, l1, l2 = 0.0f; // the vertices' weights at this pixel
            if (sprite)
            {
                if (x < sxa || x > sxb || y < sya || y > syb)
                    return -1.0f;
                l0 = 0.0f; l1 = 1.0f; // (a sprite's colour is its second vertex's; its texture is spread across below)
            }
            else
            {
                const float e = -1e-3f * aa;
                const float w0 = ((px[1] - x) * (py[2] - y) - (px[2] - x) * (py[1] - y)) * sgn;
                const float w1 = ((px[2] - x) * (py[0] - y) - (px[0] - x) * (py[2] - y)) * sgn;
                const float w2 = ((px[0] - x) * (py[1] - y) - (px[1] - x) * (py[0] - y)) * sgn;
                if (w0 < e || w1 < e || w2 < e)
                    return -1.0f;
                l0 = std::max(0.0f, w0) / aa; l1 = std::max(0.0f, w1) / aa; l2 = std::max(0.0f, w2) / aa;
            }
            float cv[4];
            for (int k = 0; k < 4; ++k)
            {
                auto ch = [&](const GSVertex &p) -> float { return static_cast<float>(k == 0 ? p.r : k == 1 ? p.g : k == 2 ? p.b : p.a); };
                cv[k] = sprite ? ch(v[1]) : iip ? l0 * ch(v[0]) + l1 * ch(v[1]) + l2 * ch(v[2]) : ch(v[2]);
            }
            float cs[3] = {cv[0], cv[1], cv[2]}, as = cv[3];
            if (tme)
            {
                float u, vv;
                if (sprite)
                {
                    const float fx = sxb > sxa ? (x - px[0]) / (px[1] - px[0]) : 0.0f, fy = syb > sya ? (y - py[0]) / (py[1] - py[0]) : 0.0f;
                    if (st.prim.fst)
                    {
                        u = (v[0].u + (static_cast<float>(v[1].u) - v[0].u) * fx) / 16.0f / tw;
                        vv = (v[0].v + (static_cast<float>(v[1].v) - v[0].v) * fy) / 16.0f / th;
                    }
                    else
                    {
                        const float q = std::fabs(v[1].q) > 1e-20f ? v[1].q : 1.0f;
                        u = (v[0].s + (v[1].s - v[0].s) * fx) / q;
                        vv = (v[0].t + (v[1].t - v[0].t) * fy) / q;
                    }
                }
                else if (st.prim.fst)
                {
                    u = (l0 * v[0].u + l1 * v[1].u + l2 * v[2].u) / 16.0f / tw;
                    vv = (l0 * v[0].v + l1 * v[1].v + l2 * v[2].v) / 16.0f / th;
                }
                else
                {
                    float q = l0 * v[0].q + l1 * v[1].q + l2 * v[2].q;
                    q = std::fabs(q) > 1e-20f ? q : 1.0f;
                    u = (l0 * v[0].s + l1 * v[1].s + l2 * v[2].s) / q;
                    vv = (l0 * v[0].t + l1 * v[1].t + l2 * v[2].t) / q;
                }
                const uint32_t t = texel(*tex, u, vv, wms, wmt);
                const float tc[4] = {static_cast<float>(t & 0xFFu), static_cast<float>((t >> 8) & 0xFFu),
                                     static_cast<float>((t >> 16) & 0xFFu), static_cast<float>(t >> 24)};
                const uint32_t tfx = ctx.tex0.tfx;
                const bool tcc = ctx.tex0.tcc;
                for (int k = 0; k < 3; ++k)
                    cs[k] = tfx == 1u ? tc[k] : tc[k] * cv[k] / 128.0f + (tfx >= 2u ? cv[3] : 0.0f);
                as = !tcc ? cv[3] : tfx == 0u ? tc[3] * cv[3] / 128.0f : tfx == 2u ? tc[3] + cv[3] : tc[3];
            }
            as = std::min(as, 255.0f);
            if (ate)
            {
                const uint32_t ai = static_cast<uint32_t>(as);
                const bool pass = atst == 1u || (atst == 2u && ai < aref) || (atst == 3u && ai <= aref) || (atst == 4u && ai == aref) ||
                                  (atst == 5u && ai >= aref) || (atst == 6u && ai > aref) || (atst == 7u && ai != aref);
                if (!pass && afail != 1u && afail != 3u)
                    return -1.0f; // (colour not written)
            }
            const float bright = std::max(cs[0], std::max(cs[1], cs[2]));
            if (!abe)
            {
                dark = true; // (all of it gone; its colour is the draw's own, drawn in the list)
                return 0.0f;
            }
            const float cc = C == 0u ? as / 128.0f : fix;
            const float kd = ((A == 1u ? 1.0f : 0.0f) - (B == 1u ? 1.0f : 0.0f)) * cc + (D == 1u ? 1.0f : 0.0f);
            const float ks = ((A == 0u ? 1.0f : 0.0f) - (B == 0u ? 1.0f : 0.0f)) * cc + (D == 0u ? 1.0f : 0.0f);
            dark = kd <= 0.02f || ks <= 0.0f || ks * bright <= 6.0f;
            return std::clamp(kd, 0.0f, 1.0f);
        };
        for (FbPicture &o : l.pics)
        {
            const int x0 = std::max<int>(static_cast<int>(o.r.x0), sx0), y0 = std::max<int>(static_cast<int>(o.r.y0), sy0);
            const int x1 = std::min<int>(static_cast<int>(o.r.x1), sx1), y1 = std::min<int>(static_cast<int>(o.r.y1), sy1);
            if (x0 > x1 || y0 > y1)
                continue;
            const uint32_t w = o.r.x1 - o.r.x0 + 1u, h = o.r.y1 - o.r.y0 + 1u;
            if (o.cov.empty())
                o.cov.assign(static_cast<size_t>(w) * h, 255u);
            for (int y = y0; y <= y1; ++y)
                for (int x = x0; x <= x1; ++x)
                {
                    uint8_t &c = o.cov[static_cast<size_t>(y - o.r.y0) * w + (x - o.r.x0)];
                    if (c <= 3u)
                        continue;
                    bool dark = true;
                    const float k = leaves(x + 0.5f, y + 0.5f, dark);
                    if (k < 0.0f || k >= 0.999f)
                        continue;
                    // (sho patch 0242: rounded down: rounded to nearest, a 7% grain laid over it every frame (k 0.93)
                    // stopped at 7/255 of it left, so the loading screen kept the vibration screen's picture)
                    const uint8_t nc = static_cast<uint8_t>(std::floor(c * k));
                    if (nc == c)
                        continue;
                    c = nc;
                    o.touched = true;
                    o.tinted = o.tinted || (!dark && k > 0.02f);
                    if (c <= 3u)
                        ++o.covered;
                }
        }
        const size_t before = l.pics.size();
        l.pics.erase(std::remove_if(l.pics.begin(), l.pics.end(), [](const FbPicture &o)
        {
            return !o.cov.empty() && o.covered >= o.cov.size();
        }), l.pics.end());
        s_logPicsFaded += before - l.pics.size();
    }
    void rasterList(const Stream &b, uint32_t fbp, uint32_t fbw, uint32_t rx0, uint32_t ry0, uint32_t rw, uint32_t rh, std::vector<uint32_t> &px)
    {
        // what the frame held before: the uploads (a movie, the boot pictures) as the CPU copy has them
        px.assign(static_cast<size_t>(rw) * rh, 0u);
        for (uint32_t y = 0; y < rh; ++y)
            for (uint32_t x = 0; x < rw; ++x)
                px[y * rw + x] = readPixel(GS_PSM_CT32, fbp * 32u, std::max(1u, fbw), rx0 + x, ry0 + y);
        const Ps2xUi2DFrame &f = *b.f;
        for (const Ps2xUi2DDraw &d : f.draws)
        {
            if (d.pictureOf) // (sho patch 0277: librw's own picture: not in the CPU copy)
                continue;
            const Ps2xUi2DTexture *tex = nullptr;
            if (d.texKey)
            {
                auto it = b.tex.find(d.texKey);
                if (it == b.tex.end())
                    for (const auto &t : f.textures)
                        if (t->key == d.texKey)
                            tex = t.get();
                if (it != b.tex.end())
                    tex = it->second.get();
                if (!tex || tex->width <= 0 || tex->height <= 0)
                    continue;
            }
            for (uint32_t i = d.first; i + 2u < d.first + d.count && i + 2u < f.verts.size(); i += 3u)
            {
                const Ps2xUi2DVertex &A = f.verts[i], &B = f.verts[i + 1u], &C = f.verts[i + 2u];
                const float den = (B.x - A.x) * (C.y - A.y) - (C.x - A.x) * (B.y - A.y);
                if (std::fabs(den) < 1e-6f)
                    continue;
                const int bx0 = std::max<int>(static_cast<int>(rx0), static_cast<int>(std::floor(std::min({A.x, B.x, C.x}))));
                const int by0 = std::max<int>(static_cast<int>(ry0), static_cast<int>(std::floor(std::min({A.y, B.y, C.y}))));
                const int bx1 = std::min<int>(static_cast<int>(rx0 + rw) - 1, static_cast<int>(std::ceil(std::max({A.x, B.x, C.x}))));
                const int by1 = std::min<int>(static_cast<int>(ry0 + rh) - 1, static_cast<int>(std::ceil(std::max({A.y, B.y, C.y}))));
                for (int y = by0; y <= by1; ++y)
                    for (int x = bx0; x <= bx1; ++x)
                    {
                        const float cx = x + 0.5f, cy = y + 0.5f;
                        const float w1 = ((cx - A.x) * (C.y - A.y) - (C.x - A.x) * (cy - A.y)) / den;
                        const float w2 = ((B.x - A.x) * (cy - A.y) - (cx - A.x) * (B.y - A.y)) / den;
                        const float w0 = 1.0f - w1 - w2;
                        if (w0 < -1e-5f || w1 < -1e-5f || w2 < -1e-5f)
                            continue;
                        float vc[4];
                        for (int k = 0; k < 4; ++k)
                            vc[k] = w0 * A.rgba[k] + w1 * B.rgba[k] + w2 * C.rgba[k];
                        float c[4] = {vc[0], vc[1], vc[2], vc[3]};
                        if (tex)
                        {
                            const uint32_t t = texel(*tex, w0 * A.u + w1 * B.u + w2 * C.u, w0 * A.v + w1 * B.v + w2 * C.v, d.wms, d.wmt);
                            const float tc[4] = {float(t & 255u), float((t >> 8) & 255u), float((t >> 16) & 255u), float(t >> 24)};
                            if (d.tfx == 0) { for (int k = 0; k < 3; ++k) c[k] = tc[k] * vc[k] / 128.0f; c[3] = d.tcc ? tc[3] * vc[3] / 128.0f : vc[3]; }
                            else if (d.tfx == 1) { for (int k = 0; k < 3; ++k) c[k] = tc[k]; c[3] = d.tcc ? tc[3] : vc[3]; }
                            else { for (int k = 0; k < 3; ++k) c[k] = tc[k] * vc[k] / 128.0f + vc[3]; c[3] = d.tcc ? (d.tfx == 2 ? tc[3] + vc[3] : tc[3]) : vc[3]; }
                        }
                        for (float &k : c)
                            k = std::clamp(std::floor(k + 0.5f), 0.0f, 255.0f);
                        bool writeRgb = true, writeA = !d.alphaKept;
                        if (d.ate)
                        {
                            bool pass = true;
                            switch (d.atst)
                            {
                            case 0: pass = false; break;
                            case 2: pass = c[3] < d.aref; break;
                            case 3: pass = c[3] <= d.aref; break;
                            case 4: pass = c[3] == d.aref; break;
                            case 5: pass = c[3] >= d.aref; break;
                            case 6: pass = c[3] > d.aref; break;
                            case 7: pass = c[3] != d.aref; break;
                            default: break;
                            }
                            if (!pass)
                            {
                                if (d.afail == 0u || d.afail == 2u) continue;        // KEEP / ZB_ONLY: nothing in the frame
                                if (d.afail == 3u) writeA = false;                   // RGB_ONLY
                            }
                        }
                        uint32_t &o = px[(y - ry0) * rw + (x - rx0)];
                        const float dst[4] = {float(o & 255u), float((o >> 8) & 255u), float((o >> 16) & 255u), float(o >> 24)};
                        float out[3] = {c[0], c[1], c[2]};
                        if (d.abe)
                        {
                            const float Cv = d.c == 0 ? c[3] : (d.c == 1 ? dst[3] : float(d.fix));
                            for (int k = 0; k < 3; ++k)
                            {
                                const float a = d.a == 0 ? c[k] : (d.a == 1 ? dst[k] : 0.0f);
                                const float bb = d.b == 0 ? c[k] : (d.b == 1 ? dst[k] : 0.0f);
                                const float dd = d.d == 0 ? c[k] : (d.d == 1 ? dst[k] : 0.0f);
                                out[k] = std::clamp(std::floor((a - bb) * Cv / 128.0f + dd), 0.0f, 255.0f);
                            }
                        }
                        uint32_t r = o;
                        if (writeRgb)
                            r = (r & 0xFF000000u) | uint32_t(out[0]) | (uint32_t(out[1]) << 8) | (uint32_t(out[2]) << 16);
                        if (writeA)
                            r = (r & 0x00FFFFFFu) | (uint32_t(c[3]) << 24);
                        o = r;
                    }
            }
        }
    }
    bool copyFromDrawn2D(const GSTransferCommand &c)
    {
        const auto &bb = c.bitbltbuf;
        const uint32_t sp = bb.spsm;
        if (envOff("PS2X_UI2D_COPY2D") || bb.sbp % 32u != 0u || bb.sbw < 8u)
            return false;
        if (sp != GS_PSM_CT32 && sp != GS_PSM_CT24 && sp != GS_PSM_T8H && sp != GS_PSM_T4HL && sp != GS_PSM_T4HH)
            return false;
        auto bit = s_build.find(bb.sbp / 32u);
        if (bit == s_build.end() || !bit->second.f || bit->second.hasScene() || bit->second.touched != s_presents)
            return false;
        const uint32_t w = c.trxreg.rrw, h = c.trxreg.rrh;
        if (w * h > 512u * 512u)
            return false;
        std::vector<uint32_t> px;
        rasterList(bit->second, bb.sbp / 32u, bb.sbw, c.trxpos.ssax, c.trxpos.ssay, w, h, px);
        for (uint32_t y = 0; y < h; ++y)
            for (uint32_t x = 0; x < w; ++x)
            {
                const uint32_t v = px[y * w + x];
                uint32_t out = v;
                if (sp == GS_PSM_CT24) out = v & 0xFFFFFFu;
                else if (sp == GS_PSM_T8H) out = v >> 24;
                else if (sp == GS_PSM_T4HL) out = (v >> 24) & 15u;
                else if (sp == GS_PSM_T4HH) out = v >> 28;
                writePixel(bb.dpsm, bb.dbp, std::max<uint32_t>(1u, bb.dbw), c.trxpos.dsax + x, c.trxpos.dsay + y, out);
            }
        ++s_logCopies2D;
        return true;
    }
    // sho patch 0209: a texture the game drew itself into a buffer that isn't shown, all in 2D this frame (the elevator
    // panel: drawn into FRAME 0xE0, block 0x1C00, as 448x224 of sprites, then pasted on screen as a 512x256 CT32
    // texture in 64 strips). The buffer's 2D list is redrawn on the CPU (as 0195 does for GS->GS copies) over what the
    // CPU copy held, written back as if uploaded, and the list starts again from there, so the texture is in librw's
    // picture. Not for a buffer with 3D in it (librw can't redraw the GS's 3D on the CPU) or a shown one.
    uint64_t s_logTargets2D = 0, s_logTargetsBaked = 0;
    // a 2D-only list of a buffer that isn't shown: whether it can be redrawn on the CPU (no 3D, nothing left out)
    bool redrawable2D(const Stream &b)
    {
        return b.f && !b.hasScene() && b.small3D == 0u && !b.f->draws.empty() && b.f->skippedDrawnTex == 0u && b.f->skippedMasked == 0u &&
               std::none_of(b.f->draws.begin(), b.f->draws.end(), [](const Ps2xUi2DDraw &d) { return d.pictureOf != 0u; }); // (0277)
    }
    // the buffer's list redrawn into the CPU copy over w x h at its start, if every page there that wasn't uploaded
    // since was last drawn by this buffer's own 2D draws or clears (not depth writes, not a GS->GS copy: in play 0xE0
    // is the depth buffer and its pages hold the GS's 3D depth); the list then starts again from there
    bool bakeList(Stream &b, uint32_t fbp, uint32_t tbw, uint32_t w, uint32_t h)
    {
        bool own = true, any = false;
        forPages(fbp * 32u, tbw, GS_PSM_CT32, 0u, 0u, w - 1u, h - 1u, [&](uint32_t p)
        {
            if (s_pageDraw[p] < s_pageUpload[p] + (s_pageUpload[p] == 0u && s_pageDraw[p] == 0u ? 1u : 0u))
                return;
            any = true;
            own = own && (s_pageWho[p] == (0x10000u | fbp) || s_pageWho[p] == (0x40000u | fbp));
        });
        if (!any || !own)
            return false;
        std::vector<uint32_t> px;
        rasterList(b, fbp, tbw, 0u, 0u, w, h, px);
        for (uint32_t y = 0; y < h; ++y)
            for (uint32_t x = 0; x < w; ++x)
                writePixel(GS_PSM_CT32, fbp * 32u, tbw, x, y, px[y * w + x]);
        markUpload(fbp * 32u, tbw, GS_PSM_CT32, 0u, 0u, w - 1u, h - 1u);
        // the list is in the CPU copy now: later draws go on top of it
        b.f = std::make_shared<Ps2xUi2DFrame>();
        b.tex.clear();
        b.marks.clear();
        b.lastMarkAt = -1;
        b.scene3D = b.small3D = 0;
        return true;
    }
    bool redrawTarget(const GSContext &ctx, uint32_t tw, uint32_t th)
    {
        const GSTex0Reg &t = ctx.tex0;
        if (envOff("PS2X_UI2D_TARGET2D") || t.tbp0 % 32u != 0u || t.tbw < 8u || (t.psm != GS_PSM_CT32 && t.psm != GS_PSM_CT24))
            return false;
        const uint32_t fbp = t.tbp0 / 32u;
        if (s_shownFbp.count(fbp) != 0u)
            return false;
        auto bit = s_build.find(fbp);
        if (bit == s_build.end() || !redrawable2D(bit->second) || bit->second.touched + 1u < s_presents)
            return false; // (3D, or draws it couldn't redraw: the GS's picture of it can't be made on the CPU)
        const uint32_t w = std::min<uint32_t>(tw, t.tbw * 64u), h = std::min<uint32_t>(th, 1024u);
        if (!bakeList(bit->second, fbp, t.tbw, w, h))
            return false;
        ++s_logTargets2D;
        return pagesUploaded(t.tbp0, t.tbw, t.psm, tw, th);
    }
    // sho patch 0271: the elevator panel was missing the first time it was used (11-09 14:34; shown again, it was
    // there). The game puts the panel together in 0xE0 some presents before it pastes it on screen the first time; a
    // list of a buffer that isn't shown goes after 4 presents without a draw (0195), and 0209 redraws only a list
    // still kept, so the first paste found neither the list nor an upload and was left out. Now a 2D-only list of a
    // buffer that isn't shown is redrawn into the CPU copy when it goes (over the part of the buffer it drew into, at
    // least 8 x 64 wide like 0209's), so the texture is there whenever it is pasted later. PS2X_UI2D_TARGET2D=0 off
    void bakeStale(Stream &b, uint32_t fbp)
    {
        if (envOff("PS2X_UI2D_TARGET2D") || envOff("PS2X_UI2D_BAKE2D") || s_mem.empty() || !redrawable2D(b))
            return;
        const uint32_t fbw = s_fbpFbw[fbp & 511u];
        if (fbw < 8u || fbw > 16u)
            return;
        float maxX = 0.0f, maxY = 0.0f;
        for (const Ps2xUi2DVertex &v : b.f->verts)
        {
            maxX = std::max(maxX, v.x);
            maxY = std::max(maxY, v.y);
        }
        const uint32_t w = std::min<uint32_t>(fbw * 64u, static_cast<uint32_t>(std::ceil(maxX)) + 1u);
        const uint32_t h = std::min<uint32_t>(1024u, static_cast<uint32_t>(std::ceil(maxY)) + 1u);
        if (w < 2u || h < 2u)
            return;
        if (bakeList(b, fbp, fbw, w, h))
            ++s_logTargetsBaked;
    }
    // sho patch 0212: a texture the game drew in 3D into a small raster of its own (the inventory: each item's picture
    // drawn by the item camera, the STATUS picture of Travis, into 128x64 rasters at block 0x3D00-0x3E00, fbw 2;
    // gs_tricks (c)), then put on screen as 2D sprites. librw can't draw those on the CPU, but in GPU + LIBRW the GS
    // still draws them: its memory is read back (everything queued drawn first) and the texture's pages copied into
    // the CPU copy as if uploaded. Only for rasters at most 256 pixels wide that aren't a shown buffer (or its pair)
    // and only their own draws / clears: the frame copies, depth palettes and shadow buffers of play stay left out,
    // and a read-back (a wait for the GPU) only happens when such a raster was drawn again.
    const uint8_t *(*s_gsRead)(void *) = nullptr;
    void *s_gsReadCtx = nullptr;
    uint64_t s_logGsReads = 0;
    uint64_t s_logGsReadsWide = 0; // sho patch 0257
    // sho patch 0257: wide: the frame being drawn has no 3D (a menu-like screen: the Iron Lung's panel, the 11-09
    // list sanitarium 3). There a raster wider than 256 is read back too: the panel's picture is put together by the
    // game in a buffer it doesn't show (left_out_drawn_textures=2 in capture 23, nothing but the needles, a lamp and
    // the cursor in librw). 0209 redraws such a buffer from its own list only while that list is kept (4 presents),
    // so when the panel was put together earlier than that (its first showing) it was left out; shown again it was
    // put together right before, and came out. In play (3D in the frame) nothing changes. PS2X_UI2D_GSREAD_WIDE=0 off
    // sho patch 0298: 11-10 ("make it work exactly like PS2Recomp"): the elevator panel sits at block 0x1C00, the
    // depth buffer of play, and the game's first panel frame comes right after a frame with 3D, so 0257's read (which
    // wants the last shown frame without 3D too, and only pages the GS drew in 2D or cleared) left it out while the GS
    // renderer, sampling its own memory, showed it. screen2D: this frame has no 3D so far; then a texture librw's copy
    // can't vouch for is read from GS memory (the same bytes the GS renderer samples), also over pages last written as
    // a depth buffer, as wide as 0257's. Frame copies (0277's) and shown buffers stay as before. PS2X_UI2D_GSREAD_2D=0 off
    uint64_t s_logGsReads2D = 0;
    // port 2143: 11-23 (F9s of 5:33 PM): the elevator panel was missing the first time it was opened (only the
    // cursor on a flat colour in librw; the GS showed the panel), and there the second time (F9 of 5:34 PM). Both times
    // the game pastes its 512 x 512 panel picture in a frame with no 3D; the first time it sat at block 0x2F80 (pages
    // 0x17C on), not in play's depth buffer like the second time (block 0x2300), so 0298's read, which takes only a
    // depth buffer's pages or 0257's 2D-drawn ones, refused it and the draw was left out (left_out_drawn_textures=2,
    // the panel's call to RwIm2D unmatched). Now, in such a frame, a texture 512 wide or more is read from GS memory
    // (what the GS renderer samples) whoever last wrote its pages, unless a page is a shown frame buffer's or its pair's,
    // or a GS->GS copy from one (librw's own picture there: frame copies stay 0277's). PS2X_UI2D_GSREAD_2D_ANY=0 off
    uint64_t s_logGsReadsAny2D = 0, s_logGsReadsRefused2D = 0;
    // port 4400: 11-25 (F9 01 of 7:39 PM CT): the pill puzzle was missing the first time it was opened (only the
    // cursor on black in librw; the GS showed the cabinet). The game draws the puzzle's picture once into the shown
    // buffer 0x0, copies it with a GS->GS copy into block 0x2F80 (512 x 512) and pastes that copy every frame, with no
    // 3D. 0277's frame-copy draw didn't take it (0 such draws in the log) and 2143 refuses a copy out of a shown buffer,
    // so the paste was left out every frame ("left out: texture block 0x2f80 ... a GS->GS copy from page 0x0" x114).
    // Same kind of picture as the elevator panel (0271 / 0298 / 2143) and the Iron Lung panel (0257): one the game
    // puts together once in GS memory, on the screens seen first. Now, when this frame AND the buffer's last shown frame
    // have no 3D (a menu-like screen, not play), a 512-wide picture copied out of a shown buffer is read from GS memory
    // too, after 0277 had its turn (the door's fade still goes 0277's way). Read only, GS memory is not changed.
    // PS2X_4400_OFF=1: as before
    uint64_t s_log4400Reads = 0;
    // port 4801: MOVIES FROM THE DECODER. A movie picture is decoded on the PC (MPEG.cpp, ffmpeg), copied into the
    // game's image buffer, and the game uploads it into the frame in 16x16 tiles (BuildTileUploadPacket 0x181AA8).
    // librw took the picture back out of GS memory (the "uploaded straight into the shown frame" picture above). Now it
    // can take it from the decoder's own last pictures instead: each is turned into what the GS would hold for it (the
    // frame's format, alpha 0x80). While GS memory is there (default) the frame is read as before and the decoder's
    // pictures are checked against it pixel by pixel and counted, so the log shows whether the decoder alone gives the
    // same movie. PS2X_4801_NO_GS=1: the decoder's newest picture is used without reading GS memory at all (how
    // movies will be drawn once the GS is gone; outside the movie black). PS2X_4801_OFF=1: no check. Read only.
    uint64_t s_log4801Used[4] = {}, s_log4801NoGs = 0, s_log4801Missed = 0;
    bool s_log4801MissShown = false;
    uint32_t asGs4801(uint32_t psm, const uint8_t *rgb, const GSTexaReg &texa)
    {
        uint32_t raw;
        if (psm == GS_PSM_CT16 || psm == GS_PSM_CT16S)
            raw = (rgb[0] >> 3) | ((rgb[1] >> 3) << 5) | ((rgb[2] >> 3) << 10) | 0x8000u; // (alpha 0x80: the top bit)
        else
            raw = rgb[0] | (rgb[1] << 8) | (rgb[2] << 16) | 0x80000000u;
        return (expand(psm, raw, texa) & 0xFFFFFFu) | 0x80000000u;
    }
    // port 4803: 4801's check as one piece, used by both the whole-frame path and the uploaded-picture path
    // (fbPictureTexture, where movies really come through). readGs fills t from GS memory as before. Returns true
    // when t holds the decoder's picture (the same pixels as GS memory, or with PS2X_4801_NO_GS=1 the decoder's).
    bool movie4801(Ps2xUi2DTexture &t, uint32_t psm, uint32_t w, uint32_t h, const GSTexaReg &texa, const std::function<void()> &readGs)
    {
        static const bool s_off4801 = [] { const char *e = std::getenv("PS2X_4801_OFF"); return e && *e == '1'; }(),
                          // port 4824: on by default (all 588 pictures matched the GS's, 4803; the newest is at most one
                          // picture, 33 ms, ahead of the one the game uploaded). PS2X_4801_NO_GS=0: read GS memory as before
                          s_noGs4801 = [] { const char *e = std::getenv("PS2X_4801_NO_GS"); return !(e && *e == '0'); }();
        Ps2xMovieFrame4801 mf[3];
        // (port 4824: without the GS check, only while the game is still asking for pictures, 150 ms: a big picture
        // the game uploads just after a movie, a loading screen, is not taken for the movie)
        const int64_t fresh4824 = s_noGs4801 ? 150000000ll : 500000000ll;
        const int nmf = s_off4801 || ps2xNowNs4801() - g_ps2xLastMovieNs.load(std::memory_order_relaxed) >= fresh4824
                            ? 0 : ps2xMovieFrames4801(mf, 3);
        const auto fits = [&](int i)
        {
            return mf[i].rgba && mf[i].width > 0 && mf[i].height > 0 &&
                   static_cast<uint32_t>(mf[i].width) <= w && static_cast<uint32_t>(mf[i].height) <= h &&
                   mf[i].rgba->size() >= static_cast<size_t>(mf[i].width) * mf[i].height * 4u;
        };
        // (only a picture at least half the movie's size is taken as the movie: small uploads, a menu's words, are not)
        const bool big = nmf && fits(0) && w * 2u >= static_cast<uint32_t>(mf[0].width) && h * 2u >= static_cast<uint32_t>(mf[0].height);
        if (s_noGs4801 && big)
        {
            const uint32_t mw = static_cast<uint32_t>(mf[0].width), mh = static_cast<uint32_t>(mf[0].height);
            const uint32_t ox = (w - mw) / 2u, oy = (h - mh) / 2u;
            for (uint32_t y = 0; y < h; ++y)
                for (uint32_t x = 0; x < w; ++x)
                {
                    const uint32_t c = x < ox || y < oy || x >= ox + mw || y >= oy + mh ? 0x80000000u
                        : asGs4801(psm, &(*mf[0].rgba)[((static_cast<size_t>(y - oy) * mw) + (x - ox)) * 4u], texa);
                    std::memcpy(&t.rgba[(static_cast<size_t>(y) * w + x) * 4u], &c, 4);
                }
            ++s_log4801NoGs;
            return true;
        }
        readGs();
        if (!big)
            return false;
        for (int i = 0; i < nmf; ++i)
        {
            if (!fits(i))
                continue;
            const uint32_t mw = static_cast<uint32_t>(mf[i].width), mh = static_cast<uint32_t>(mf[i].height);
            const uint32_t ox = (w - mw) / 2u, oy = (h - mh) / 2u; // (the same size as the picture, or centred in it)
            bool same = true;
            for (uint32_t y = 0; y < h && same; ++y)
                for (uint32_t x = 0; x < w; ++x)
                {
                    uint32_t c;
                    std::memcpy(&c, &t.rgba[(static_cast<size_t>(y) * w + x) * 4u], 4);
                    const uint32_t d = x < ox || y < oy || x >= ox + mw || y >= oy + mh ? 0x80000000u
                        : asGs4801(psm, &(*mf[i].rgba)[((static_cast<size_t>(y - oy) * mw) + (x - ox)) * 4u], texa);
                    if (c != d)
                    {
                        if (!s_log4801MissShown && i == nmf - 1)
                        {
                            s_log4801MissShown = true;
                            std::fprintf(stderr, "[ui2d] port 4801: movie picture %ux%u in frame picture %ux%u (psm 0x%x): none of the decoder's last %d matched; newest: first difference at %u,%u: GS %06x, decoder %06x\n",
                                         static_cast<unsigned>(mf[0].width), static_cast<unsigned>(mf[0].height), w, h, psm, nmf, x, y,
                                         c & 0xFFFFFFu, d & 0xFFFFFFu);
                        }
                        same = false;
                        break;
                    }
                }
            if (same)
            {
                ++s_log4801Used[std::min(i, 3)];
                return true;
            }
        }
        ++s_log4801Missed;
        return false;
    }
    // port 4825: the picture of the movie the PC plays (MPEG.cpp) over the whole shown frame, as the GS would hold it
    // (the frame's format, alpha 0x80), centred, black around it; none decoded yet: black
    void nativeMovieTexture4825(Ps2xUi2DTexture &t, uint32_t psm, uint32_t w, uint32_t h)
    {
        Ps2xMovieFrame4801 mf[1];
        const bool have = ps2xMovieFrames4801(mf, 1) == 1 && mf[0].rgba && mf[0].width > 0 && mf[0].height > 0 &&
                          mf[0].rgba->size() >= static_cast<size_t>(mf[0].width) * mf[0].height * 4u;
        GSTexaReg texa{};
        texa.ta0 = 0x80u;
        texa.ta1 = 0x80u;
        const uint32_t mw = have ? std::min<uint32_t>(w, static_cast<uint32_t>(mf[0].width)) : 0u;
        const uint32_t mh = have ? std::min<uint32_t>(h, static_cast<uint32_t>(mf[0].height)) : 0u;
        const uint32_t ox = (w - mw) / 2u, oy = (h - mh) / 2u;
        for (uint32_t y = 0; y < h; ++y)
            for (uint32_t x = 0; x < w; ++x)
            {
                const uint32_t c = x < ox || y < oy || x >= ox + mw || y >= oy + mh ? 0x80000000u
                    : asGs4801(psm, &(*mf[0].rgba)[((static_cast<size_t>(y - oy) * static_cast<uint32_t>(mf[0].width)) + (x - ox)) * 4u], texa);
                std::memcpy(&t.rgba[(static_cast<size_t>(y) * w + x) * 4u], &c, 4);
            }
    }
    bool pageOfShownPair(uint32_t page)
    {
        const uint32_t pages = (s_shownH + 31u) / 32u * std::max(1u, s_shownFbw);
        for (const auto &e : s_shownFbp)
        {
            const uint32_t lo = e.first >= pages ? e.first - pages : 0u;
            if (page >= lo && page < e.first + 2u * pages)
                return true;
        }
        return false;
    }
    // port 4403: 11-25 (F11 burst 04 of 8:46 PM CT): the save menu blinked in librw: every third game frame
    // (lists 146437, 146440, 146443) its 512 x 512 paper picture, pasted over the 3D room as 2 triangles, was left out
    // (left_out_drawn_textures 179 -> 181) and the room showed through under the menu words; the GS's picture was
    // steady. The texture is checked whole (512 x 512) though the paste only shows the rows on screen; pages past
    // what it samples that the GS drew into since (a pass the game draws every third frame) kept it out. Now, when the
    // whole texture fails, only the texels the visible part of the draw reads are checked (the draw's uv box, cut to
    // the scissor); if those were all uploaded since the GS last drew there, it is drawn as before. Read only: GS memory
    // and the GS renderer are not touched. Left-out draws 512 wide over the 3D are listed ("port 4403: left out").
    // PS2X_4403_OFF=1: as before
    uint64_t s_log4403Taken = 0;
    std::unordered_map<uint64_t, SkipInfo> s_skips4403;
    bool sampledUploaded(const GSDrawState &st, const GSVertex *v, bool sprite, uint32_t tw, uint32_t th,
                         float minX, float minY, float maxX, float maxY, int sx0, int sy0, int sx1, int sy1)
    {
        static const bool k4403 = [] { const char *e = std::getenv("PS2X_4403_OFF"); return !(e && *e == '1'); }();
        const GSContext &ctx = st.context;
        if (!k4403 || !st.prim.tme)
            return false;
        const int n = sprite ? 2 : 3;
        float uu[3], vv[3];
        for (int k = 0; k < n; ++k)
        {
            if (st.prim.fst)
            {
                uu[k] = static_cast<float>(v[k].u) / 16.0f;
                vv[k] = static_cast<float>(v[k].v) / 16.0f;
            }
            else
            {
                if (!sprite && !(v[0].q == v[1].q && v[1].q == v[2].q))
                    return false; // (perspective: the uvs aren't an affine map of the screen)
                const float q = std::fabs(v[k].q) > 1e-20f ? v[k].q : 1.0f;
                uu[k] = v[k].s / q * tw;
                vv[k] = v[k].t / q * th;
            }
        }
        float u0 = std::min(uu[0], uu[1]), u1 = std::max(uu[0], uu[1]), w0 = std::min(vv[0], vv[1]), w1 = std::max(vv[0], vv[1]);
        if (!sprite)
        {
            u0 = std::min(u0, uu[2]); u1 = std::max(u1, uu[2]);
            w0 = std::min(w0, vv[2]); w1 = std::max(w1, vv[2]);
        }
        // the screen box drawn (cut to the scissor) as uvs, through the affine map the vertices give
        const float ofx = static_cast<float>(ctx.xyoffset.ofx >> 4), ofy = static_cast<float>(ctx.xyoffset.ofy >> 4);
        const float bx0 = static_cast<float>(sx0), by0 = static_cast<float>(sy0), bx1 = static_cast<float>(sx1 + 1), by1 = static_cast<float>(sy1 + 1);
        if (bx0 > minX + 0.5f || by0 > minY + 0.5f || bx1 < maxX - 0.5f || by1 < maxY - 0.5f)
        {
            float cu0 = 1e9f, cu1 = -1e9f, cv0 = 1e9f, cv1 = -1e9f;
            const float cx[2] = {std::max(bx0, minX), std::min(bx1, maxX)}, cy[2] = {std::max(by0, minY), std::min(by1, maxY)};
            if (sprite)
            {
                const float x0 = v[0].x - ofx, x1 = v[1].x - ofx, y0 = v[0].y - ofy, y1 = v[1].y - ofy;
                if (std::fabs(x1 - x0) < 1e-3f || std::fabs(y1 - y0) < 1e-3f)
                    return false;
                for (float x : cx)
                {
                    const float u = uu[0] + (uu[1] - uu[0]) * (x - x0) / (x1 - x0);
                    cu0 = std::min(cu0, u); cu1 = std::max(cu1, u);
                }
                for (float y : cy)
                {
                    const float t = vv[0] + (vv[1] - vv[0]) * (y - y0) / (y1 - y0);
                    cv0 = std::min(cv0, t); cv1 = std::max(cv1, t);
                }
            }
            else
            {
                const float ax = v[0].x - ofx, ay = v[0].y - ofy;
                const float e1x = v[1].x - v[0].x, e1y = v[1].y - v[0].y, e2x = v[2].x - v[0].x, e2y = v[2].y - v[0].y;
                const float det = e1x * e2y - e2x * e1y;
                if (std::fabs(det) < 1e-3f)
                    return false;
                for (float x : cx)
                    for (float y : cy)
                    {
                        const float l1 = ((x - ax) * e2y - e2x * (y - ay)) / det, l2 = (e1x * (y - ay) - (x - ax) * e1y) / det;
                        const float u = uu[0] + l1 * (uu[1] - uu[0]) + l2 * (uu[2] - uu[0]);
                        const float t = vv[0] + l1 * (vv[1] - vv[0]) + l2 * (vv[2] - vv[0]);
                        cu0 = std::min(cu0, u); cu1 = std::max(cu1, u);
                        cv0 = std::min(cv0, t); cv1 = std::max(cv1, t);
                    }
            }
            u0 = std::max(u0, cu0); u1 = std::min(u1, cu1);
            w0 = std::max(w0, cv0); w1 = std::min(w1, cv1);
        }
        // the texels read: from the first one's to the one before the far edge (as 0173's tile clamp)
        const float tu0 = std::floor(u0 + 1e-3f), tu1 = std::max(tu0, std::ceil(u1 - 1e-3f) - 1.0f);
        const float tv0 = std::floor(w0 + 1e-3f), tv1 = std::max(tv0, std::ceil(w1 - 1e-3f) - 1.0f);
        if (tu0 < 0.0f || tv0 < 0.0f || tu1 > tw - 1.0f || tv1 > th - 1.0f)
            return false; // (a repeat: the whole texture may be read)
        if (tu1 >= tw - 1.0f && tv1 >= th - 1.0f && tu0 <= 0.0f && tv0 <= 0.0f)
            return false; // (the whole texture: pagesUploaded already said no)
        const GSTex0Reg &t = ctx.tex0;
        const uint64_t *drawn = highBytePsm(t.psm) ? s_pageDrawHigh : s_pageDraw;
        bool ok = true;
        forPages(t.tbp0, t.tbw, t.psm, static_cast<uint32_t>(tu0), static_cast<uint32_t>(tv0), static_cast<uint32_t>(tu1), static_cast<uint32_t>(tv1),
                 [&](uint32_t p) { ok = ok && drawn[p] < s_pageUpload[p] + (s_pageUpload[p] == 0u && drawn[p] == 0u ? 1u : 0u); });
        if (ok)
            ++s_log4403Taken;
        return ok;
    }
    bool fromGsMemory(const GSContext &ctx, uint32_t tw, uint32_t th, bool wide = false, bool screen2D = false)
    {
        // (only full-screen-sized pictures, 512 wide or more like the panel: in play, a frame's first 2D before its
        // 3D samples the game's 256-wide screen copies, which librw's own screen effects draw)
        screen2D = screen2D && tw >= 512u && !envOff("PS2X_UI2D_GSREAD_2D");
        static const bool k4400 = [] { const char *e = std::getenv("PS2X_4400_OFF"); return !(e && *e == '1'); }();
        const bool copyOfShown2D = k4400 && wide && screen2D; // (port 4400: no 3D here nor in the last shown frame)
        bool used4400 = false;
        const bool wide0257 = wide && !envOff("PS2X_UI2D_GSREAD_WIDE");
        wide = wide0257 || screen2D;
        bool usedDepth = false; // (sho patch 0298: a depth page, only screen2D takes it)
        bool usedAny = false;   // (port 2143: a page only 2143's rule takes)
        static const bool kAny2D = !envOff("PS2X_UI2D_GSREAD_2D_ANY");
        bool wideOnly = false; // (a page only a wide read takes)
        const GSTex0Reg &t = ctx.tex0;
        if (!s_gsRead || envOff("PS2X_UI2D_GSREAD"))
            return false;
        bool ok = true, any = false;
        forPages(t.tbp0, t.tbw, t.psm, 0u, 0u, tw - 1u, th - 1u, [&](uint32_t p)
        {
            const uint64_t *drawn = highBytePsm(t.psm) ? s_pageDrawHigh : s_pageDraw;
            if (drawn[p] < s_pageUpload[p] + (s_pageUpload[p] == 0u && drawn[p] == 0u ? 1u : 0u))
                return;
            any = true;
            const uint32_t kind = s_pageWho[p] >> 16, fbp = s_pageWho[p] & 0xFFFFu;
            const uint32_t fbw = s_fbpFbw[fbp & 511u];
            const uint32_t maxFbw = wide ? 16u : 4u; // (sho patch 0257)
            if (screen2D && kind == 2u) // (sho patch 0298) a depth buffer's page: its width is the texture's
            {
                usedDepth = true;
                ok = ok && t.tbw >= 1u && t.tbw <= maxFbw && s_shownFbp.count(fbp) == 0u && !otherOfPair(fbp, t.tbw);
                return;
            }
            wideOnly = wideOnly || fbw > 4u;
            const bool rule0257 = (kind == 1u || kind == 4u) && fbw >= 1u && fbw <= maxFbw && s_shownFbp.count(fbp) == 0u && !otherOfPair(fbp, fbw);
            // port 2143: in a frame with no 3D, a full-screen picture is read from GS memory whoever wrote its pages
            // (a GS->GS copy, another buffer's draw...), unless they're a shown buffer's or its pair's (librw's own picture)
            if (!rule0257 && screen2D && kAny2D && !pageOfShownPair(p) && (kind != 3u || !pageOfShownPair(fbp)))
            {
                usedAny = true;
                return;
            }
            // port 4400: a GS->GS copy out of a shown buffer, on a screen with no 3D (the pill puzzle's picture)
            if (!rule0257 && copyOfShown2D && kind == 3u && !pageOfShownPair(p))
            {
                used4400 = true;
                return;
            }
            ok = ok && rule0257;
        });
        if (!any || !ok)
        {
            if (any && screen2D) // port 2143 (F9: ui2d_gs_read_2d)
                ++s_logGsReadsRefused2D;
            return false;
        }
        const uint8_t *gs = s_gsRead(s_gsReadCtx);
        if (!gs)
            return false;
        const uint64_t e = ++s_event;
        forPages(t.tbp0, t.tbw, t.psm, 0u, 0u, tw - 1u, th - 1u, [&](uint32_t p)
        {
            std::memcpy(&s_mem[static_cast<size_t>(p) * 8192u], gs + static_cast<size_t>(p) * 8192u, 8192u);
            s_pageUpload[p] = e;
        });
        ++s_logGsReads;
        if (usedAny)
            ++s_logGsReadsAny2D; // (port 2143)
        if (used4400)
            ++s_log4400Reads; // (port 4400)
        if (usedDepth || (wideOnly && !wide0257))
            ++s_logGsReads2D; // (sho patch 0298)
        else if (wideOnly)
            ++s_logGsReadsWide; // (sho patch 0257)
        return pagesUploaded(t.tbp0, t.tbw, t.psm, tw, th);
    }

    // sho patch 0257: no 3D in this buffer's frame so far nor in the frame it last showed (a 2D screen, not the start of
    // a frame of play, whose 3D comes after its first 2D)
    bool noScene3D(const Stream &b)
    {
        return !b.hasScene() && b.small3D == 0u && b.marks.empty() && b.done && !b.done->hasScene() && b.done->small3D == 0u &&
               b.done->marks.empty();
    }

    // sho patch 0277: 11-09 17:23 (F11 burst 01 of 17:19, a door): "it still shows a stuck animation ... It just
    // needs to fade to black". In the door's frames (no 3D) the game copies the frame it showed last out of the other
    // frame buffer into block 0x1C00 (a GS->GS copy) and pastes that back over the new frame, darker each time: the
    // GS's picture went 40 -> 25 -> 18 -> 8 (max-channel mean) in four frames, then the loading screen. librw left that
    // paste out (a texture the GS drew: x71 a second, "a GS->GS copy from page 0x70"), so it showed the room frozen
    // under the grain. Now such a draw, in a frame without 3D, is handed over as drawn from librw's own last picture of
    // the copied buffer (Ps2xUi2DDraw::pictureOf). PS2X_UI2D_FRAME_COPY=0: off (left out as before).
    bool frameCopyDraw(const GSContext &ctx, uint32_t tw, uint32_t th, const Stream &b, Ps2xUi2DDraw &d)
    {
        const GSTex0Reg &t = ctx.tex0;
        if (envOff("PS2X_UI2D_FRAME_COPY") || b.hasScene() || b.small3D != 0u || !b.marks.empty() || (t.psm != GS_PSM_CT32 && t.psm != GS_PSM_CT24))
            return false;
        // (and the list this buffer last handed over had no 3D either: in play the game's own copies stay left out,
        // librw's screen effects draw those)
        // sho patch 0289: the first such frames after a door follow a list with 3D (F11 burst 01 of 11-10, frames 10
        // and 11: the paste was drawn from a stale texture instead); now only a buffer's first list is left out.
        // PS2X_UI2D_FRAME_COPY_AFTER_3D=0: as before
        auto lo = s_lastOf.find(ctx.frame.fbp);
        if (lo == s_lastOf.end() || !lo->second.first || (envOff("PS2X_UI2D_FRAME_COPY_AFTER_3D") && lo->second.first->had3D()))
            return false;
        for (auto it = s_frameCopies.rbegin(); it != s_frameCopies.rend(); ++it)
        {
            const FrameCopy &fc = *it;
            if (fc.dbp != t.tbp0 || fc.dbw != t.tbw || s_shownFbp.count(fc.srcFbp) == 0u)
                continue;
            // every page the copy wrote (of the texture's) not uploaded since was last written by this copy (sho patch
            // 0279: only those: the door's paste reads a 512 x 512 texture of which the copy wrote 448 rows; the rest
            // of block 0x1C00 is 0xE0's, the depth buffer's, so 0277 never took the paste)
            bool ok = true;
            const uint32_t cx1 = std::min(fc.dx + fc.w, tw) - 1u, cy1 = std::min(fc.dy + fc.h, th) - 1u;
            if (fc.dx >= tw || fc.dy >= th)
                continue;
            forPages(t.tbp0, t.tbw, t.psm, fc.dx, fc.dy, cx1, cy1, [&](uint32_t p)
            {
                if (s_pageDraw[p] < s_pageUpload[p] + (s_pageUpload[p] == 0u && s_pageDraw[p] == 0u ? 1u : 0u))
                    return;
                ok = ok && s_pageWho[p] == (0x30000u | fc.srcFbp);
            });
            if (!ok)
                return false;
            d.pictureOf = fc.srcFbp + 1u;
            d.picMap[0] = static_cast<float>(tw);
            d.picMap[1] = static_cast<float>(fc.sx) - static_cast<float>(fc.dx);
            d.picMap[2] = static_cast<float>(th);
            d.picMap[3] = static_cast<float>(fc.sy) - static_cast<float>(fc.dy);
            ++s_logFrameCopyDraws;
            return true;
        }
        return false;
    }

} // namespace
// port 4439 (ps2x_librw_bridge.cpp): librw's own picture of a GS block (the inventory's photos, STATUS); declared here,
// out of the file's unnamed namespace, so it names the bridge's function
bool ps2xLibrwOffscreenPicture4439(uint32_t tbp0, uint32_t psm, uint32_t tw, uint32_t th, bool no3D, uint32_t &picW, uint32_t &picH);
namespace
{
    // port 4439: the inventory's item photos (blocks 0x3d40 / 0x3d80 / 0x3dc0, 16-bit) and STATUS picture (0x3e00, 32-bit)
    // in LIBRW ALONE (F9 04 of 11-26: "left out: texture block 0x3d40 ... page 0x1ea drawn into as FRAME 0x1ea", ten such
    // draws a frame, the photos black). The game draws the item with a picture view's camera into the screen and copies
    // the screen into the 128x64 raster (SetupTextureDraw_1E45A8: a sprite into the raster's own FRAME); with the GS
    // drawing nothing there is nothing in GS memory to read. When every page of the texture was last written by a draw
    // into its own FRAME (that copy) and librw has its own picture of that block (the bridge, from the camera's update or
    // its last world picture), the draw is kept, drawn from librw's picture. PS2X_4439_OFF=1: left out as before
    bool offscreenPicture4439(const GSContext &ctx, uint32_t tw, uint32_t th, const Stream &b, Ps2xUi2DDraw &d)
    {
        static const bool kOff = []
        {
            const char *e = std::getenv("PS2X_4439_OFF");
            return e && *e == '1';
        }();
        const GSTex0Reg &t = ctx.tex0;
        if (kOff || t.tbp0 % 32u != 0u || tw == 0u || th == 0u)
            return false;
        bool ok = true;
        forPages(t.tbp0, t.tbw, t.psm, 0u, 0u, tw - 1u, th - 1u, [&](uint32_t p) { ok = ok && s_pageWho[p] == (0x10000u | (t.tbp0 / 32u)); });
        uint32_t pw = 0u, ph = 0u;
        if (!ok || !ps2xLibrwOffscreenPicture4439(t.tbp0, t.psm, tw, th, noScene3D(b), pw, ph) || pw == 0u || ph == 0u)
            return false;
        d.pictureOf = 0x80000000u | t.tbp0;
        d.picMap[0] = static_cast<float>(tw) / static_cast<float>(pw);
        d.picMap[1] = 0.0f;
        d.picMap[2] = static_cast<float>(th) / static_cast<float>(ph);
        d.picMap[3] = 0.0f;
        return true;
    }

    // ---------------------------------------------------------------- sho patch 0195: libgraph's frame-buffer clear
    void clearFrame(const GSContext &ctx, uint32_t rgba)
    {
        const uint32_t fbp = ctx.frame.fbp;
        const uint32_t x0 = ctx.scissor.x0, y0 = ctx.scissor.y0;
        const uint32_t x1 = std::max<uint32_t>(x0, ctx.scissor.x1), y1 = std::max<uint32_t>(y0, ctx.scissor.y1);
        if ((ctx.frame.fbmsk & 0xFFFFFFFFu) == 0xFFFFFFFFu)
            return;
        fbFinish(fbp); // (uploads before the clear go under it)
        s_who = 0x40000u | fbp;
        s_fbpFbw[fbp & 511u] = static_cast<uint8_t>(std::min<uint32_t>(ctx.frame.fbw, 255u)); // sho patch 0212
        markDraw(fbp * 32u, ctx.frame.fbw, ctx.frame.psm, x0, y0, x1, y1, (ctx.frame.fbmsk & 0xFF000000u) != 0xFF000000u);
        if (ctx.frame.fbw >= 8u)
            s_frameTarget[fbp] = s_presents;
        // the uploaded pictures under it are gone
        auto lit = s_fbLayer.find(fbp);
        if (lit != s_fbLayer.end() && (ctx.frame.fbmsk & 0x00FFFFFFu) == 0u)
        {
            const FbRect cover{x0, y0, x1, y1};
            auto &pics = lit->second.pics;
            pics.erase(std::remove_if(pics.begin(), pics.end(), [&](const FbPicture &o) { return inside(o.r, cover); }), pics.end());
        }
        if ((s_shownFbp.find(fbp) == s_shownFbp.end() && ctx.frame.fbw < 8u) || (ctx.frame.fbmsk & 0x00FFFFFFu) == 0x00FFFFFFu)
            return;
        // and the clear goes in the stream as an opaque rectangle of its colour, in its place (sho patch 0202: where it
        // ends up -- under the 3D, or left out when it comes after the 3D -- is decided when the frame is handed over)
        Stream &b = streamOf(fbp);
        Ps2xUi2DFrame &f = *b.f;
        if (f.verts.size() > 600000u)
            return;
        Ps2xUi2DDraw d;
        d.kind = Ps2xUi2DDraw::kClear;
        d.alphaKept = (ctx.frame.fbmsk & 0xFF000000u) == 0xFF000000u;
        d.opaqueFull = float(x1 - x0 + 1u) * float(y1 - y0 + 1u) >= 0.85f * 512.0f * 448.0f;
        const uint8_t r = uint8_t(rgba), g = uint8_t(rgba >> 8), bl = uint8_t(rgba >> 16), a = uint8_t(rgba >> 24);
        const float fx0 = float(x0), fy0 = float(y0), fx1 = float(x1 + 1u), fy1 = float(y1 + 1u);
        Ps2xUi2DVertex c[4] = {{fx0, fy0, 0.f, 0.f, {r, g, bl, a}}, {fx1, fy0, 0.f, 0.f, {r, g, bl, a}},
                               {fx0, fy1, 0.f, 0.f, {r, g, bl, a}}, {fx1, fy1, 0.f, 0.f, {r, g, bl, a}}};
        d.first = static_cast<uint32_t>(f.verts.size());
        d.count = 6u;
        f.verts.push_back(c[0]); f.verts.push_back(c[1]); f.verts.push_back(c[2]);
        f.verts.push_back(c[1]); f.verts.push_back(c[3]); f.verts.push_back(c[2]);
        f.draws.push_back(d);
        ++s_logClears;
    }

    bool sameState(const Ps2xUi2DDraw &a, const Ps2xUi2DDraw &b)
    {
        return a.texKey == b.texKey && a.hdKey == b.hdKey && a.tfx == b.tfx && a.tcc == b.tcc && a.abe == b.abe && a.a == b.a && a.b == b.b && a.c == b.c &&
               a.d == b.d && a.fix == b.fix && a.ate == b.ate && a.atst == b.atst && a.aref == b.aref && a.afail == b.afail &&
               a.linear == b.linear && a.wms == b.wms && a.wmt == b.wmt && std::memcmp(a.clampBox, b.clampBox, sizeof a.clampBox) == 0 &&
               a.kind == b.kind && a.opaqueFull == b.opaqueFull && a.alphaKept == b.alphaKept && a.ztst == b.ztst &&
               a.sprite == b.sprite && a.pictureOf == b.pictureOf && std::memcmp(a.picMap, b.picMap, sizeof a.picMap) == 0; // (sho patch 0255, 0272)
    }
}

// sho patch 0203: a wipe: a draw that overwrites (nearly) the whole frame's colour with no texture, blending or test --
// the frame's clear, whether through libgraph's clear or the game's own strip of triangles. 3D drawn before a wipe is
// gone from the GS's frame, so the scene is the 3D after the last wipe that 3D followed. In the torch rooms the game
// draws the torch's screen-sized passes first, then clears the frame, then the room (captures 12-14 of 2026-11-06):
// with the first 3D taken as the scene, the clear went over librw's room and the hospital was pitch black.
namespace
{
    bool isWipe(const Ps2xUi2DFrame &f, const Ps2xUi2DDraw &d)
    {
        if (d.kind == Ps2xUi2DDraw::kClear)
            return d.opaqueFull;
        if (d.kind != Ps2xUi2DDraw::kPrim || d.texKey != 0u || d.pictureOf != 0u || d.abe || (d.ate && d.atst != 1u) || (d.ztst != 0xFFu && d.ztst != 1u))
            return false;
        float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
        for (uint32_t i = d.first; i < d.first + d.count && i < f.verts.size(); ++i)
        {
            x0 = std::min(x0, f.verts[i].x); y0 = std::min(y0, f.verts[i].y);
            x1 = std::max(x1, f.verts[i].x); y1 = std::max(y1, f.verts[i].y);
        }
        return x1 > x0 && y1 > y0 && (x1 - x0) * (y1 - y0) >= 0.85f * 512.0f * 448.0f;
    }

    void resolveScene(Stream &b)
    {
        b.sceneRestarts = 0u;
        if (b.marks.empty() || !b.f)
        {
            b.sceneAt = -1;
            return;
        }
        const Ps2xUi2DFrame &f = *b.f;
        size_t pick = 0;
        for (size_t i = 0; i < f.draws.size(); ++i)
        {
            if (!isWipe(f, f.draws[i]))
                continue;
            // the first 3D after this wipe (a mark m > i: the 3D came after draw i), if any
            auto it = std::upper_bound(b.marks.begin(), b.marks.end(), static_cast<int32_t>(i));
            if (it != b.marks.end())
                pick = static_cast<size_t>(it - b.marks.begin());
        }
        b.sceneAt = b.marks[pick];
        b.sceneRestarts = static_cast<uint32_t>(pick);
    }

    // port 4402: a frame closed at its flip with a wipe after all its 3D: what the game drew into the buffer before
    // the flip was the next frame's start (the torch's passes, then the frame's black clear) and no room after it
    bool cutAtFlip(const Stream &b)
    {
        if (b.marks.empty() || !b.f)
            return false;
        const Ps2xUi2DFrame &f = *b.f;
        for (size_t i = f.draws.size(); i-- > 0u;)
            if (isWipe(f, f.draws[i]))
                return static_cast<int32_t>(i) >= b.marks.back();
        return false;
    }
    uint64_t s_log4402Held = 0;
    uint32_t s_4402InRow = 0;
}

// sho patch 0202: the passes, decided once from the draw order. Before the 3D: under it (the game's clear and
// backgrounds -- librw's 3D is drawn over them, where it has geometry). After the 3D: over it (the HUD, text, fades,
// the map and inventory), except a clear (the 3D under it is the GS's own, which librw draws its own way) and a draw
// tested against the depth buffer (GEQUAL / GREATER: the fog and smoke sprites, which librw draws itself as im3d;
// drawn here again with no depth they made a grey sheet, 0198). No 3D in the frame: everything, alone.
void ps2xUi2DAssignPasses(Ps2xUi2DFrame &f)
{
    f.under = f.over = f.skippedClears = f.skippedDepth3D = 0u;
    for (size_t i = 0; i < f.draws.size(); ++i)
    {
        Ps2xUi2DDraw &d = f.draws[i];
        d.why = Ps2xUi2DDraw::kNone;
        if (f.sceneAt < 0)
            d.pass = Ps2xUi2DDraw::kAlone;
        else if (static_cast<int32_t>(i) < f.sceneAt)
        {
            d.pass = Ps2xUi2DDraw::kUnder;
            ++f.under;
        }
        else if (d.kind == Ps2xUi2DDraw::kClear)
        {
            d.pass = Ps2xUi2DDraw::kSkipped;
            d.why = Ps2xUi2DDraw::kClearAfter3D;
            ++f.skippedClears;
        }
        else if (d.kind == Ps2xUi2DDraw::kPrim && d.ztst >= 2u && d.ztst < 4u)
        {
            d.pass = Ps2xUi2DDraw::kSkipped;
            d.why = Ps2xUi2DDraw::kDepthTestedAfter3D;
            ++f.skippedDepth3D;
        }
        else
        {
            d.pass = Ps2xUi2DDraw::kOver;
            ++f.over;
        }
    }
}

const char *ps2xUi2DPassName(const Ps2xUi2DDraw &d)
{
    switch (d.pass)
    {
    case Ps2xUi2DDraw::kUnder: return "under-3D";
    case Ps2xUi2DDraw::kOver: return "OVER-3D";
    case Ps2xUi2DDraw::kSkipped:
        return d.why == Ps2xUi2DDraw::kClearAfter3D ? "skipped(clear after 3D)"
                                                   : d.why == Ps2xUi2DDraw::kDepthTestedAfter3D ? "skipped(depth-tested after 3D)" : "skipped";
    default: return "alone(no 3D)";
    }
}

bool ps2xUi2DRecording()
{
    static const bool allowed = !envOff("PS2X_UI2D");
    return allowed && ps2xPcRendererLibrw();
}

void ps2xUi2DBeginTransfer(const GSTransferCommand &command)
{
    s_xferOn = false;
    if (command.direction != 0u || !ps2xUi2DRecording())
        return;
    if (s_mem.empty())
        s_mem.assign(kMem, 0u);
    s_xfer = command;
    s_xferX = command.trxpos.dsax;
    s_xferY = command.trxpos.dsay;
    s_xferDone = 0u;
    s_xferTotal = static_cast<uint32_t>(command.trxreg.rrw) * command.trxreg.rrh;
    s_xferOn = s_xferTotal != 0u;
    if (s_xferOn)
        markUpload(command.bitbltbuf.dbp, command.bitbltbuf.dbw, command.bitbltbuf.dpsm, command.trxpos.dsax, command.trxpos.dsay,
                   command.trxpos.dsax + command.trxreg.rrw - 1u, command.trxpos.dsay + command.trxreg.rrh - 1u);
    // (sho patch 0185) straight into a frame buffer that's shown (or drawn into like one): a picture on the screen
    const uint32_t dbp = command.bitbltbuf.dbp, dbw = command.bitbltbuf.dbw, dpsm = command.bitbltbuf.dpsm;
    if (s_xferOn && dbp % 32u == 0u && dbw >= 8u && frameFormat(dpsm) && !envOff("PS2X_UI2D_FBUPLOAD") &&
        (s_shownFbp.count(dbp / 32u) != 0u || s_frameTarget.count(dbp / 32u) != 0u || otherOfPair(dbp / 32u, dbw)))
        fbUploaded(dbp / 32u, dbw, dpsm,
                   FbRect{command.trxpos.dsax, command.trxpos.dsay, std::min(2047u, command.trxpos.dsax + command.trxreg.rrw - 1u),
                          std::min(2047u, command.trxpos.dsay + command.trxreg.rrh - 1u)});
}

void ps2xUi2DUpload(const uint8_t *data, uint32_t sizeBytes)
{
    if (!s_xferOn || !data || s_mem.empty())
        return;
    const uint32_t dbp = s_xfer.bitbltbuf.dbp, dbw = std::max<uint32_t>(1u, s_xfer.bitbltbuf.dbw), psm = s_xfer.bitbltbuf.dpsm;
    const uint32_t rrw = s_xfer.trxreg.rrw, x0 = s_xfer.trxpos.dsax, y0 = s_xfer.trxpos.dsay;
    uint32_t off = 0u;
    auto put = [&](uint32_t v)
    {
        writePixel(psm, dbp, dbw, x0 + s_xferDone % rrw, y0 + s_xferDone / rrw, v);
        if (++s_xferDone >= s_xferTotal)
            s_xferOn = false;
    };
    while (off < sizeBytes && s_xferOn)
    {
        switch (psm)
        {
        case GS_PSM_CT32: case GS_PSM_Z32:
            if (sizeBytes - off < 4u)
                return;
            { uint32_t v; std::memcpy(&v, data + off, 4); put(v); }
            off += 4u;
            break;
        case GS_PSM_CT24: case GS_PSM_Z24:
            if (sizeBytes - off < 3u)
                return;
            put(data[off] | (static_cast<uint32_t>(data[off + 1]) << 8) | (static_cast<uint32_t>(data[off + 2]) << 16));
            off += 3u;
            break;
        case GS_PSM_CT16: case GS_PSM_CT16S: case GS_PSM_Z16: case GS_PSM_Z16S:
            if (sizeBytes - off < 2u)
                return;
            put(data[off] | (static_cast<uint32_t>(data[off + 1]) << 8));
            off += 2u;
            break;
        case GS_PSM_T8: case GS_PSM_T8H:
            put(data[off++]);
            break;
        case GS_PSM_T4: case GS_PSM_T4HL: case GS_PSM_T4HH:
        {
            const uint8_t b = data[off++];
            put(b & 15u);
            if (s_xferOn)
                put(b >> 4);
            break;
        }
        default:
            s_xferOn = false;
            return;
        }
    }
    (void)s_xferX;
    (void)s_xferY;
}

void ps2xUi2DLocalCopy(const GSTransferCommand &c)
{
    if (!ps2xUi2DRecording() || s_mem.empty())
        return;
    const auto &bb = c.bitbltbuf;
    const uint32_t w = c.trxreg.rrw, h = c.trxreg.rrh;
    if (w == 0u || h == 0u)
        return;
    // a copy of uploaded pictures (same format) stays an upload; anything else: the GS's own drawing
    if (bb.spsm == bb.dpsm && w * h <= 1024u * 1024u &&
        [&] { bool ok = true; forPages(bb.sbp, bb.sbw, bb.spsm, c.trxpos.ssax, c.trxpos.ssay, c.trxpos.ssax + w - 1u, c.trxpos.ssay + h - 1u,
                                       [&](uint32_t p) { ok = ok && s_pageDraw[p] < s_pageUpload[p]; }); return ok; }())
    {
        // port 5904: the copy's in-between pixels in one list kept for the next copy (up to 1024 x 1024 = 4 MB, the most
        // a copy here can be), instead of a new list each copy; every pixel is written before it is read, as before.
        // PS2X_5904_OFF=1: a new list each copy
        static const bool s_off5904 = [] { const char *e = std::getenv("PS2X_5904_OFF"); return e && e[0] == '1'; }();
        static thread_local std::vector<uint32_t> t_tmp5904;
        std::vector<uint32_t> own;
        std::vector<uint32_t> &tmp = s_off5904 ? own : t_tmp5904;
        tmp.resize(static_cast<size_t>(w) * h);
        for (uint32_t y = 0; y < h; ++y)
            for (uint32_t x = 0; x < w; ++x)
                tmp[y * w + x] = readPixel(bb.spsm, bb.sbp, std::max<uint32_t>(1u, bb.sbw), c.trxpos.ssax + x, c.trxpos.ssay + y);
        for (uint32_t y = 0; y < h; ++y)
            for (uint32_t x = 0; x < w; ++x)
                writePixel(bb.dpsm, bb.dbp, std::max<uint32_t>(1u, bb.dbw), c.trxpos.dsax + x, c.trxpos.dsay + y, tmp[y * w + x]);
        markUpload(bb.dbp, bb.dbw, bb.dpsm, c.trxpos.dsax, c.trxpos.dsay, c.trxpos.dsax + w - 1u, c.trxpos.dsay + h - 1u);
    }
    else if (copyFromDrawn2D(c))
    {
        // (sho patch 0195) a copy out of a frame whose drawing this frame is all 2D: redrawn on the CPU from the list
        markUpload(bb.dbp, bb.dbw, bb.dpsm, c.trxpos.dsax, c.trxpos.dsay, c.trxpos.dsax + w - 1u, c.trxpos.dsay + h - 1u);
    }
    else
    {
        s_who = 0x30000u | (bb.sbp / 32u);
        markDraw(bb.dbp, bb.dbw, bb.dpsm, c.trxpos.dsax, c.trxpos.dsay, c.trxpos.dsax + w - 1u, c.trxpos.dsay + h - 1u);
        // sho patch 0277: a copy out of a whole frame buffer, for a later draw of it (frameCopyDraw)
        if (bb.sbp % 32u == 0u && bb.sbw >= 8u && bb.spsm == bb.dpsm && (bb.spsm == GS_PSM_CT32 || bb.spsm == GS_PSM_CT24))
        {
            FrameCopy fc{bb.sbp / 32u, bb.dbp, bb.dbw, c.trxpos.ssax, c.trxpos.ssay, c.trxpos.dsax, c.trxpos.dsay, w, h, s_presents};
            s_frameCopies.erase(std::remove_if(s_frameCopies.begin(), s_frameCopies.end(), [&](const FrameCopy &o)
                                               { return o.dbp == fc.dbp || o.at + 8u < s_presents; }), s_frameCopies.end());
            if (s_frameCopies.size() < 16u)
                s_frameCopies.push_back(fc);
        }
    }
}

void ps2xUi2DSetGsMemoryReader(const uint8_t *(*read)(void *ctx), void *ctx)
{
    s_gsRead = read; // sho patch 0212 (called under the GS backend's lock, as every ui2d entry point is)
    s_gsReadCtx = ctx;
}

void ps2xUi2DClear(const GSContext &context, uint32_t rgba)
{
    if (!ps2xUi2DRecording() || envOff("PS2X_UI2D_CLEAR"))
        return;
    takeFlips(); // sho patch 0225
    clearFrame(context, rgba);
}

void ps2xUi2DPrimitive(const GSPrimitiveBatch &batch)
{
    if (!ps2xUi2DRecording())
        return;
    takeFlips(); // sho patch 0225
    const GSDrawState &st = batch.state;
    const GSContext &ctx = st.context;
    const GSPrimType type = st.prim.type;
    const bool sprite = type == GS_PRIM_SPRITE;
    const bool tri = type == GS_PRIM_TRIANGLE || type == GS_PRIM_TRISTRIP || type == GS_PRIM_TRIFAN;
    if ((!sprite && !tri) || batch.vertexCount < (sprite ? 2u : 3u))
        return;
    const GSVertex *v = batch.vertices.data();
    const float ofx = static_cast<float>(ctx.xyoffset.ofx >> 4), ofy = static_cast<float>(ctx.xyoffset.ofy >> 4);
    const int n = sprite ? 2 : 3;
    float minX = 1e9f, minY = 1e9f, maxX = -1e9f, maxY = -1e9f;
    for (int k = 0; k < n; ++k)
    {
        minX = std::min(minX, v[k].x - ofx);
        maxX = std::max(maxX, v[k].x - ofx);
        minY = std::min(minY, v[k].y - ofy);
        maxY = std::max(maxY, v[k].y - ofy);
    }
    const int sx0 = std::max<int>(ctx.scissor.x0, static_cast<int>(std::floor(minX))), sy0 = std::max<int>(ctx.scissor.y0, static_cast<int>(std::floor(minY)));
    const int sx1 = std::min<int>(ctx.scissor.x1, static_cast<int>(std::ceil(maxX))), sy1 = std::min<int>(ctx.scissor.y1, static_cast<int>(std::ceil(maxY)));
    if (sx1 < sx0 || sy1 < sy0)
        return;
    // what this draw writes is the GS's own drawing from now on (unless every colour bit is masked)
    const bool colourMasked = (ctx.frame.fbmsk & 0x00FFFFFFu) == 0x00FFFFFFu;
    // (sho patch 0185) pictures uploaded into this frame buffer come first; an opaque sprite over one of them hides it
    if (!colourMasked && ctx.frame.fbw >= 8u)
        s_frameTarget[ctx.frame.fbp] = s_presents;
    {
        auto lit = s_fbLayer.find(ctx.frame.fbp);
        if (lit != s_fbLayer.end() && !colourMasked)
        {
            fbFinish(ctx.frame.fbp);
            const bool ate = ctx.test & 1u;
            const bool opaque = sprite && !st.prim.abe && (ctx.frame.fbmsk & 0x00FFFFFFu) == 0u && (!ate || ((ctx.test >> 1) & 7u) == 1u);
            // sho patch 0233 / 0240: a draw of any shape over the kept pictures: how much of each pixel it leaves (a
            // textured one once its texture is known, below)
            if (!lit->second.pics.empty() && !opaque && !st.prim.tme)
                coverPictures(lit->second, st, v, sprite, sx0, sy0, sx1, sy1, nullptr, 1u, 1u);
            if (opaque && !lit->second.pics.empty())
            {
                // (the last pixel row / column a sprite fills: its far edge is left out, then the scissor's)
                const int ex = std::min<int>(ctx.scissor.x1, static_cast<int>(std::ceil(maxX)) - 1);
                const int ey = std::min<int>(ctx.scissor.y1, static_cast<int>(std::ceil(maxY)) - 1);
                const FbRect cover{static_cast<uint32_t>(std::max(0, sx0)), static_cast<uint32_t>(std::max(0, sy0)),
                                   static_cast<uint32_t>(std::max(0, ex)), static_cast<uint32_t>(std::max(0, ey))};
                auto &pics = lit->second.pics;
                pics.erase(std::remove_if(pics.begin(), pics.end(), [&](const FbPicture &o) { return inside(o.r, cover); }), pics.end());
            }
        }
    }
    // sho patch 0203: the last pixel column / row drawn: the GS leaves out a primitive's far edge (a 512-wide sprite
    // ends at pixel 511). Marking pixel 512 too spilled into the next page row past the buffer's width: past the end of
    // the 16-bit depth buffer (block 0x2300), where the game keeps fonts, item icons and the elevator buttons, so every
    // texture there counted as "drawn by the GS" and was left out of librw's picture.
    const int dx1 = std::max(sx0, std::min<int>(ctx.scissor.x1, static_cast<int>(std::ceil(maxX)) - 1));
    int dy1 = std::max(sy0, std::min<int>(ctx.scissor.y1, static_cast<int>(std::ceil(maxY)) - 1));
    // SH:O's scissor for the shown buffers is 513x449 (gs_tricks: drawn area 0,0-512,448), so the last row really is
    // drawn; for a shown buffer (and its depth) rows past the picture's height aren't part of it: not marked
    if (s_shownFbp.count(ctx.frame.fbp) != 0u || otherOfPair(ctx.frame.fbp, ctx.frame.fbw))
        dy1 = std::max(sy0, std::min<int>(dy1, static_cast<int>(s_shownH) - 1));
    s_who = 0x10000u | ctx.frame.fbp;
    s_fbpFbw[ctx.frame.fbp & 511u] = static_cast<uint8_t>(std::min<uint32_t>(ctx.frame.fbw, 255u)); // sho patch 0212
    if ((ctx.frame.fbmsk & 0xFFFFFFFFu) != 0xFFFFFFFFu)
        markDraw(ctx.frame.fbp * 32u, ctx.frame.fbw, ctx.frame.psm, static_cast<uint32_t>(sx0), static_cast<uint32_t>(sy0),
                 static_cast<uint32_t>(dx1), static_cast<uint32_t>(dy1), (ctx.frame.fbmsk & 0xFF000000u) != 0xFF000000u);
    const bool zte = (ctx.test >> 16) & 1u;
    const uint32_t ztst = (ctx.test >> 17) & 3u;
    s_who = 0x20000u | ctx.zbuf.zbp;
    if (!ctx.zbuf.zmask && zte && ztst != 0u)
        markDraw(ctx.zbuf.zbp * 32u, ctx.frame.fbw, ctx.zbuf.psm, static_cast<uint32_t>(sx0), static_cast<uint32_t>(sy0),
                 static_cast<uint32_t>(dx1), static_cast<uint32_t>(dy1));

    const bool flat = sprite || (v[0].z == v[1].z && v[1].z == v[2].z && (!st.prim.tme || st.prim.fst || (v[0].q == v[1].q && v[1].q == v[2].q)));
    auto bit = s_build.find(ctx.frame.fbp);
    if (!flat)
    {
        // sho patch 0202: 3D drawn through a screen-sized scissor is the frame's scene: it goes in the stream at this
        // place (once). Through a small one it's a side pass into a corner of the buffer (the character shadows,
        // CGroundShadow's 128x128), which isn't the scene -- taken as the scene (0173-0200) it put the game's clear that
        // follows it over librw's whole 3D while the character moved (black while walking)
        const bool screenSized = ctx.scissor.x1 >= ctx.scissor.x0 + 255u && ctx.scissor.y1 >= ctx.scissor.y0 + 191u;
        if (!screenSized)
        {
            if (bit != s_build.end())
                ++bit->second.small3D;
            return;
        }
        s_sceneElsewhere = true;
        if (bit != s_build.end() || ctx.frame.fbw >= 8u || s_shownFbp.count(ctx.frame.fbp) != 0u)
        {
            Stream &b = streamOf(ctx.frame.fbp);
            const int32_t at = static_cast<int32_t>(b.f->draws.size());
            if (!b.hasScene())
                b.sceneAt = at;
            if (b.marks.empty() || b.marks.back() != at) // sho patch 0203
                b.marks.push_back(at);
            b.lastMarkAt = at;
            ++b.scene3D;
        }
        return;
    }
    // a frame buffer that's shown, or one as wide as one (sho patch 0195: the boot screens draw their words once into
    // the buffer that's shown next, then show it for seconds without drawing again; 0173 dropped those draws)
    if (s_shownFbp.find(ctx.frame.fbp) == s_shownFbp.end() && ctx.frame.fbw < 8u)
        return;
    Stream &b = streamOf(ctx.frame.fbp);
    Ps2xUi2DFrame &f = *b.f;
    if (f.verts.size() > 600000u)
        return;
    if (colourMasked || (zte && ztst == 0u))
    {
        ++f.skippedMasked;
        return;
    }
    Ps2xUi2DDraw d;
    d.sprite = sprite; // sho patch 0255
    uint32_t tw = 1u, th = 1u;
    if (st.prim.tme)
    {
        tw = 1u << std::min<uint32_t>(ctx.tex0.tw, 10u);
        th = 1u << std::min<uint32_t>(ctx.tex0.th, 10u);
        bool picOf = false; // sho patch 0277
        if (s_mem.empty() || (!pagesUploaded(ctx.tex0.tbp0, ctx.tex0.tbw, ctx.tex0.psm, tw, th) &&
                                !sampledUploaded(st, v, sprite, tw, th, minX, minY, maxX, maxY, sx0, sy0, sx1, sy1) && // (port 4403)
                                !redrawTarget(ctx, tw, th) &&
                                !(picOf = frameCopyDraw(ctx, tw, th, b, d)) && !fromGsMemory(ctx, tw, th, noScene3D(b), !b.hasScene() && b.small3D == 0u && b.marks.empty()) && // (0257: wide; 0298: screen2D)
                                !(picOf = offscreenPicture4439(ctx, tw, th, b, d)))) // (port 4439)
        {
            ++f.skippedDrawnTex; // a texture the GS drew (screen copy, torch, shadow buffer...) or never uploaded
            if (!s_mem.empty() && s_skips.size() < 4096u)
            {
                const uint64_t k = ctx.tex0.tbp0 | (static_cast<uint64_t>(ctx.tex0.tbw) << 14) | (static_cast<uint64_t>(ctx.tex0.psm) << 20) |
                                   (static_cast<uint64_t>(ctx.tex0.tw) << 26) | (static_cast<uint64_t>(ctx.tex0.th) << 30) |
                                   (static_cast<uint64_t>(ctx.frame.fbp) << 34);
                SkipInfo &si = s_skips[k];
                ++si.count;
                si.page = blockingPage(ctx.tex0.tbp0, ctx.tex0.tbw, ctx.tex0.psm, tw, th);
                if (si.page >= 0)
                {
                    si.who = s_pageWho[si.page];
                    si.neverUploaded = s_pageUpload[si.page] == 0u;
                }
                if (tw >= 512u && b.hasScene() && s_skips4403.size() < 256u) // (port 4403: over the 3D, as wide as the screen)
                    s_skips4403[k] = si;
            }
            return;
        }
        if (!picOf)
        {
            d.texKey = textureKey(st, tw, th);
            if (b.tex.find(d.texKey) == b.tex.end())
            {
                auto t = decodeTexture(st, tw, th, d.texKey);
                b.tex.emplace(d.texKey, t);
                f.textures.push_back(t);
            }
        }
        // sho patch 0240: a textured draw over the kept pictures (the loading screens' full-screen pictures)
        if (auto lit = s_fbLayer.find(ctx.frame.fbp); !picOf && lit != s_fbLayer.end() && !lit->second.pics.empty())
        {
            const bool opaqueSprite = sprite && !st.prim.abe && (ctx.frame.fbmsk & 0x00FFFFFFu) == 0u && (!(ctx.test & 1u) || ((ctx.test >> 1) & 7u) == 1u);
            if (!opaqueSprite)
                coverPictures(lit->second, st, v, sprite, sx0, sy0, sx1, sy1, b.tex[d.texKey].get(), tw, th);
        }
        d.tfx = ctx.tex0.tfx;
        d.tcc = ctx.tex0.tcc;
        d.linear = st.linearFilter;
        d.wms = ctx.clamp & 3u;
        d.wmt = (ctx.clamp >> 2) & 3u;
        if (d.wms == 2u || d.wmt == 2u)
        {
            const float minu = static_cast<float>((ctx.clamp >> 4) & 0x3FFu), maxu = static_cast<float>((ctx.clamp >> 14) & 0x3FFu);
            const float minv = static_cast<float>((ctx.clamp >> 24) & 0x3FFu), maxv = static_cast<float>((ctx.clamp >> 34) & 0x3FFu);
            d.clampBox[0] = d.wms == 2u ? (minu + 0.5f) / tw : 0.0f;
            d.clampBox[2] = d.wms == 2u ? (maxu + 0.5f) / tw : 1.0f;
            d.clampBox[1] = d.wmt == 2u ? (minv + 0.5f) / th : 0.0f;
            d.clampBox[3] = d.wmt == 2u ? (maxv + 0.5f) / th : 1.0f;
        }
        // sho patch 0242: a picture drawn in tiles (the map): the GS takes each pixel's texel at its corner, so a
        // tile never reads past its own texels; librw's picture is finer than the PS2's, and with 0173's half-texel
        // step its first fine pixels in a tile read the texel before the tile's first one -- across a repeat, the far
        // side of the texture (light lines through the map at every tile edge). A nearest-sampled 2D draw is held to
        // the texels the GS reads (the same picture at 1x; PS2X_UI2D_TILE_CLAMP=0 off).
        if (!st.linearFilter && d.wms != 2u && d.wmt != 2u && !envOff("PS2X_UI2D_TILE_CLAMP"))
        {
            float u0 = 1e9f, u1 = -1e9f, v0 = 1e9f, v1 = -1e9f;
            for (int k = 0; k < (sprite ? 2 : 3); ++k)
            {
                float uu, vv;
                if (st.prim.fst)
                {
                    uu = static_cast<float>(v[k].u) / 16.0f;
                    vv = static_cast<float>(v[k].v) / 16.0f;
                }
                else
                {
                    const float q = std::fabs(v[k].q) > 1e-20f ? v[k].q : 1.0f;
                    uu = v[k].s / q * tw;
                    vv = v[k].t / q * th;
                }
                u0 = std::min(u0, uu); u1 = std::max(u1, uu);
                v0 = std::min(v0, vv); v1 = std::max(v1, vv);
            }
            // the texels read: from the first one's to the one before the far edge (in texels of this texture)
            const float tu0 = std::floor(u0 + 1e-3f), tu1 = std::max(tu0, std::ceil(u1 - 1e-3f) - 1.0f);
            const float tv0 = std::floor(v0 + 1e-3f), tv1 = std::max(tv0, std::ceil(v1 - 1e-3f) - 1.0f);
            // (mapped 1:1, words and the HUD: no half-texel step, nothing read past; left joined as before)
            const bool oneToOne = std::fabs((u1 - u0) - (maxX - minX)) < 0.01f && std::fabs((v1 - v0) - (maxY - minY)) < 0.01f;
            if (!oneToOne && tu0 >= 0.0f && tu1 <= tw - 1.0f && tv0 >= 0.0f && tv1 <= th - 1.0f) // (inside the texture: no repeat used)
            {
                d.wms = d.wmt = 2u;
                d.clampBox[0] = (tu0 + 0.5f) / tw;
                d.clampBox[1] = (tv0 + 0.5f) / th;
                d.clampBox[2] = (tu1 + 0.5f) / tw;
                d.clampBox[3] = (tv1 + 0.5f) / th;
            }
        }
    }
    // port 2800: HD FONTS -- one of FontEUR's letters from the game's glyph cache (a 4-bit texture with the cache's
    // grey palette, the uvs exactly a letter's box): librw draws it from the HD atlas (ps2x_hd_font.h)
    float hdOut[3][2] = {};
    float hdXScale = 1.0f; // port 3066: a main menu word drawn from a wider picture of another language
    if (st.prim.tme && d.texKey != 0u && d.pictureOf == 0u && fourBit(ctx.tex0.psm) && ps2xHdFontActive())
    {
        const int nraw = sprite ? 2 : 3;
        float uv[3][2];
        uint64_t key = d.texKey;
        for (int k = 0; k < nraw; ++k)
        {
            if (st.prim.fst)
            {
                uv[k][0] = static_cast<float>(v[k].u) / 16.0f / tw;
                uv[k][1] = static_cast<float>(v[k].v) / 16.0f / th;
            }
            else
            {
                const float q = std::fabs(v[k].q) > 1e-20f ? v[k].q : 1.0f;
                uv[k][0] = v[k].s / q;
                uv[k][1] = v[k].t / q;
            }
            uint32_t bu, bv;
            std::memcpy(&bu, &uv[k][0], 4);
            std::memcpy(&bv, &uv[k][1], 4);
            key = mix(key, bu | (static_cast<uint64_t>(bv) << 32));
        }
        key = mix(key, static_cast<uint64_t>(ps2xHdFontAtlasNow())); // (port 2801: whose letters are looked for)
        auto ti = s_hdTexOf.find(d.texKey);
        if (ti == s_hdTexOf.end())
        {
            HdTexOf o;
            readClut16(st, o.clut);
            o.grey = true; // FontInitGlyphCache's palette: entry n = 0x11 n grey
            for (uint32_t i = 0; i < 16u; ++i)
                o.grey = o.grey && (o.clut[i] & 0xFFFFFFu) == 0x111111u * i;
            if (s_hdTexOf.size() > 4096u)
                s_hdTexOf.clear();
            ti = s_hdTexOf.emplace(d.texKey, o).first;
        }
        bool ok = false;
        if (ti->second.grey)
        {
            auto si = s_hdSeen.find(key);
            if (si == s_hdSeen.end())
            {
                HdSeen seen;
                const HdTexels tx{ctx.tex0.psm, ctx.tex0.tbp0, std::max<uint32_t>(1u, ctx.tex0.tbw)};
                seen.ok = ps2xHdFontSwapTexelsAtlas(hdTexel, &tx, tw, th, &uv[0][0], nraw, &seen.out[0][0], nullptr, &seen.atlas);
                if (s_hdSeen.size() > 65536u)
                    s_hdSeen.clear();
                si = s_hdSeen.emplace(key, seen).first;
            }
            // port 2801: the HD texture of the atlas the letter was found in, made the first time it's needed
            HdTexOf &o = ti->second;
            const int a = si->second.atlas == 1 ? 1 : 0;
            if (si->second.ok && o.key[a] == 0u)
                if (auto t = ps2xHdFontTextureFor(a, o.clut))
                {
                    if (s_hdTex.size() >= 8u) // (FontJAP's are 64 MB: few kept; the frames hold what they use)
                    {
                        s_hdTex.clear();
                        for (auto &kv : s_hdTexOf)
                            kv.second.key[0] = kv.second.key[1] = 0u;
                    }
                    o.key[a] = t->key;
                    s_hdTex[t->key] = t;
                }
            auto hi = s_hdTex.find(o.key[a]);
            if (si->second.ok && o.key[a] != 0u && hi != s_hdTex.end() && hi->second)
            {
                ok = true;
                std::memcpy(hdOut, si->second.out, sizeof hdOut);
                d.hdKey = o.key[a];
                if (b.tex.find(d.hdKey) == b.tex.end())
                {
                    b.tex.emplace(d.hdKey, hi->second);
                    f.textures.push_back(hi->second);
                }
            }
        }
        ps2xHdFontCount(ok ? 1u : 0u, ok ? 0u : 1u);
    }
    // port 2804 / 2807: one of the six menu backdrops (a 512-wide 32-bit texture the game made from one of its
    // sho_*_bd_*.jpg; ps2x_hd_bg.h): drawn as the game's own (no HD picture since port 2807), marked hdKind 3 so that
    // librw's picture gives it the wide screen's sides
    if (d.hdKey == 0u && st.prim.tme && d.texKey != 0u && d.pictureOf == 0u && ps2xHdBgWanted())
    {
        auto ti = b.tex.find(d.texKey);
        if (ti != b.tex.end() && ti->second && ti->second->width == 512)
        {
            const uint32_t psm = ctx.tex0.psm;
            const int bits = psm == GS_PSM_T8 || psm == GS_PSM_T8H ? 8 : fourBit(psm) ? 4 : 0;
            if (ps2xHdBgIsBackdrop(*ti->second, bits))
                d.hdKind = 3; // (hdKey stays 0: the game's own texture is drawn)
        }
    }
    // port 2802: a whole texture with an HD picture of its own (the main menu's words; ps2x_hd_pics.h): librw draws
    // it from that picture, at the same place in it (hdOut), same rectangle, colour and blend
    if (d.hdKey == 0u && st.prim.tme && d.texKey != 0u && d.pictureOf == 0u && ps2xHdPicsWanted())
    {
        auto ti = b.tex.find(d.texKey);
        if (ti != b.tex.end() && ti->second)
        {
            const int nraw = sprite ? 2 : 3;
            float uv[3][2];
            for (int k = 0; k < nraw; ++k)
            {
                if (st.prim.fst)
                {
                    uv[k][0] = static_cast<float>(v[k].u) / 16.0f / tw;
                    uv[k][1] = static_cast<float>(v[k].v) / 16.0f / th;
                }
                else
                {
                    const float q = std::fabs(v[k].q) > 1e-20f ? v[k].q : 1.0f;
                    uv[k][0] = v[k].s / q;
                    uv[k][1] = v[k].t / q;
                }
            }
            const uint32_t psm = ctx.tex0.psm;
            const int bits = psm == GS_PSM_T8 || psm == GS_PSM_T8H ? 8 : fourBit(psm) ? 4 : 0;
            std::shared_ptr<const Ps2xUi2DTexture> hd;
            uint8_t kind = 0;
            if (ps2xHdPicSwap(*ti->second, bits, &uv[0][0], nraw, &hdOut[0][0], hd, kind, hdXScale) && hd)
            {
                d.hdKey = hd->key;
                d.hdKind = kind; // (port 2803: HD BUTTONS' are drawn while that option is on)
                if (b.tex.find(d.hdKey) == b.tex.end())
                {
                    b.tex.emplace(d.hdKey, hd);
                    f.textures.push_back(hd);
                }
            }
        }
    }
    d.abe = st.prim.abe;
    if (d.abe)
    {
        d.a = ctx.alpha & 3u;
        d.b = (ctx.alpha >> 2) & 3u;
        d.c = (ctx.alpha >> 4) & 3u;
        d.d = (ctx.alpha >> 6) & 3u;
        d.fix = static_cast<uint8_t>((ctx.alpha >> 32) & 0xFFu);
    }
    d.ate = ctx.test & 1u;
    d.atst = (ctx.test >> 1) & 7u;
    d.aref = static_cast<uint8_t>((ctx.test >> 4) & 0xFFu);
    d.afail = (ctx.test >> 12) & 3u;
    d.ztst = zte ? static_cast<uint8_t>(ztst) : 0xFFu; // (the pass rules and the F9 list read it)
    d.kind = Ps2xUi2DDraw::kPrim;
    d.alphaKept = (ctx.frame.fbmsk & 0xFF000000u) == 0xFF000000u;
    const float area = (maxX - minX) * (maxY - minY);
    d.opaqueFull = !st.prim.tme && !d.abe && area >= 0.85f * 512.0f * 448.0f * (sprite ? 1.0f : 0.5f);

    // the corners: positions (PS2 pixels) and texture coordinates (0..1)
    Ps2xUi2DVertex c[4];
    auto uvOf = [&](const GSVertex &p, float &u, float &vv)
    {
        if (!st.prim.tme)
        {
            u = vv = 0.0f;
            return;
        }
        if (st.prim.fst)
        {
            u = static_cast<float>(p.u) / 16.0f / tw;
            vv = static_cast<float>(p.v) / 16.0f / th;
        }
        else
        {
            const float q = std::fabs(p.q) > 1e-20f ? p.q : 1.0f;
            u = p.s / q;
            vv = p.t / q;
        }
    };
    auto colOf = [&](const GSVertex &p, Ps2xUi2DVertex &o)
    {
        o.rgba[0] = p.r;
        o.rgba[1] = p.g;
        o.rgba[2] = p.b;
        o.rgba[3] = p.a;
    };
    int nv;
    if (sprite)
    {
        // as the GS backends place a sprite: on whole pixels
        float x0 = std::floor(v[0].x) - ofx, y0 = std::floor(v[0].y) - ofy, x1 = std::floor(v[1].x) - ofx, y1 = std::floor(v[1].y) - ofy;
        float u0, v0, u1, v1;
        uvOf(v[0], u0, v0);
        uvOf(v[1], u1, v1);
        float hu0 = hdOut[0][0], hv0 = hdOut[0][1], hu1 = hdOut[1][0], hv1 = hdOut[1][1]; // port 2800
        if (x0 > x1) { std::swap(x0, x1); std::swap(u0, u1); std::swap(hu0, hu1); }
        if (y0 > y1) { std::swap(y0, y1); std::swap(v0, v1); std::swap(hv0, hv1); }
        // the GS takes a pixel's texel at its top-left corner, GL at its centre: half a pixel's worth earlier
        if (x1 > x0 && y1 > y0)
        {
            const float du = (u1 - u0) / (x1 - x0), dv = (v1 - v0) / (y1 - y0);
            const bool oneToOne = std::fabs(std::fabs(du * tw) - 1.0f) < 0.01f && std::fabs(std::fabs(dv * th) - 1.0f) < 0.01f;
            if (!oneToOne)
            {
                u0 -= 0.5f * du; u1 -= 0.5f * du;
                v0 -= 0.5f * dv; v1 -= 0.5f * dv;
            }
        }
        const float xs[4] = {x0, x1, x0, x1}, ys[4] = {y0, y0, y1, y1}, us[4] = {u0, u1, u0, u1}, vs[4] = {v0, v0, v1, v1};
        const float hus[4] = {hu0, hu1, hu0, hu1}, hvs[4] = {hv0, hv0, hv1, hv1}; // port 2800
        for (int k = 0; k < 4; ++k)
        {
            c[k].x = xs[k];
            c[k].y = ys[k];
            c[k].u = us[k];
            c[k].v = vs[k];
            c[k].hu = hus[k];
            c[k].hv = hvs[k];
            colOf(v[1], c[k]);
            c[k].z = static_cast<float>(v[1].z); // sho patch 0207
        }
        nv = 4;
        ++f.sprites;
    }
    else
    {
        for (int k = 0; k < 3; ++k)
        {
            c[k].x = v[k].x - ofx;
            c[k].y = v[k].y - ofy;
            uvOf(v[k], c[k].u, c[k].v);
            c[k].hu = hdOut[k][0]; // port 2800 (from the GS's own uvs: no half-texel step for the HD atlas)
            c[k].hv = hdOut[k][1];
            colOf(st.prim.iip ? v[k] : v[2], c[k]);
            c[k].z = static_cast<float>(v[k].z); // sho patch 0207
        }
        // the texture's steps across and down the screen
        const float den = (c[1].x - c[0].x) * (c[2].y - c[0].y) - (c[2].x - c[0].x) * (c[1].y - c[0].y);
        if (std::fabs(den) < 1e-4f)
            return;
        auto grad = [&](float a0, float a1, float a2, float &gx, float &gy)
        {
            gx = ((a1 - a0) * (c[2].y - c[0].y) - (a2 - a0) * (c[1].y - c[0].y)) / den;
            gy = ((a2 - a0) * (c[1].x - c[0].x) - (a1 - a0) * (c[2].x - c[0].x)) / den;
        };
        float ux, uy, vx, vy;
        grad(c[0].u, c[1].u, c[2].u, ux, uy);
        grad(c[0].v, c[1].v, c[2].v, vx, vy);
        const bool oneToOne = st.prim.tme && std::fabs(std::fabs(ux * tw) - 1.0f) < 0.01f && std::fabs(uy * tw) < 0.01f &&
                              std::fabs(vx * th) < 0.01f && std::fabs(std::fabs(vy * th) - 1.0f) < 0.01f;
        if (oneToOne && !envOff("PS2X_UI2D_SNAP"))
        {
            // text and HUD (mapped 1:1): placed on whole PS2 pixels where the PS2 starts drawing it, texture and all
            // (both triangles of a quad share its top-left corner, so they move together); no sub-pixel wobble
            const float dx = std::ceil(minX) - minX, dy = std::ceil(minY) - minY;
            for (int k = 0; k < 3; ++k)
            {
                c[k].x += dx;
                c[k].y += dy;
            }
        }
        else if (st.prim.tme)
            for (int k = 0; k < 3; ++k)
            {
                c[k].u -= 0.5f * (ux + uy);
                c[k].v -= 0.5f * (vx + vy);
            }
        nv = 3;
        ++f.triangles;
    }
    // port 3066: the word's rectangle made wider from the picture's left edge (where u is 0)
    if (hdXScale != 1.0f && d.hdKey != 0u)
    {
        int o = -1;
        for (int k = 1; k < nv && o < 0; ++k)
            if (std::fabs(c[k].u - c[0].u) > 1e-5f && std::fabs(c[k].x - c[0].x) > 1e-3f)
                o = k;
        if (o > 0)
        {
            const float slope = (c[o].u - c[0].u) / (c[o].x - c[0].x), left = c[0].x - c[0].u / slope;
            for (int k = 0; k < nv; ++k)
                c[k].x = left + (c[k].x - left) * hdXScale;
        }
    }
    // append, joined to the last draw when the state is the same (sho patch 0202: never across the 3D's place)
    const bool lastBefore3D = b.lastMarkAt == static_cast<int32_t>(f.draws.size()); // (0203: any 3D since the last draw)
    if (f.draws.empty() || lastBefore3D || !sameState(f.draws.back(), d) || f.draws.back().first + f.draws.back().count != f.verts.size())
    {
        d.first = static_cast<uint32_t>(f.verts.size());
        d.count = 0u;
        f.draws.push_back(d);
    }
    // scissor: cut to the scissor box (a sprite's rectangle exactly; triangles are left whole, it's rare for 2D)
    if (nv == 4)
    {
        const float cx0 = std::max(c[0].x, static_cast<float>(ctx.scissor.x0)), cx1 = std::min(c[1].x, static_cast<float>(ctx.scissor.x1) + 1.0f);
        const float cy0 = std::max(c[0].y, static_cast<float>(ctx.scissor.y0)), cy1 = std::min(c[2].y, static_cast<float>(ctx.scissor.y1) + 1.0f);
        if (cx1 <= cx0 || cy1 <= cy0)
            return;
        const float du = (c[1].u - c[0].u) / std::max(1e-6f, c[1].x - c[0].x), dv = (c[2].v - c[0].v) / std::max(1e-6f, c[2].y - c[0].y);
        const float u0 = c[0].u + (cx0 - c[0].x) * du, u1 = c[0].u + (cx1 - c[0].x) * du;
        const float v0 = c[0].v + (cy0 - c[0].y) * dv, v1 = c[0].v + (cy1 - c[0].y) * dv;
        { // port 2800: the HD uvs cut the same way
            const float dhu = (c[1].hu - c[0].hu) / std::max(1e-6f, c[1].x - c[0].x), dhv = (c[2].hv - c[0].hv) / std::max(1e-6f, c[2].y - c[0].y);
            const float hu0 = c[0].hu + (cx0 - c[0].x) * dhu, hu1 = c[0].hu + (cx1 - c[0].x) * dhu;
            const float hv0 = c[0].hv + (cy0 - c[0].y) * dhv, hv1 = c[0].hv + (cy1 - c[0].y) * dhv;
            c[0].hu = c[2].hu = hu0; c[1].hu = c[3].hu = hu1; c[0].hv = c[1].hv = hv0; c[2].hv = c[3].hv = hv1;
        }
        c[0].x = c[2].x = cx0; c[1].x = c[3].x = cx1; c[0].y = c[1].y = cy0; c[2].y = c[3].y = cy1;
        c[0].u = c[2].u = u0; c[1].u = c[3].u = u1; c[0].v = c[1].v = v0; c[2].v = c[3].v = v1;
        f.verts.push_back(c[0]); f.verts.push_back(c[1]); f.verts.push_back(c[2]);
        f.verts.push_back(c[1]); f.verts.push_back(c[3]); f.verts.push_back(c[2]);
        f.draws.back().count += 6u;
    }
    else
    {
        f.verts.push_back(c[0]); f.verts.push_back(c[1]); f.verts.push_back(c[2]);
        f.draws.back().count += 3u;
    }
}

namespace
{
    // ---------------------------------------------------------------- sho patch 0262: what the GS's buffer still holds
    // (1) 11-09 (F11 burst 03 of 11:26, a door): before a room loads the game stops drawing 3D and only washes its
    // grain (ALPHA 0x64, FIX 9) over the frame buffers for a while: on the GS the last 3D picture stays and slowly turns
    // into grey noise; librw drew those frames from black (frames 06-15 of the burst: the grain alone, mean 8 against
    // the GS's 19-22). Now a buffer whose last list had 3D stays "kept": its frames without 3D are drawn by librw over
    // its own last picture of that buffer (Ps2xUi2DFrame::keepBuffer), until the GS's copy of the buffer is black (read
    // back at most every 4 presents) or, with no GS picture to read (LIBRW ALONE), 2 s after the last 3D.
    // (2) 11-09 (burst 01 of 11:14, the loading screen after New Game): the vibration screen's background, a
    // picture uploaded into the frame buffer (0185), was still drawn under the loading screen while the GS's buffer
    // is black there (whatever blacked it out never reached this recording). Kept pictures in frames without 3D are now
    // checked against the GS's copy of their buffer every 8 presents: one that is mostly dark there (a quarter of the
    // brightness the picture has left, or less) is dropped. PS2X_UI2D_GS_CHECK=0 / PS2X_UI2D_KEEP_3D=0: off.
    struct KeepBuf
    {
        bool active = false;
        uint64_t lastScene = 0, checkAt = 0;
    };
    std::unordered_map<uint32_t, KeepBuf> s_keepBuf;   // by fbp
    std::unordered_map<uint32_t, uint64_t> s_picCheckAt; // by fbp: the next present its kept pictures are checked
    uint64_t s_logKeep3D = 0, s_logKeepEnded = 0, s_logPicsGsGone = 0, s_logGsChecks = 0;

    uint32_t gsBright(const uint8_t *gs, uint32_t psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y)
    {
        GSTexaReg texa{};
        texa.ta0 = 0x80u;
        texa.ta1 = 0x80u;
        const uint32_t c = expand(psm, readPixelIn(const_cast<uint8_t *>(gs), psm, bp, std::max(1u, bw), x, y), texa);
        return std::max({c & 0xFFu, (c >> 8) & 0xFFu, (c >> 16) & 0xFFu});
    }

    // the mean brightness (0-255) of the buffer's shown w x h, on a 32 x 28 grid
    double gsBufferBright(const uint8_t *gs, uint32_t psm, uint32_t fbp, uint32_t fbw, uint32_t w, uint32_t h)
    {
        double sum = 0.0;
        for (uint32_t j = 0; j < 28u; ++j)
            for (uint32_t i = 0; i < 32u; ++i)
                sum += gsBright(gs, psm, fbp * 32u, fbw, (2u * i + 1u) * w / 64u, (2u * j + 1u) * h / 56u);
        return sum / (32.0 * 28.0);
    }

    // a kept picture that the GS's copy of its buffer no longer has (mostly dark where it is still bright)
    bool pictureGoneOnGs(const uint8_t *gs, uint32_t fbp, const FbLayer &l, const FbPicture &o)
    {
        const uint32_t w = o.r.x1 - o.r.x0 + 1u, h = o.r.y1 - o.r.y0 + 1u;
        if (!o.tex || o.tex->width != static_cast<int>(w) || o.tex->height != static_cast<int>(h) || o.tex->rgba.size() < static_cast<size_t>(w) * h * 4u)
            return false;
        const uint32_t nx = std::min<uint32_t>(w, 12u), ny = std::min<uint32_t>(h, 12u);
        double want = 0.0, have = 0.0;
        for (uint32_t j = 0; j < ny; ++j)
            for (uint32_t i = 0; i < nx; ++i)
            {
                const uint32_t px = (2u * i + 1u) * w / (2u * nx), py = (2u * j + 1u) * h / (2u * ny);
                const uint8_t *t = &o.tex->rgba[(static_cast<size_t>(py) * w + px) * 4u];
                const double cov = o.cov.empty() ? 255.0 : static_cast<double>(o.cov[static_cast<size_t>(py) * w + px]);
                want += std::max({t[0], t[1], t[2]}) * cov / 255.0;
                have += gsBright(gs, l.psm, fbp * 32u, l.fbw, o.r.x0 + px, o.r.y0 + py);
            }
        want /= static_cast<double>(nx * ny);
        have /= static_cast<double>(nx * ny);
        return want >= 12.0 && have < want * 0.25;
    }
} // namespace

void ps2xUi2DPresent(const GSPresentationRequest &request)
{
    if (!ps2xUi2DRecording())
    {
        if (!s_build.empty())
            s_build.clear();
        s_lastOf.clear(); // (sho patch 0241)
        s_keepBuf.clear(); // (sho patch 0262)
        return;
    }
    ++s_presents;
    takeFlips(); // sho patch 0225
    // port 5411: THE PICTURE CACHE TRIMMED ON EVERY PRESENT PATH (Ally batch run 11-28, play.bat at the main menu: memory
    // up ~26 MB/s, "151 new textures ... 1057 kept (924.9 MB)"). The cache was trimmed only at the end of this function;
    // a buffer shown again with nothing new drawn into it returns early (0241 / 4850's movie under the last list), and
    // with the VU1 off by default (5502) nothing is drawn into the GS's buffers at the menu, so every present took that
    // way: each menu-movie picture (4825, 512 x 448) was kept for good. Now the trim runs here, every 64 presents, for
    // every path. PS2X_5411_OFF=1: as before
    static const bool k5411 = [] { const char *e = std::getenv("PS2X_5411_OFF"); return !(e && e[0] == '1'); }();
    if (k5411 && (s_presents & 63u) == 0u)
        trimTextures();
    const bool en1 = (request.pmode & 1u) != 0u, en2 = (request.pmode & 2u) != 0u;
    if (!en1 && !en2)
        return;
    const uint64_t dispfb = en1 ? request.dispfb1 : request.dispfb2, display = en1 ? request.display1 : request.display2;
    const uint32_t fbp = static_cast<uint32_t>(dispfb & 0x1FFu), fbw = static_cast<uint32_t>((dispfb >> 9) & 0x3Fu);
    const uint32_t fpsm = static_cast<uint32_t>((dispfb >> 15) & 0x1Fu);
    // the shown size: DISPLAY's width over its magnification, its height (half in field mode)
    uint32_t w = static_cast<uint32_t>(((display >> 32) & 0xFFFu) + 1u) / static_cast<uint32_t>(((display >> 23) & 0xFu) + 1u);
    uint32_t h = static_cast<uint32_t>(((display >> 44) & 0x7FFu) + 1u);
    if ((request.smode2 & 1u) && (request.smode2 & 2u))
        h /= 2u;
    if (w < 64u || w > 1024u)
        w = 512u;
    if (h < 64u || h > 1024u)
        h = 448u;
    w = std::min(w, std::max(1u, fbw) * 64u);
    // frame buffers shown in the last 2 s are the ones whose 2D is kept
    s_shownFbp[fbp] = s_presents;
    s_shownH = h;
    s_shownFbw = fbw;
    for (auto it = s_shownFbp.begin(); it != s_shownFbp.end();)
        it = it->second + 120u < s_presents ? s_shownFbp.erase(it) : std::next(it);

    // sho patch 0262: GS memory read back (the GPU's drawing so far), at most once a present, only when asked for
    const uint8_t *gsNow = nullptr;
    bool gsTried = false;
    auto gsMem = [&]() -> const uint8_t *
    {
        if (!gsTried)
        {
            gsTried = true;
            if (s_gsRead && !envOff("PS2X_UI2D_GS_CHECK"))
                gsNow = s_gsRead(s_gsReadCtx);
            s_logGsChecks += gsNow ? 1u : 0u;
        }
        return gsNow;
    };
    // sho patch 0269: a buffer kept from its last 3D (a door's wash) ends on its own presents, not only when a new list
    // is handed over: the wash's last frames are shown again and again (nothing new drawn) while the next room loads,
    // and that check never ran, so librw kept the old room under the loading screen (F9 captures 01 and 09 of 13:58 /
    // 14:30: keep=1 for 1163 and 328393 frames). It ends 90 presents after the last 3D (PS2X_UI2D_KEEP_PRESENTS), or
    // when the GS's copy of the buffer is about as dark as the grain alone (mean under 12 of 255; was 3, which the
    // grain, about 9, never reaches). The list up is then shown again without the kept picture under it.
    static const uint64_t kKeepPresents = []
    {
        const char *e = std::getenv("PS2X_UI2D_KEEP_PRESENTS");
        const long v = e && *e ? std::strtol(e, nullptr, 10) : 90;
        return static_cast<uint64_t>(v > 0 ? v : 90);
    }();
    auto keepEnded = [&](KeepBuf &kb, bool force) -> bool
    {
        bool ended = force || kb.lastScene + kKeepPresents < s_presents;
        if (!ended && s_presents >= kb.checkAt)
        {
            kb.checkAt = s_presents + 4u;
            if (const uint8_t *gs = gsMem())
                ended = gsBufferBright(gs, fpsm, fbp, fbw, w, h) < 12.0;
        }
        if (ended)
        {
            kb.active = false;
            ++s_logKeepEnded;
        }
        return ended;
    };
    {
        auto kit = s_keepBuf.find(fbp);
        if (kit != s_keepBuf.end() && kit->second.active && keepEnded(kit->second, false))
        {
            std::lock_guard<std::mutex> lock(s_pubMutex);
            if (s_latest && s_latest->keepBuffer && s_latest->fbp == fbp)
            {
                auto g = std::make_shared<Ps2xUi2DFrame>(*s_latest);
                g->keepBuffer = false;
                g->sameAs = 0u;
                g->serial = s_serial.fetch_add(1u) + 1u;
                auto lo = s_lastOf.find(fbp);
                if (lo != s_lastOf.end() && lo->second.first == s_latest)
                    lo->second.first = g;
                publishLatest(g); // (sho patch 0295)
            }
        }
    }

    // sho patch 0189: the window asks for a picture every vsync, but the game makes a new frame only every second one
    // (30 a second in 3D): a second showing of the same frame has had no draws or uploads since the last one. That
    // one used to be published as a new list with "no 3D in it" (the frame's old uploaded pictures alone), so librw
    // drew no 3D every other frame: the whole-screen picture flickered to black. Now it keeps the last list.
    static uint64_t s_eventAtLastPresent = ~0ull;
    // (sho patch 0225: a list closed at a flip and not shown yet is new, whatever was presented in between)
    const auto pendingIt = s_build.find(fbp);
    const bool pendingDone = pendingIt != s_build.end() && pendingIt->second.done;
    const bool nothingNew = s_event == s_eventAtLastPresent && !s_sceneElsewhere && !pendingDone;
    s_eventAtLastPresent = s_event;
    if (nothingNew)
    {
        bool have = false;
        {
            std::lock_guard<std::mutex> lock(s_pubMutex);
            have = static_cast<bool>(s_latest);
        }
        if (have)
        {
            ++s_logRepeats;
            return;
        }
    }

    // (sho patch 0185) uploads into it become pictures; ones from earlier frames go under this frame's stream, unless
    // 3D was drawn over the frame
    fbFinish(fbp);
    auto bit = s_build.find(fbp);
    Stream *live = bit != s_build.end() ? &bit->second : nullptr;
    // sho patch 0225: the list handed over is the one the game finished in this buffer (closed at its flip), not what
    // it has drawn into the buffer since. Without a closed one, a live list drawn into lately is the next frame, half
    // done: the last list stays up. (A list the game let be for 6 presents is shown as it is: a screen drawn without
    // flips, or a flip this code never saw.) Buffers flipped onto without a closed list, as before, while no flip has
    // been seen for 16 presents: a game or screen that doesn't flip.
    Stream *stream = live;
    bool fromDone = false, heldBack = false, quietShown = false;
    const bool flipping = s_lastFlipAt != 0u && s_lastFlipAt + 16u > s_presents + 1u && !envOff("PS2X_UI2D_FLIPS");
    if (live && live->done)
    {
        stream = live->done.get();
        fromDone = true;
    }
    else if (live && flipping)
    {
        if (!live->drawn())
            stream = nullptr; // (nothing drawn into it since its closed list was shown: nothing to show)
        else if (live->touched + 6u > s_presents)
            heldBack = true;
        else
            quietShown = true;
    }
    // port 4402: 11-25 (F11 bursts 01 / 02 of 8:05 / 8:09 PM CT, Greenfield Apartments 2nd and 1st floor):
    // the picture blinked black while walking. In the black frames the list closed at the buffer's flip held only the
    // torch's passes and the frame's black clear (1600 3D batches against 18000-31000, scene_at=1, the clear OVER the
    // 3D): the flip came after the game had already begun the buffer's next frame, so the room it drew after the clear
    // went into the next list. The GS's own picture of those frames is black too (gs png, a frame later). Now such a
    // list (a wipe after all of its 3D) isn't shown: the last list stays up, at most 2 presents in a row (a real cut
    // to black still shows). PS2X_4402_OFF=1: as before
    static const bool k4402 = [] { const char *e = std::getenv("PS2X_4402_OFF"); return !(e && *e == '1'); }();
    if (k4402 && fromDone && stream && live && cutAtFlip(*stream) && s_4402InRow < 2u)
    {
        ++s_4402InRow;
        ++s_log4402Held;
        live->done.reset();
        heldBack = true;
    }
    else if (fromDone && stream)
        s_4402InRow = 0u;
    if (heldBack)
    {
        ++s_logHeldBack;
        stream = nullptr;
    }
    if (stream)
        resolveScene(*stream); // sho patch 0203
    FbLayer *layer = nullptr;
    if (auto lit = s_fbLayer.find(fbp); !heldBack && lit != s_fbLayer.end())
        layer = &lit->second;
    bool oldPics = false;
    if (layer)
    {
        if (stream && stream->hasScene())
            layer->pics.erase(std::remove_if(layer->pics.begin(), layer->pics.end(), [](const FbPicture &o) { return !o.thisFrame; }),
                              layer->pics.end());
        else if (!layer->pics.empty() && s_presents >= s_picCheckAt[fbp] &&
                 std::any_of(layer->pics.begin(), layer->pics.end(), [](const FbPicture &o) { return !o.thisFrame; }))
        {
            // sho patch 0262: kept pictures the GS's buffer no longer has
            s_picCheckAt[fbp] = s_presents + 8u;
            if (const uint8_t *gs = gsMem())
            {
                const size_t before = layer->pics.size();
                layer->pics.erase(std::remove_if(layer->pics.begin(), layer->pics.end(),
                                                 [&](const FbPicture &o) { return !o.thisFrame && pictureGoneOnGs(gs, fbp, *layer, o); }),
                                  layer->pics.end());
                s_logPicsGsGone += before - layer->pics.size();
            }
        }
        for (const FbPicture &o : layer->pics)
            oldPics = oldPics || !o.thisFrame;
    }
    const bool layerUsed = layer && (layer->added != 0u || !layer->pics.empty());
    const bool drawnNew = (stream && stream->f && !stream->f->verts.empty()) || oldPics;
    // a picture uploaded straight into the shown frame (a movie): most of its pages written by uploads since shown
    uint64_t bgKey = 0;
    std::shared_ptr<const Ps2xUi2DTexture> bgTex;
    // port 4825: a movie the PC plays (MPEG.cpp): its picture is the background, whatever GS memory holds
    uint64_t nativeSerial4825 = 0;
    // port 4850: 11-27 4:10 PM CT (GS off, F9 02-04): "Main menu video goes through the loading screen
    // sometimes" and "the main menu video causes the text to blink on the main menu". (1) The movie the PC plays was the
    // background of every buffer shown while it was open, also when the game had stopped stepping it (the loading
    // screen: the menu's movie still open, its pictures no longer put into the frame): now only while the game stepped
    // it in the last 4 presents (counted in presents, not the PC's clock). (2) A buffer shown again with nothing new
    // drawn into it (sho patch 0241: its last list shown again, the menu's words) was taken as a movie picture alone,
    // because the movie made it a "new picture": the words were missing from those frames. Now that buffer's last list is
    // shown again with the newest movie picture under it (below). PS2X_4850_OFF=1: as before
    extern uint64_t ps2xNativeMovieSteps4850(); // (Kernel/Stubs/MPEG.cpp)
    static const bool kOff4850 = [] { const char *e = std::getenv("PS2X_4850_OFF"); return e && *e == '1'; }();
    static uint64_t s_steps4850 = 0, s_stepAt4850 = 0;
    {
        const uint64_t steps = ps2xNativeMovieSteps4850();
        if (steps != s_steps4850)
        {
            s_steps4850 = steps;
            s_stepAt4850 = s_presents;
        }
    }
    // port 4851: (1) undone (11-27 4:50 PM CT: "reverse whatever that was, because it wasn't the thing I was talking
    // about": he meant the save/load screen, which (2) covers). The movie is the background again whenever it's open.
    // PS2X_4851_OFF=1: 4850's rule (1) back
    static const bool kOff4851 = [] { const char *e = std::getenv("PS2X_4851_OFF"); return e && *e == '1'; }();
    const bool stepped4850 = kOff4850 || !kOff4851 || s_stepAt4850 + 4u >= s_presents;
    bool native4850 = false;
    if (ps2xNativeMovieShowing4825(nativeSerial4825) && stepped4850)
    {
        native4850 = !kOff4850;
        bgKey = mix(mix(0x4825u, nativeSerial4825), fbp | (static_cast<uint64_t>(fpsm) << 20) | (static_cast<uint64_t>(w) << 32) |
                    (static_cast<uint64_t>(h) << 48)) | 1u;
        auto it = s_texCache.find(bgKey);
        if (it != s_texCache.end())
        {
            it->second.lastUsed = s_presents;
            bgTex = it->second.tex;
        }
        else
        {
            auto t = std::make_shared<Ps2xUi2DTexture>();
            t->key = bgKey;
            t->width = static_cast<int>(w);
            t->height = static_cast<int>(h);
            t->rgba.resize(static_cast<size_t>(w) * h * 4u);
            nativeMovieTexture4825(*t, fpsm, w, h);
            s_texBytes += t->rgba.size();
            s_texCache[bgKey] = TexEntry{t, s_presents};
            ++s_newTextures;
            bgTex = t;
            // port 5917: each movie picture is new (its serial is in its key), so the cache never finds an old one
            // again, but it kept every one for 600 presents: up to 288 pictures, 292 MB, during the opening and the
            // lobby load (laptop C3). Only the newest 2 stay cached now; a frame that still shows an older one holds
            // its own reference, so nothing drawn changes. PS2X_5917_OFF=1: as before.
            static const bool s_off5917 = [] { const char *e = std::getenv("PS2X_5917_OFF"); return e && *e == '1'; }();
            static uint64_t s_movieKeys5917[2] = {0, 0};
            if (!s_off5917)
            {
                if (const uint64_t old = s_movieKeys5917[0]; old != 0u && old != bgKey)
                    if (auto oit = s_texCache.find(old); oit != s_texCache.end())
                    {
                        s_texBytes -= oit->second.tex->rgba.size();
                        s_texCache.erase(oit);
                    }
                s_movieKeys5917[0] = s_movieKeys5917[1];
                s_movieKeys5917[1] = bgKey;
            }
        }
        if (native4850)
        {
            if (s_movieKeys4850.size() > 256u)
                s_movieKeys4850.clear();
            s_movieKeys4850[bgKey] = true;
        }
    }
    else if (!s_mem.empty())
    {
        uint32_t pages = 0, fresh = 0;
        uint64_t k = mix(0xB6u, fbp | (static_cast<uint64_t>(fpsm) << 20));
        forPages(fbp * 32u, fbw, fpsm, 0u, 0u, w - 1u, h - 1u, [&](uint32_t p)
        {
            ++pages;
            if (s_pageUpload[p] > s_lastBgUpload[p])
                ++fresh;
            s_lastBgUpload[p] = s_event;
            k = mix(k, pageHash(p));
        });
        // (what the game drew over it after the upload comes as 2D in the list, drawn on top)
        const bool s_bgOn = pages != 0u && fresh * 2u >= pages && !layerUsed; // (0185: uploads already made pictures)
        if (s_bgOn)
        {
            bgKey = k | 1u;
            auto it = s_texCache.find(bgKey);
            if (it != s_texCache.end())
            {
                it->second.lastUsed = s_presents;
                bgTex = it->second.tex;
            }
            else
            {
                const auto t0 = std::chrono::steady_clock::now();
                auto t = std::make_shared<Ps2xUi2DTexture>();
                t->key = bgKey;
                t->width = static_cast<int>(w);
                t->height = static_cast<int>(h);
                t->rgba.resize(static_cast<size_t>(w) * h * 4u);
                GSTexaReg texa{};
                texa.ta0 = 0x80u;
                texa.ta1 = 0x80u;
                // port 4801/4803: the movie's picture from the decoder (checked against GS memory, or with
                // PS2X_4801_NO_GS=1 taken without reading GS memory)
                movie4801(*t, fpsm, w, h, texa, [&]
                {
                    for (uint32_t y = 0; y < h; ++y)
                        for (uint32_t x = 0; x < w; ++x)
                        {
                            const uint32_t c = (expand(fpsm, readPixel(fpsm, fbp * 32u, std::max(1u, fbw), x, y), texa) & 0xFFFFFFu) | 0x80000000u;
                            std::memcpy(&t->rgba[(static_cast<size_t>(y) * w + x) * 4u], &c, 4);
                        }
                });
                s_texBytes += t->rgba.size();
                s_texCache[bgKey] = TexEntry{t, s_presents};
                ++s_newTextures;
                s_decodeMs += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
                bgTex = t;
            }
        }
    }
    // sho patch 0241: shown again with nothing new drawn or uploaded into it since its list was handed over (its stream
    // is gone), while something happened elsewhere (the menu movie going into the other buffer): the buffer still holds
    // what that list drew. The kept pictures alone were handed over as a new list: the main menu's words were missing
    // from one frame in every few (F11 burst 02, frame 03: the movie picture only). Its last list is shown again.
    // port 4850: (2) with the movie the PC plays as the background: that buffer's last list again, if it had the movie under
    // it too, with the newest movie picture
    const bool movieAgain4850 = native4850 && bgTex && [&]
    {
        auto lo = s_lastOf.find(fbp);
        return lo != s_lastOf.end() && lo->second.first && s_movieKeys4850.count(lo->second.first->backgroundKey) != 0u;
    }();
    if (!heldBack && !stream && (!bgTex || movieAgain4850) && (!layer || layer->added == 0u) && !envOff("PS2X_UI2D_KEEP_BUFFER"))
    {
        auto lo = s_lastOf.find(fbp);
        if (lo != s_lastOf.end() && lo->second.first && lo->second.second + 8u >= s_presents) // (lately: not another screen's)
        {
            {
                std::lock_guard<std::mutex> lock(s_pubMutex);
                if (movieAgain4850 && lo->second.first->backgroundKey != bgKey) // port 4850: a new movie picture under it
                {
                    auto g = std::make_shared<Ps2xUi2DFrame>(*lo->second.first);
                    const uint64_t oldKey = g->backgroundKey;
                    for (auto &t : g->textures)
                        if (t && t->key == oldKey)
                            t = bgTex;
                    g->backgroundKey = bgKey;
                    g->sameAs = 0u; // (a picture of its own: the movie moved on)
                    g->serial = s_serial.fetch_add(1u) + 1u;
                    publishLatest(g);
                    lo->second.first = g;
                    ++s_logMovieAgain4850;
                }
                else if (s_latest != lo->second.first) // (up already: left as it is; else a copy, as a new list)
                {
                    auto g = std::make_shared<Ps2xUi2DFrame>(*lo->second.first);
                    g->sameAs = lo->second.first->sameAs ? lo->second.first->sameAs : lo->second.first->serial; // sho patch 0262
                    g->serial = s_serial.fetch_add(1u) + 1u;
                    publishLatest(g); // (sho patch 0295)
                    lo->second.first = g;
                }
            }
            ++s_logKeptOf;
            lo->second.second = s_presents; // (still what that buffer holds)
            if (layer)
                for (FbPicture &o : layer->pics)
                    o.thisFrame = false;
            return;
        }
    }
    // sho patch 0202: the frame handed over: the pictures kept from earlier frames first, then this frame's stream in
    // its order, the 3D's place carried along; then the passes are decided, once, from that order
    if (!heldBack && (drawnNew || bgTex || stream))
    {
        const bool haveList = stream && stream->f && !stream->f->verts.empty();
        std::shared_ptr<Ps2xUi2DFrame> f = haveList && !oldPics ? stream->f : std::make_shared<Ps2xUi2DFrame>();
        if (stream)
        {
            f->sceneAt = stream->sceneAt;
            f->scene3D = stream->scene3D;
            f->small3D = stream->small3D;
            f->sceneRestarts = stream->sceneRestarts; // sho patch 0203
            f->flipNo = stream->flipNo; // sho patch 0295
        }
        if (oldPics)
        {
            std::unordered_map<uint64_t, std::shared_ptr<const Ps2xUi2DTexture>> have;
            for (const FbPicture &o : layer->pics)
                if (!o.thisFrame)
                    pushPicture(*f, &have, o);
            const int32_t kept = static_cast<int32_t>(f->draws.size());
            if (stream && stream->f)
            {
                const Ps2xUi2DFrame &g = *stream->f;
                const uint32_t base = static_cast<uint32_t>(f->verts.size());
                f->verts.insert(f->verts.end(), g.verts.begin(), g.verts.end());
                for (Ps2xUi2DDraw d : g.draws)
                {
                    d.first += base;
                    f->draws.push_back(d);
                }
                for (const auto &t : g.textures)
                    if (have.emplace(t->key, t).second)
                        f->textures.push_back(t);
                f->sprites = g.sprites;
                f->triangles = g.triangles;
                f->skippedDrawnTex = g.skippedDrawnTex;
                f->skippedMasked = g.skippedMasked;
            }
            if (stream && stream->hasScene())
                f->sceneAt = stream->sceneAt + kept; // (the 3D's place, after the kept pictures)
        }
        else if (!haveList && stream && stream->f)
        {
            // nothing 2D this frame (only 3D, or masked passes): an empty list, so old menus don't stay up
            f->skippedDrawnTex = stream->f->skippedDrawnTex;
            f->skippedMasked = stream->f->skippedMasked;
        }
        // 3D drawn into another buffer this frame (a frame made elsewhere and copied in): the scene goes first
        if (f->sceneAt < 0 && (fromDone ? stream->elsewhere : s_sceneElsewhere))
        {
            f->sceneAt = 0;
            f->sceneElsewhere = true;
        }
        f->closedBy = fromDone ? 1u : quietShown ? 2u : 0u; // sho patch 0225
        s_logDoneShown += fromDone ? 1u : 0u;
        s_logQuietShown += quietShown ? 1u : 0u;
        f->width = w;
        f->height = h;
        if (bgTex)
        {
            f->backgroundKey = bgKey;
            f->textures.push_back(bgTex);
        }
        ps2xUi2DAssignPasses(*f);
        f->fbp = fbp; // sho patch 0262
        {
            KeepBuf &kb = s_keepBuf[fbp];
            if (f->had3D())
            {
                kb.active = !envOff("PS2X_UI2D_KEEP_3D");
                kb.lastScene = s_presents;
                kb.checkAt = 0u;
            }
            else if (kb.active)
            {
                if (!keepEnded(kb, bgTex != nullptr)) // (bgTex: a picture over the whole buffer, a movie)
                {
                    f->keepBuffer = true;
                    ++s_logKeep3D;
                }
            }
        }
        f->serial = s_serial.fetch_add(1u) + 1u;
        ++s_logFrames;
        s_logSprites += f->sprites;
        s_logTris += f->triangles;
        s_logDraws += f->draws.size();
        s_logSkipDrawn += f->skippedDrawnTex;
        s_logSkipMasked += f->skippedMasked;
        s_logBg += bgTex ? 1u : 0u;
        s_log3D += f->had3D() ? 1u : 0u;
        s_logUnder += f->under;
        s_logOver += f->over;
        s_logSkipClear += f->skippedClears;
        s_logSkipDepth += f->skippedDepth3D;
        s_logSmall3D += f->small3D;
        s_logRestarts += f->sceneRestarts != 0u ? 1u : 0u;
        {
            std::lock_guard<std::mutex> lock(s_pubMutex);
            publishLatest(f); // (sho patch 0295)
        }
        s_lastOf[fbp] = {f, s_presents}; // sho patch 0241
        if (fromDone && live->drawn())
            live->done.reset(); // (sho patch 0225: the live list, the next frame's, goes on)
        else if (bit != s_build.end())
            s_build.erase(bit);
        if (!fromDone)
            s_sceneElsewhere = false;
    }
    if (layer)
    {
        s_logFbPics += layer->added;
        for (FbPicture &o : layer->pics)
        {
            o.thisFrame = false;
            if (o.touched) // sho patch 0240: what's left of it, for its next showings
            {
                uint8_t m = 0u;
                for (uint8_t c : o.cov)
                    m = std::max(m, c);
                const float was = o.dim;
                o.dim = static_cast<float>(m) / 255.0f; // (sho patch 0242: also under a colour: it fades rather than going at once)
                s_logPicsDimmed += (o.dim < 0.995f && was >= 0.995f) ? 1u : 0u;
                o.touched = false;
            }
        }
        layer->added = 0u;
    }
    // (sho patch 0195) lists of buffers that aren't shown go once they've had 4 presents without a draw
    for (auto it = s_build.begin(); it != s_build.end();)
    {
        if (s_shownFbp.count(it->first) == 0u && it->second.touched + 4u < s_presents)
        {
            bakeStale(it->second, it->first); // sho patch 0271
            it = s_build.erase(it);
        }
        else
            it = std::next(it);
    }
    for (auto it = s_frameTarget.begin(); it != s_frameTarget.end();)
        it = it->second + 120u < s_presents ? s_frameTarget.erase(it) : std::next(it);
    for (auto it = s_fbLayer.begin(); it != s_fbLayer.end();)
    {
        // (a frame buffer neither shown nor drawn into for 2 s: its pictures go)
        const bool gone = s_shownFbp.count(it->first) == 0u && s_frameTarget.count(it->first) == 0u;
        if (gone)
            it = s_fbLayer.erase(it);
        else
            ++it;
    }
    if (!k5411 && (s_presents & 63u) == 0u) // (port 5411: done above)
        trimTextures();

    const auto now = std::chrono::steady_clock::now();
    if (now - s_lastLog > std::chrono::seconds(5) && s_logFrames)
    {
        const double n = static_cast<double>(s_logFrames);
        char line[512];
        std::snprintf(line, sizeof line,
                      "[ui2d] librw 2D, per frame (%llu frames): %.0f sprites, %.0f triangles in %.0f draws; left out: %.0f textured from "
                      "GS-drawn memory, %.0f masked; %llu with a movie/still picture, %llu with 3D; %u new textures (%.1f ms), %zu kept (%.1f MB); "
                      "frame %ux%u at 0x%x; %llu pictures uploaded into the frame; %llu repeats kept the last list",
                      static_cast<unsigned long long>(s_logFrames), s_logSprites / n, s_logTris / n, s_logDraws / n, s_logSkipDrawn / n,
                      s_logSkipMasked / n, static_cast<unsigned long long>(s_logBg), static_cast<unsigned long long>(s_log3D), s_newTextures, s_decodeMs,
                      s_texCache.size(), s_texBytes / 1048576.0, w, h, fbp, static_cast<unsigned long long>(s_logFbPics),
                      static_cast<unsigned long long>(s_logRepeats)); // (0189: repeats)
        std::fprintf(ps2xDiagLog(), "%s\n", line); // port 6405
        // (sho patch 0195) clears, copies redrawn on the CPU, and the textures left out most, with what kept them out
        std::fprintf(ps2xDiagLog(), "[ui2d] %llu frame clears, %llu GS->GS copies made from the 2D list, %llu textures the game drew in 2D into "
                             "another buffer redrawn (sho 0209), %llu such buffers redrawn into memory as their list went (sho 0271), %llu draws of a frame buffer's copy drawn from librw's picture of it (sho 0277), %llu textures the game drew in 3D into a small raster read from GS memory (sho 0212); "
                             "%llu kept pictures dimmed by see-through draws over them, %llu dropped once drawn over or faded out (sho 0240); "
                             "%llu presents of a buffer with nothing new in it showed its own last list (sho 0241), %llu of them with the movie's newest picture under it (port 4850)\n",
                     static_cast<unsigned long long>(s_logClears), static_cast<unsigned long long>(s_logCopies2D),
                     static_cast<unsigned long long>(s_logTargets2D), static_cast<unsigned long long>(s_logTargetsBaked), static_cast<unsigned long long>(s_logFrameCopyDraws),
                     static_cast<unsigned long long>(s_logGsReads),
                     static_cast<unsigned long long>(s_logPicsDimmed), static_cast<unsigned long long>(s_logPicsFaded),
                     static_cast<unsigned long long>(s_logKeptOf), static_cast<unsigned long long>(s_logMovieAgain4850));
        // sho patch 0202: the passes, per frame
        std::fprintf(ps2xDiagLog(), "[ui2d] frame assembly, per frame: %.1f draws under the 3D, %.1f over it, %.1f clears and %.1f depth-tested draws "
                             "after the 3D left out, %.1f small-scissor 3D passes (not the scene); scene taken after a wipe of earlier "
                             "3D in %llu frames\n",
                     s_logUnder / n, s_logOver / n, s_logSkipClear / n, s_logSkipDepth / n, s_logSmall3D / n,
                     static_cast<unsigned long long>(s_logRestarts));
        s_logUnder = s_logOver = s_logSkipClear = s_logSkipDepth = s_logSmall3D = s_logRestarts = 0;
        // sho patch 0262
        std::fprintf(ps2xDiagLog(), "[ui2d] frames without 3D drawn over the buffer's last picture: %llu (%llu buffers let go: dark on the GS, 90 presents after the 3D (sho 0269) or "
                             "a movie); kept pictures dropped as gone from the GS's buffer: %llu; GS memory reads for these: %llu (sho 0262)\n",
                     static_cast<unsigned long long>(s_logKeep3D), static_cast<unsigned long long>(s_logKeepEnded),
                     static_cast<unsigned long long>(s_logPicsGsGone), static_cast<unsigned long long>(s_logGsChecks));
        s_logKeep3D = s_logKeepEnded = s_logPicsGsGone = s_logGsChecks = 0;
        // sho patch 0225: the frames as the game's flips cut them
        std::fprintf(ps2xDiagLog(), "[ui2d] display flips: %llu seen; %llu lists shown as closed at their flip, %llu half-drawn lists held back "
                             "(the last list kept), %llu lists shown after 6 quiet presents (sho 0227)\n",
                     static_cast<unsigned long long>(s_logFlips), static_cast<unsigned long long>(s_logDoneShown),
                     static_cast<unsigned long long>(s_logHeldBack), static_cast<unsigned long long>(s_logQuietShown));
        s_logFlips = s_logDoneShown = s_logHeldBack = s_logQuietShown = 0;
        if (!s_skips.empty())
        {
            std::vector<std::pair<uint64_t, SkipInfo>> v(s_skips.begin(), s_skips.end());
            std::sort(v.begin(), v.end(), [](const auto &a, const auto &b) { return a.second.count > b.second.count; });
            for (size_t i = 0; i < v.size() && i < 6u; ++i)
            {
                const uint64_t k = v[i].first;
                const SkipInfo &si = v[i].second;
                const uint32_t who = si.who, kind = who >> 16, id = who & 0xFFFFu;
                char by[64];
                if (si.page < 0) std::snprintf(by, sizeof by, "?");
                else if (kind == 1u) std::snprintf(by, sizeof by, "drawn into as FRAME 0x%x", id);
                else if (kind == 2u) std::snprintf(by, sizeof by, "drawn into as Z 0x%x", id);
                else if (kind == 3u) std::snprintf(by, sizeof by, "a GS->GS copy from page 0x%x", id);
                else if (kind == 4u) std::snprintf(by, sizeof by, "cleared as FRAME 0x%x", id);
                else std::snprintf(by, sizeof by, "%s", si.neverUploaded ? "never uploaded" : "?");
                std::fprintf(ps2xDiagLog(), "[ui2d]   left out: texture block 0x%llx tbw %llu psm 0x%02llx %ux%u (drawn into FRAME 0x%llx) x%llu: page 0x%x %s\n",
                             static_cast<unsigned long long>(k & 0x3FFFu), static_cast<unsigned long long>((k >> 14) & 0x3Fu),
                             static_cast<unsigned long long>((k >> 20) & 0x3Fu), 1u << ((k >> 26) & 15u), 1u << ((k >> 30) & 15u),
                             static_cast<unsigned long long>(k >> 34), static_cast<unsigned long long>(si.count), si.page < 0 ? 0u : unsigned(si.page), by);
            }
            s_skips.clear();
        }
        if (s_logGsReadsWide) // sho patch 0257
            std::fprintf(ps2xDiagLog(), "[ui2d] %llu textures wider than 256 read from GS memory on 2D screens (sho 0257)\n",
                         static_cast<unsigned long long>(s_logGsReadsWide));
        s_logGsReadsWide = 0;
        if (s_logGsReads2D) // sho patch 0298
            std::fprintf(ps2xDiagLog(), "[ui2d] %llu pictures read from GS memory on a screen without 3D right after play or over depth-buffer pages (sho 0298)\n",
                         static_cast<unsigned long long>(s_logGsReads2D));
        s_logGsReads2D = 0;
        if (s_logGsReadsAny2D || s_logGsReadsRefused2D) // port 2143
            std::fprintf(ps2xDiagLog(), "[ui2d] port 2143: %llu full-screen pictures read from GS memory on a screen without 3D whoever wrote them, %llu still refused (a shown buffer's pages)\n",
                         static_cast<unsigned long long>(s_logGsReadsAny2D), static_cast<unsigned long long>(s_logGsReadsRefused2D));
        s_logGsReadsAny2D = s_logGsReadsRefused2D = 0;
        if (s_log4403Taken || !s_skips4403.empty()) // port 4403
        {
            std::fprintf(ps2xDiagLog(), "[ui2d] port 4403: %llu draws taken by the texels they read (the rest of their texture drawn by the GS)\n",
                         static_cast<unsigned long long>(s_log4403Taken));
            for (const auto &e : s_skips4403)
            {
                const uint64_t k = e.first;
                std::fprintf(ps2xDiagLog(), "[ui2d] port 4403: left out over the 3D: texture block 0x%llx tbw %llu psm 0x%02llx %ux%u (FRAME 0x%llx) x%llu: page 0x%x who 0x%x%s\n",
                             static_cast<unsigned long long>(k & 0x3FFFu), static_cast<unsigned long long>((k >> 14) & 0x3Fu),
                             static_cast<unsigned long long>((k >> 20) & 0x3Fu), 1u << ((k >> 26) & 15u), 1u << ((k >> 30) & 15u),
                             static_cast<unsigned long long>(k >> 34), static_cast<unsigned long long>(e.second.count),
                             e.second.page < 0 ? 0u : unsigned(e.second.page), e.second.who, e.second.neverUploaded ? " never uploaded" : "");
            }
        }
        s_log4403Taken = 0;
        s_skips4403.clear();
        if (s_log4402Held) // port 4402
            std::fprintf(ps2xDiagLog(), "[ui2d] port 4402: %llu lists closed at their flip with nothing 3D after their clear not shown (the last list kept)\n",
                         static_cast<unsigned long long>(s_log4402Held));
        s_log4402Held = 0;
        if (s_log4400Reads) // port 4400
            std::fprintf(ps2xDiagLog(), "[ui2d] port 4400: %llu pictures copied out of a shown buffer read from GS memory on a screen without 3D (the pill puzzle)\n",
                         static_cast<unsigned long long>(s_log4400Reads));
        s_log4400Reads = 0;
        if (s_log4801Used[0] || s_log4801Used[1] || s_log4801Used[2] || s_log4801Missed || s_log4801NoGs) // port 4801
            std::fprintf(ps2xDiagLog(), "[ui2d] port 4801: %llu movie pictures the same as the decoder's, pixel for pixel (%llu its newest, %llu the one before, %llu two before), %llu matched none (GS memory's used), %llu drawn from the decoder without GS memory\n",
                         static_cast<unsigned long long>(s_log4801Used[0] + s_log4801Used[1] + s_log4801Used[2]),
                         static_cast<unsigned long long>(s_log4801Used[0]), static_cast<unsigned long long>(s_log4801Used[1]),
                         static_cast<unsigned long long>(s_log4801Used[2]), static_cast<unsigned long long>(s_log4801Missed),
                         static_cast<unsigned long long>(s_log4801NoGs));
        s_log4801Used[0] = s_log4801Used[1] = s_log4801Used[2] = s_log4801Used[3] = s_log4801NoGs = s_log4801Missed = 0;
        s_logClears = s_logCopies2D = s_logTargets2D = s_logTargetsBaked = s_logFrameCopyDraws = s_logGsReads = 0;
        s_logPicsDimmed = s_logPicsFaded = s_logKeptOf = s_logMovieAgain4850 = 0;
        s_logFbPics = 0;
        s_logRepeats = 0;
        s_lastLog = now;
        s_logFrames = s_logSprites = s_logTris = s_logDraws = s_logSkipDrawn = s_logSkipMasked = s_logBg = s_log3D = 0;
        s_newTextures = 0;
        s_decodeMs = 0.0;
    }
}

// sho patch 0225
void ps2xUi2DDisplayFlip(int circuit, uint32_t fbp, uint64_t flipNo)
{
    if (circuit < 0 || circuit > 1 || !ps2xUi2DRecording())
        return;
    std::lock_guard<std::mutex> lock(s_flipMutex);
    if (s_flipQueue.size() < 4096u)
        s_flipQueue.push_back(FlipQueued{static_cast<uint8_t>(circuit), fbp & 0x1FFu, flipNo});
}

// sho patch 0295
bool ps2xUi2DLatestFor(uint64_t flipNo, std::shared_ptr<const Ps2xUi2DFrame> &out)
{
    std::lock_guard<std::mutex> lock(s_pubMutex);
    out = s_latest;
    if (!out || flipNo == 0u || out->flipNo == 0u || out->flipNo <= flipNo || out->flipNo > flipNo + 4u)
        return static_cast<bool>(out); // (far ahead: the 3D stopped -- a menu -- so the newest)
    for (auto it = s_recent.rbegin(); it != s_recent.rend(); ++it)
        if (*it && (*it)->flipNo != 0u && (*it)->flipNo <= flipNo)
        {
            out = *it;
            break;
        }
    return true;
}

uint64_t ps2xUi2DLatestFlipNo()
{
    std::lock_guard<std::mutex> lock(s_pubMutex);
    return s_latest ? s_latest->flipNo : 0u;
}

bool ps2xUi2DLatest(std::shared_ptr<const Ps2xUi2DFrame> &out)
{
    std::lock_guard<std::mutex> lock(s_pubMutex);
    out = s_latest;
    return static_cast<bool>(out);
}
