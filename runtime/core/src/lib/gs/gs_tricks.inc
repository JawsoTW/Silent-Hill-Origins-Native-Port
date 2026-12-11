// sho patch 0129: an inventory of the GS "tricks" the game's drawing relies on, for moving the drawing to librw
// (which draws at the RenderWare level and can't count on GS quirks). Logs only: nothing drawn changes. Off unless
// PS2X_GS_TRICKS=1 or gs_tricks=1 in sho_pc.ini; then every primitive, palette load and transfer is sorted into
// cases, counted (total, frames it showed up in, per frame on average and at most) with the game functions that
// sent it, and logs\gs_tricks.txt is written every 30 s, on F10 and at exit, most frequent first:
//   (a) alpha blending: ALPHA's A/B/C/D/FIX and whether PC fixed-function blending does it exactly
//   (b) a frame or Z buffer read back as a texture (the texture's pages overlap a target drawn in the last 2
//       frames), with the formats on both sides (32-bit drawn, read as 16/8/4-bit or T8H/T4HL/T4HH ...)
//   (c) render targets: every FRAME the game draws to, its size (scissor) and format; display buffers marked
//   (d) FBMASK, ZMSK, alpha test, destination alpha test, depth test, fog, PABE, FBA, COLCLAMP=0 (wrap), dither
//   (e) palette (CLUT) loads, and the ones loaded from what was drawn
//   (f) transfers: GS->GS copies, GS->EE readbacks, EE->GS uploads over something drawn
// Included at the end of gs_frontend.cpp (no new file for CMake or tools/recomp/vu1bench to know about).
#include <array>
#include <functional>
#include <map>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

std::atomic<bool> g_ps2xGsTricks{[]
                                 {
                                     const char *e = std::getenv("PS2X_GS_TRICKS");
                                     return e && e[0] && e[0] != '0';
                                 }()};
std::string g_ps2xGsTricksPath = "gs_tricks.txt";                       // set by ps2_runtime.cpp: logs\gs_tricks.txt
const char *(*g_ps2xGsTricksName)(uint32_t addr, uint32_t *offset) = nullptr; // ps2xGuestNameFor (0128), when linked
thread_local std::array<uint32_t, 6> t_ps2xGsIssuer{};                  // the game's call chain of the work running here

namespace
{
    using Chain = std::array<uint32_t, 6>;
    struct ChainHash
    {
        size_t operator()(const Chain &c) const
        {
            size_t h = 1469598103934665603ull;
            for (uint32_t v : c)
                h = (h ^ v) * 1099511628211ull;
            return h;
        }
    };

    constexpr Chain kOtherChains = {0xFFFFFFFFu, 0u, 0u, 0u, 0u, 0u}; // past the 12 kept per case

    struct Case
    {
        uint64_t total = 0, frameCount = 0, framesSeen = 0, maxPerFrame = 0, extra = 0;
        int32_t bx0 = 1 << 30, by0 = 1 << 30, bx1 = -1, by1 = -1; // (c): the area drawn, over the whole run
        std::unordered_map<Chain, uint64_t, ChainHash> issuers; // at most 12; the rest under a zero chain
        void add(const Chain &who, uint64_t n = 1)
        {
            total += n;
            frameCount += n;
            auto it = issuers.find(who);
            if (it != issuers.end())
                it->second += n;
            else if (issuers.size() < 12)
                issuers.emplace(who, n);
            else
                issuers[kOtherChains] += n;
        }
    };

    struct Target // a FRAME or Z buffer drawn lately, and the area drawn in it (not the scissor: some draws have a
    {             // 512x2048 one)
        uint32_t page0 = 0, pages = 0; // the pages of the area drawn, as one interval [page0, page0 + pages)
        uint32_t fbp = 0, fbw = 0;
        int32_t x0 = 1 << 30, y0 = 1 << 30, x1 = -1, y1 = -1;
        uint8_t psm = 0;
        bool z = false;
        uint64_t frame = 0;
    };

    // pixels per GS page (8 KB) for a format, and how many bits a pixel has
    void pageDims(uint8_t psm, uint32_t &pw, uint32_t &ph, uint32_t &bits)
    {
        switch (psm)
        {
        case GS_PSM_CT16: case GS_PSM_CT16S: case GS_PSM_Z16: case GS_PSM_Z16S:
            pw = 64; ph = 64; bits = 16; return;
        case GS_PSM_T8:
            pw = 128; ph = 64; bits = 8; return;
        case GS_PSM_T4:
            pw = 128; ph = 128; bits = 4; return;
        default: // 32-bit layouts, T8H/T4HL/T4HH (in the upper bits of 32-bit pixels)
            pw = 64; ph = 32; bits = 32; return;
        }
    }

    // the pages a w x h rectangle at block bp with buffer width bw (in 64 pixels) covers, as one interval
    void pageSpan(uint32_t bp, uint32_t bw, uint8_t psm, uint32_t w, uint32_t h, uint32_t &page0, uint32_t &pages)
    {
        uint32_t pw, ph, bits;
        pageDims(psm, pw, ph, bits);
        const uint32_t stride = std::max<uint32_t>(1u, (bw * 64u + pw - 1u) / pw);
        const uint32_t cols = std::max<uint32_t>(1u, (w + pw - 1u) / pw), rows = std::max<uint32_t>(1u, (h + ph - 1u) / ph);
        page0 = bp / 32u;
        pages = (rows - 1u) * stride + cols;
    }

    // the same for the rectangle x0..x1, y0..y1 (inclusive) of a buffer
    void pageSpanRect(uint32_t bp, uint32_t bw, uint8_t psm, int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint32_t &page0, uint32_t &pages)
    {
        uint32_t pw, ph, bits;
        pageDims(psm, pw, ph, bits);
        const uint32_t stride = std::max<uint32_t>(1u, (bw * 64u + pw - 1u) / pw);
        const uint32_t first = bp / 32u + static_cast<uint32_t>(y0) / ph * stride + static_cast<uint32_t>(x0) / pw;
        const uint32_t last = bp / 32u + static_cast<uint32_t>(y1) / ph * stride + static_cast<uint32_t>(x1) / pw;
        page0 = first;
        pages = last >= first ? last - first + 1u : 0u;
    }

    const char *psmName(uint8_t psm)
    {
        switch (psm)
        {
        case GS_PSM_CT32: return "CT32"; case GS_PSM_CT24: return "CT24"; case GS_PSM_CT16: return "CT16";
        case GS_PSM_CT16S: return "CT16S"; case GS_PSM_T8: return "T8"; case GS_PSM_T4: return "T4";
        case GS_PSM_T8H: return "T8H"; case GS_PSM_T4HL: return "T4HL"; case GS_PSM_T4HH: return "T4HH";
        case GS_PSM_Z32: return "Z32"; case GS_PSM_Z24: return "Z24"; case GS_PSM_Z16: return "Z16";
        case GS_PSM_Z16S: return "Z16S"; default: return "psm?";
        }
    }

    // (a) result = (A - B) * C / 128 + D, A/B/D in {Cs, Cd, 0}, C in {As, Ad, FIX}. Exactly fixed-function when the
    // coefficients of Cs and Cd are each one of 0, 1, C, 1-C (GL's factors), or both negated by one subtract.
    std::string blendText(uint64_t alpha, bool colclamp, bool &fixedFunction)
    {
        const int a = static_cast<int>(alpha & 3u), b = static_cast<int>((alpha >> 2) & 3u), c = static_cast<int>((alpha >> 4) & 3u),
                  d = static_cast<int>((alpha >> 6) & 3u);
        const uint32_t fix = static_cast<uint32_t>((alpha >> 32) & 0xFFu);
        static const char *ab[] = {"Cs", "Cd", "0", "?"};
        static const char *cc[] = {"As", "Ad", "FIX", "?"};
        // coefficient = k0 + k1 * C, per source (0 = Cs, 1 = Cd)
        int k0[2] = {0, 0}, k1[2] = {0, 0};
        if (a < 2) k1[a] += 1;
        if (b < 2) k1[b] -= 1;
        if (d < 2) k0[d] += 1;
        auto fits = [](int c0, int c1) { return (c0 == 0 && (c1 == 0 || c1 == 1)) || (c0 == 1 && (c1 == 0 || c1 == -1)); };
        bool ok = (fits(k0[0], k1[0]) && fits(k0[1], k1[1])) ||           // add
                  (fits(-k0[0], -k1[0]) && fits(k0[1], k1[1])) ||         // reverse subtract (Cd - Cs)
                  (fits(k0[0], k1[0]) && fits(-k0[1], -k1[1]));           // subtract (Cs - Cd)
        std::string note;
        if (a == b)
            ok = true;
        if (c == 1 && (k1[0] != 0 || k1[1] != 0) && a != b)
            note = ", needs the frame's alpha as 0-128 (Ad: 0x80 = 1.0)";
        if (c == 0 && (k1[0] != 0 || k1[1] != 0) && a != b)
            note += ", As > 0x80 would be > 1.0";
        if (!colclamp)
            note += ", COLCLAMP=0: wraps instead of clamping (not fixed-function)", ok = false;
        fixedFunction = ok;
        char buf[200];
        std::snprintf(buf, sizeof buf, "(%s - %s) * %s + %s", ab[a], ab[b], cc[c], ab[d]);
        std::string s = buf;
        if (c == 2)
        {
            std::snprintf(buf, sizeof buf, " [FIX=0x%02X]", fix);
            s += buf;
        }
        return s + (ok ? "  -> fixed-function OK" : "  -> needs a shader / reading the frame") + note;
    }

    struct Sig // the state a draw is sorted by; compared bytewise to skip the sorting while it stays the same
    {
        uint32_t fbp, fbw, fbmsk, zbp, tbp0, cbp, sx1, sy1;
        uint64_t alpha, test, fba, colclamp, dthe, tex1;
        uint8_t fpsm, zpsm, zmask, tpsm, tbw, tw, th, tcc, tfx, abe, tme, fge, aa1, pabe, type, cpsm;
        Chain who;
    };

    struct State
    {
        std::mutex mutex;
        std::map<std::string, Case> blend, readback, targets, features, cluts, transfers;
        std::vector<Target> recent; // targets drawn lately
        std::vector<uint32_t> displayed; // FRAME pages ever shown
        uint64_t frame = 0, prims = 0, lastTick = ~0ull;
        Sig last{};
        bool haveLast = false;
        std::vector<Case *> lastCases;
        Case *lastBlend = nullptr, *lastTargetCase = nullptr;
        int curTarget = -1, curZ = -1; // indexes into recent for the draws of the last state
        std::chrono::steady_clock::time_point lastWrite = std::chrono::steady_clock::now();
        bool atexitSet = false;
    };
    State &tricks()
    {
        static State *s = new State(); // never destroyed: written from atexit
        return *s;
    }

    // the target a state draws to (its index in recent); an area drawn more than 2 frames ago is forgotten
    int noteTarget(State &s, uint32_t fbp, uint32_t fbw, uint8_t psm, bool z)
    {
        for (size_t i = 0; i < s.recent.size(); ++i)
        {
            Target &o = s.recent[i];
            if (o.fbp == fbp && o.psm == psm && o.z == z)
            {
                if (s.frame - o.frame > 2u || o.fbw != fbw)
                    o = Target{};
                o.fbp = fbp; o.fbw = fbw; o.psm = psm; o.z = z; o.frame = s.frame;
                return static_cast<int>(i);
            }
        }
        Target t;
        t.fbp = fbp; t.fbw = fbw; t.psm = psm; t.z = z; t.frame = s.frame;
        s.recent.push_back(t);
        return static_cast<int>(s.recent.size() - 1u);
    }

    void growTarget(Target &t, int32_t x0, int32_t y0, int32_t x1, int32_t y1)
    {
        if (x0 >= t.x0 && y0 >= t.y0 && x1 <= t.x1 && y1 <= t.y1)
            return;
        t.x0 = std::min(t.x0, x0); t.y0 = std::min(t.y0, y0); t.x1 = std::max(t.x1, x1); t.y1 = std::max(t.y1, y1);
        pageSpanRect(t.fbp * 32u, t.fbw, t.psm, t.x0, t.y0, t.x1, t.y1, t.page0, t.pages);
    }

    const Target *overlapTarget(State &s, uint32_t page0, uint32_t pages, uint64_t maxAge, const Target *skip = nullptr)
    {
        const Target *best = nullptr;
        for (const Target &t : s.recent)
            if (&t != skip && t.pages && s.frame - t.frame <= maxAge && page0 < t.page0 + t.pages && t.page0 < page0 + pages)
                if (!best || t.frame > best->frame)
                    best = &t;
        return best;
    }

    // forget targets an upload has written over (their pages hold a texture now)
    void dropOverlapping(State &s, uint32_t page0, uint32_t pages)
    {
        s.haveLast = false; // (indexes into recent change)
        s.recent.erase(std::remove_if(s.recent.begin(), s.recent.end(), [&](const Target &t)
                                      { return page0 <= t.page0 && t.page0 + t.pages <= page0 + pages; }),
                       s.recent.end());
    }

    std::string targetText(const Target &t)
    {
        char buf[160];
        std::snprintf(buf, sizeof buf, "%s 0x%X (block 0x%X, fbw %u) %s, drawn area %d,%d-%d,%d", t.z ? "Z" : "FRAME", t.fbp, t.fbp * 32u,
                      t.fbw, psmName(t.psm), t.x0, t.y0, t.x1, t.y1);
        return buf;
    }

    std::string chainText(const Chain &c)
    {
        if (c == Chain{})
            return "(no game call chain: work the graphics side started itself, or before the inventory was on)";
        if (c == kOtherChains)
            return "(other call chains)";
        std::string s;
        for (uint32_t a : c)
        {
            if (!a)
                break;
            char buf[200];
            uint32_t off = 0;
            const char *n = g_ps2xGsTricksName ? g_ps2xGsTricksName(a, &off) : nullptr;
            if (n)
                std::snprintf(buf, sizeof buf, "%s0x%x %s+0x%x", s.empty() ? "" : " <- ", a, n, off);
            else
                std::snprintf(buf, sizeof buf, "%s0x%x", s.empty() ? "" : " <- ", a);
            s += buf;
        }
        return s;
    }

    void endFrame(State &s)
    {
        for (auto *m : {&s.blend, &s.readback, &s.targets, &s.features, &s.cluts, &s.transfers})
            for (auto &kv : *m)
            {
                Case &c = kv.second;
                if (c.frameCount)
                {
                    ++c.framesSeen;
                    c.maxPerFrame = std::max(c.maxPerFrame, c.frameCount);
                    c.frameCount = 0;
                }
            }
        ++s.frame;
        s.haveLast = false; // the first draw of a frame is sorted again: its targets get this frame's number
        s.recent.erase(std::remove_if(s.recent.begin(), s.recent.end(), [&](const Target &t) { return s.frame - t.frame > 8u; }),
                       s.recent.end());
    }

    void writeSummary(State &s, const char *why)
    {
        std::FILE *f = std::fopen(g_ps2xGsTricksPath.c_str(), "w");
        if (!f)
            return;
        std::fprintf(f, "GS tricks the game used (sho patch 0129), written %s: %llu frames, %llu primitives.\n"
                        "Per case: total, frames it showed up in, average per such frame, most in one frame; then the game\n"
                        "call chains that sent it (return addresses from the EE stack when the graphics DMA was kicked,\n"
                        "innermost first, named from sho_names_us.csv: a hint, not proof).\n",
                     why, static_cast<unsigned long long>(s.frame), static_cast<unsigned long long>(s.prims));
        auto section = [&](const char *title, std::map<std::string, Case> &m, const char *extraName)
        {
            std::vector<std::pair<const std::string *, const Case *>> v;
            for (auto &kv : m)
                v.emplace_back(&kv.first, &kv.second);
            std::sort(v.begin(), v.end(), [](const auto &a, const auto &b) { return a.second->total > b.second->total; });
            std::fprintf(f, "\n==== %s (%zu cases)\n", title, v.size());
            for (const auto &entry : v)
            {
                const Case *c = entry.second;
                const uint64_t frames = c->framesSeen + (c->frameCount ? 1u : 0u);
                std::fprintf(f, "%10llu  %6llu frames  %8.1f/frame  max %7llu  %s",
                             static_cast<unsigned long long>(c->total), static_cast<unsigned long long>(frames),
                             frames ? static_cast<double>(c->total) / static_cast<double>(frames) : 0.0,
                             static_cast<unsigned long long>(std::max(c->maxPerFrame, c->frameCount)), entry.first->c_str());
                if (c->bx1 >= 0)
                    std::fprintf(f, "  [drawn area %d,%d-%d,%d: %dx%d]", c->bx0, c->by0, c->bx1, c->by1, c->bx1 - c->bx0 + 1, c->by1 - c->by0 + 1);
                if (extraName && c->extra)
                    std::fprintf(f, "  [%s: %llu]", extraName, static_cast<unsigned long long>(c->extra));
                std::fprintf(f, "\n");
                std::vector<std::pair<Chain, uint64_t>> who(c->issuers.begin(), c->issuers.end());
                std::sort(who.begin(), who.end(), [](auto &a, auto &b) { return a.second > b.second; });
                for (size_t i = 0; i < who.size() && i < 4; ++i)
                    std::fprintf(f, "              %5.1f%%  %s\n", 100.0 * static_cast<double>(who[i].second) / static_cast<double>(c->total),
                                 chainText(who[i].first).c_str());
            }
        };
        section("(a) alpha blending (primitives with ABE)", s.blend, "vertex alpha > 0x80 with C=As");
        section("(b) frame / Z buffer read back as a texture (primitives)", s.readback, nullptr);
        {
            std::string shown;
            for (uint32_t p : s.displayed)
            {
                char b[16];
                std::snprintf(b, sizeof b, " 0x%X", p);
                shown += b;
            }
            std::fprintf(f, "\n(display buffers seen, FBP:%s)", shown.empty() ? " none" : shown.c_str());
        }
        section("(c) render targets (primitives drawn to each FRAME)", s.targets, nullptr);
        section("(d) GS features in use (primitives)", s.features, nullptr);
        section("(e) palette (CLUT) loads", s.cluts, nullptr);
        section("(f) transfers", s.transfers, nullptr);
        std::fclose(f);
    }

    void maybeWrite(State &s)
    {
        const auto now = std::chrono::steady_clock::now();
        if (now - s.lastWrite >= std::chrono::seconds(30))
        {
            s.lastWrite = now;
            writeSummary(s, "every 30 s");
        }
    }

    void ensureAtexit(State &s)
    {
        if (s.atexitSet)
            return;
        s.atexitSet = true;
        std::atexit([]
                    {
                        State &st = tricks();
                        std::lock_guard<std::mutex> lock(st.mutex);
                        writeSummary(st, "at exit");
                    });
    }

    // sorts a draw whose state changed into s.lastCases (the cases it counts in)
    void classify(State &s, const GSPrimitiveBatch &b)
    {
        const GSDrawState &st = b.state;
        const GSContext &ctx = st.context;
        s.lastCases.clear();
        s.lastBlend = nullptr;
        char buf[400];
        const bool display = std::find(s.displayed.begin(), s.displayed.end(), ctx.frame.fbp) != s.displayed.end();
        const bool zWrite = !ctx.zbuf.zmask && (ctx.test >> 16 & 1u);
        // (c)
        std::snprintf(buf, sizeof buf, "FRAME 0x%X (block 0x%X) fbw %u %s%s%s", ctx.frame.fbp, ctx.frame.fbp * 32u, ctx.frame.fbw,
                      psmName(ctx.frame.psm), ctx.frame.fbmsk == 0xFFFFFFFFu ? " (FBMASK all: only Z written)" : "",
                      display ? "  [a display buffer]" : "");
        s.lastTargetCase = &s.targets[buf];
        s.lastCases.push_back(s.lastTargetCase);
        // a frame drawn into Z's place, or a Z buffer format as FRAME
        if (ctx.frame.psm >= GS_PSM_Z32 || (zWrite && ctx.zbuf.zbp == ctx.frame.fbp))
        {
            std::snprintf(buf, sizeof buf, "drawing with FRAME on the Z buffer's pages: FRAME 0x%X %s, ZBUF 0x%X %s", ctx.frame.fbp,
                          psmName(ctx.frame.psm), ctx.zbuf.zbp, psmName(ctx.zbuf.psm));
            s.lastCases.push_back(&s.features[buf]);
        }
        // (b): the texture's pages against targets drawn in the last 2 frames
        s.curTarget = ctx.frame.fbmsk == 0xFFFFFFFFu ? -1 : noteTarget(s, ctx.frame.fbp, ctx.frame.fbw, ctx.frame.psm, false);
        s.curZ = zWrite ? noteTarget(s, ctx.zbuf.zbp, ctx.frame.fbw, ctx.zbuf.psm, true) : -1; // (psm already 0x30 | ZBUF.PSM)
        if (st.prim.tme)
        {
            uint32_t p0, pn;
            pageSpan(ctx.tex0.tbp0, ctx.tex0.tbw, ctx.tex0.psm, 1u << std::min<uint32_t>(ctx.tex0.tw, 10u),
                     1u << std::min<uint32_t>(ctx.tex0.th, 10u), p0, pn);
            if (const Target *t = overlapTarget(s, p0, pn, 2u))
            {
                const bool self = t->fbp == ctx.frame.fbp && !t->z;
                std::snprintf(buf, sizeof buf, "texture %s at block 0x%X (tbw %u, %ux%u) reads %s, drawn %s%s%s", psmName(ctx.tex0.psm),
                              ctx.tex0.tbp0, ctx.tex0.tbw, 1u << ctx.tex0.tw, 1u << ctx.tex0.th, targetText(*t).c_str(),
                              t->frame == s.frame ? "this frame" : "in an earlier frame",
                              t->psm != ctx.tex0.psm ? ", format reinterpreted" : "",
                              self ? ", the target being drawn to (feedback)" : "");
                s.lastCases.push_back(&s.readback[buf]);
            }
        }
        // (a)
        if (st.prim.abe || st.prim.aa1)
        {
            bool ff = false;
            const std::string eq = blendText(ctx.alpha, (st.colclamp & 1u) != 0u, ff);
            std::snprintf(buf, sizeof buf, "%s%s", eq.c_str(), st.pabe ? " (PABE on)" : "");
            Case &c = s.blend[buf];
            s.lastCases.push_back(&c);
            if (((ctx.alpha >> 4) & 3u) == 0u)
                s.lastBlend = &c;
        }
        // (d)
        std::string feat;
        auto add = [&](const char *t)
        {
            feat += feat.empty() ? "" : ", ";
            feat += t;
        };
        if (ctx.frame.fbmsk)
        {
            std::snprintf(buf, sizeof buf, "FBMASK 0x%08X", ctx.frame.fbmsk);
            add(buf);
        }
        if (ctx.test & 1u)
        {
            static const char *atst[] = {"NEVER", "ALWAYS", "LESS", "LEQUAL", "EQUAL", "GEQUAL", "GREATER", "NOTEQUAL"};
            static const char *afail[] = {"KEEP", "FB_ONLY", "ZB_ONLY", "RGB_ONLY"};
            std::snprintf(buf, sizeof buf, "alpha test %s 0x%02X fail=%s", atst[(ctx.test >> 1) & 7u],
                          static_cast<unsigned>((ctx.test >> 4) & 0xFFu), afail[(ctx.test >> 12) & 3u]);
            add(buf);
        }
        if (ctx.test >> 14 & 1u)
            add((ctx.test >> 15 & 1u) ? "destination alpha test (pass where alpha bit = 1)" : "destination alpha test (pass where alpha bit = 0)");
        if (ctx.test >> 16 & 1u)
        {
            static const char *zt[] = {"NEVER", "ALWAYS", "GEQUAL", "GREATER"};
            std::snprintf(buf, sizeof buf, "Z test %s%s", zt[(ctx.test >> 17) & 3u], ctx.zbuf.zmask ? " (ZMSK: no Z write)" : "");
            add(buf);
        }
        else if (!ctx.zbuf.zmask)
            add("ZTE=0 with Z writes on");
        if (st.prim.fge)
            add("fog");
        if (st.pabe)
            add("PABE");
        if (ctx.fba & 1u)
            add("FBA (alpha bit forced on)");
        if (!(st.colclamp & 1u))
            add("COLCLAMP=0 (colors wrap)");
        if (st.dthe & 1u)
            add("dither");
        if (st.prim.aa1)
            add("AA1");
        if (!feat.empty())
            s.lastCases.push_back(&s.features[feat]);
    }
}

// a primitive about to be drawn (GS::kick)
void ps2xGsTricksDraw(const GSPrimitiveBatch &b)
{
    State &s = tricks();
    std::lock_guard<std::mutex> lock(s.mutex);
    ensureAtexit(s);
    ++s.prims;
    const GSDrawState &st = b.state;
    const GSContext &ctx = st.context;
    Sig sig;
    std::memset(&sig, 0, sizeof sig);
    sig.fbp = ctx.frame.fbp; sig.fbw = ctx.frame.fbw; sig.fbmsk = ctx.frame.fbmsk; sig.fpsm = ctx.frame.psm;
    sig.zbp = ctx.zbuf.zbp; sig.zpsm = ctx.zbuf.psm; sig.zmask = ctx.zbuf.zmask;
    sig.sx1 = ctx.scissor.x1; sig.sy1 = ctx.scissor.y1;
    sig.alpha = ctx.alpha; sig.test = ctx.test; sig.fba = ctx.fba; sig.colclamp = st.colclamp; sig.dthe = st.dthe;
    sig.abe = st.prim.abe; sig.tme = st.prim.tme; sig.fge = st.prim.fge; sig.aa1 = st.prim.aa1; sig.pabe = st.pabe;
    if (st.prim.tme)
    {
        sig.tbp0 = ctx.tex0.tbp0; sig.tbw = ctx.tex0.tbw; sig.tpsm = ctx.tex0.psm; sig.tw = ctx.tex0.tw; sig.th = ctx.tex0.th;
        sig.tcc = ctx.tex0.tcc; sig.tfx = ctx.tex0.tfx; sig.tex1 = ctx.tex1;
    }
    sig.who = t_ps2xGsIssuer;
    if (!s.haveLast || std::memcmp(&sig, &s.last, sizeof sig) != 0)
    {
        classify(s, b);
        std::memcpy(&s.last, &sig, sizeof sig); // (bytewise, with the padding memset cleared)
        s.haveLast = true;
    }
    for (Case *c : s.lastCases)
        c->add(sig.who);
    // the area this primitive covers (pixels, the scissor's at most): what the targets hold now
    {
        const float ox = static_cast<float>(ctx.xyoffset.ofx) / 16.0f, oy = static_cast<float>(ctx.xyoffset.ofy) / 16.0f;
        float fx0 = 1e30f, fy0 = 1e30f, fx1 = -1e30f, fy1 = -1e30f;
        for (int i = 0; i < b.vertexCount; ++i)
        {
            const GSVertex &v = b.vertices[static_cast<size_t>(i)];
            fx0 = std::min(fx0, v.x - ox); fy0 = std::min(fy0, v.y - oy);
            fx1 = std::max(fx1, v.x - ox); fy1 = std::max(fy1, v.y - oy);
        }
        const int32_t x0 = std::max<int32_t>(static_cast<int32_t>(std::floor(fx0)), ctx.scissor.x0);
        const int32_t y0 = std::max<int32_t>(static_cast<int32_t>(std::floor(fy0)), ctx.scissor.y0);
        // (the right and bottom edges aren't drawn: a sprite to x = 512 covers pixels up to 511)
        const int32_t x1 = std::min<int32_t>(std::max<int32_t>(static_cast<int32_t>(std::ceil(fx1)) - 1, x0), ctx.scissor.x1);
        const int32_t y1 = std::min<int32_t>(std::max<int32_t>(static_cast<int32_t>(std::ceil(fy1)) - 1, y0), ctx.scissor.y1);
        if (x0 <= x1 && y0 <= y1 && b.vertexCount)
        {
            if (s.curTarget >= 0)
                growTarget(s.recent[static_cast<size_t>(s.curTarget)], x0, y0, x1, y1);
            if (s.curZ >= 0)
                growTarget(s.recent[static_cast<size_t>(s.curZ)], x0, y0, x1, y1);
            if (Case *c = s.lastTargetCase)
            {
                c->bx0 = std::min(c->bx0, x0); c->by0 = std::min(c->by0, y0);
                c->bx1 = std::max(c->bx1, x1); c->by1 = std::max(c->by1, y1);
            }
        }
    }
    if (s.lastBlend && !st.prim.tme)
        for (int i = 0; i < b.vertexCount; ++i)
            if (b.vertices[static_cast<size_t>(i)].a > 0x80u)
            {
                ++s.lastBlend->extra;
                break;
            }
}

// TEX0/TEX2 written (GS::LoadClut is called for each): a palette load when CLD says so
void ps2xGsTricksClut(const GSTex0Reg &t, const GSTexClutReg &clut)
{
    if (t.cld == 0u || (t.psm != GS_PSM_T8 && t.psm != GS_PSM_T4 && t.psm != GS_PSM_T8H && t.psm != GS_PSM_T4HL && t.psm != GS_PSM_T4HH))
        return;
    State &s = tricks();
    std::lock_guard<std::mutex> lock(s.mutex);
    ensureAtexit(s);
    char buf[400];
    uint32_t p0, pn;
    const bool csm2 = t.csm != 0u;
    pageSpan(t.cbp, csm2 ? clut.cbw : 1u, t.cpsm, csm2 ? 256u : 16u, csm2 ? 1u : 16u, p0, pn);
    const Target *src = overlapTarget(s, p0, pn, 2u);
    std::snprintf(buf, sizeof buf, "CLUT %s for %s, CSM%u, CLD %u%s%s", psmName(t.cpsm), psmName(t.psm), csm2 ? 2u : 1u, t.cld,
                  src ? ", loaded from what was drawn: " : "", src ? targetText(*src).c_str() : "");
    s.cluts[buf].add(t_ps2xGsIssuer);
}

// TRXDIR written: 0 EE->GS upload, 1 GS->EE readback, 2 GS->GS copy
void ps2xGsTricksTransfer(const GSTransferCommand &c)
{
    State &s = tricks();
    std::lock_guard<std::mutex> lock(s.mutex);
    ensureAtexit(s);
    const GSBitBltBuf &bb = c.bitbltbuf;
    char buf[400];
    uint32_t sp0, spn, dp0, dpn;
    const int32_t rw = std::max<int32_t>(1, c.trxreg.rrw), rh = std::max<int32_t>(1, c.trxreg.rrh);
    pageSpanRect(bb.sbp, bb.sbw, bb.spsm, c.trxpos.ssax, c.trxpos.ssay, c.trxpos.ssax + rw - 1, c.trxpos.ssay + rh - 1, sp0, spn);
    pageSpanRect(bb.dbp, bb.dbw, bb.dpsm, c.trxpos.dsax, c.trxpos.dsay, c.trxpos.dsax + rw - 1, c.trxpos.dsay + rh - 1, dp0, dpn);
    if (c.direction == 0u)
    {
        const Target *t = overlapTarget(s, dp0, dpn, 2u);
        if (!t)
        {
            dropOverlapping(s, dp0, dpn);
            return; // a plain texture upload
        }
        std::snprintf(buf, sizeof buf, "EE->GS upload %s %ux%u to block 0x%X over %s", psmName(bb.dpsm), c.trxreg.rrw, c.trxreg.rrh,
                      bb.dbp, targetText(*t).c_str());
        s.transfers[buf].add(t_ps2xGsIssuer);
        dropOverlapping(s, dp0, dpn);
        return;
    }
    const Target *t = overlapTarget(s, sp0, spn, 2u);
    if (c.direction == 1u)
        std::snprintf(buf, sizeof buf, "GS->EE readback %s %ux%u from block 0x%X%s%s", psmName(bb.spsm), c.trxreg.rrw, c.trxreg.rrh, bb.sbp,
                      t ? " of " : "", t ? targetText(*t).c_str() : "");
    else if (c.direction == 2u)
        std::snprintf(buf, sizeof buf, "GS->GS copy %s -> %s %ux%u, block 0x%X -> 0x%X%s%s", psmName(bb.spsm), psmName(bb.dpsm), c.trxreg.rrw,
                      c.trxreg.rrh, bb.sbp, bb.dbp, t ? ", from " : "", t ? targetText(*t).c_str() : "");
    else
        return;
    s.transfers[buf].add(t_ps2xGsIssuer);
}

// a frame was shown (GS::latchHostPresentationFrame): at a new vsync the per-frame counts move on (a game drawing
// into the buffer on screen gets more than one latch per vsync); every 30 s the summary is written
void ps2xGsTricksFrame(uint32_t displayFbp, uint64_t vsyncTick)
{
    State &s = tricks();
    std::lock_guard<std::mutex> lock(s.mutex);
    ensureAtexit(s);
    if (vsyncTick == s.lastTick)
        return;
    s.lastTick = vsyncTick;
    if (std::find(s.displayed.begin(), s.displayed.end(), displayFbp) == s.displayed.end() && s.displayed.size() < 8)
    {
        s.displayed.push_back(displayFbp);
        s.haveLast = false; // the target texts mark display buffers
    }
    endFrame(s);
    maybeWrite(s);
}

// F10 (ps2_runtime.cpp): write it now
void ps2xGsTricksWrite(const char *why)
{
    State &s = tricks();
    std::lock_guard<std::mutex> lock(s.mutex);
    writeSummary(s, why);
    std::fprintf(stderr, "[gs-tricks] %s written (%llu frames)\n", g_ps2xGsTricksPath.c_str(), static_cast<unsigned long long>(s.frame));
}
