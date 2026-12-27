// sho patch 0302 (in sho-decomp-clean: decomp/runtime/, hooked in by base patch 0002): hand-written (decompiled) game functions in place of the recompiled ones, a checker that runs
// both on the same state and compares, a per-function profile of where the game code spends its time, and the
// decomp progress count. How to write one: include/ps2x_decomp.h and src/decomp/README.md.
#include "ps2x_decomp.h"
#include "runtime/ps2_memory.h"
#include "runtime/ee_scheduler.h" // base patch 0003: EeScheduler::waitInPlace

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <type_traits>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>
// port 6406: the test tools below need debug\sho_debug.dll. PS2X_DEBUG_TOOLS (1 or 0) is passed to this file only by
// port 6400's CMake (core/CMakeLists.txt), so a header left over in the runtime tree can't switch this on.
#if defined(PS2X_DEBUG_TOOLS)
#include "ps2x_debug_tools.h"
#else // a runtime without port 6400: the tools work as before
static inline bool ps2xDebugTools() { return true; }
static inline const char *ps2xDebugEnv(const char *name) { return std::getenv(name); }
#endif

// sho-decomp-clean: this file lives in the clean project's decomp/runtime/ and is built into the exe (base patch
// 0002-decomp-hook adds it); stock PS2Recomp has none of the old project's helpers, so the few it needs are here.
// port 6614: raylib is gone (6613); the same call from our window layer (core/src/lib/platform/ps2x_app.h, which
// is not on this file's include path): the exe's folder, ends with a separator, as raylib's did
namespace ps2x::app { const char *GetApplicationDirectory(); }
using ps2x::app::GetApplicationDirectory;
static std::string ps2xUserDir()
{
    const char *d = GetApplicationDirectory();
    return d ? std::string(d) : std::string();
}
extern thread_local int g_ps2xNoYield;                         // EeScheduler.cpp (0002): > 0 = checkpoints never due
namespace
{
    // base patch 0003: held for as long as it should be on, so a guest thread switch that unwinds through here
    // (EeDispatcherTransfer) can't leave checkpoints switched off for good
    struct NoYieldScope
    {
        NoYieldScope() { ++g_ps2xNoYield; }
        ~NoYieldScope() { --g_ps2xNoYield; }
        NoYieldScope(const NoYieldScope &) = delete;
        NoYieldScope &operator=(const NoYieldScope &) = delete;
    };
}
extern uint64_t g_ps2xDispatchCount;                           // ps2_runtime.cpp (0002): lookupFunction calls
extern void (*g_ps2xDecompInstallHook)();                      // ps2_runtime.cpp (0002): called by PS2Runtime::run
extern std::atomic<const uint32_t *> g_ps2xSamplePc;           // ps2_runtime.cpp (0002): &pc of the main EE context
static std::atomic<int> g_ps2xActivity{0};                     // the old project told VU1/GS time apart (0110); not here
void ps2xDecompInstall();
static const bool s_hooked = (g_ps2xDecompInstallHook = &ps2xDecompInstall, true);

namespace
{
    std::vector<ps2x_decomp::Entry *> &entries()
    {
        static std::vector<ps2x_decomp::Entry *> s;
        return s;
    }
    std::vector<ps2x_decomp::Fn> &gates()
    {
        static std::vector<ps2x_decomp::Fn> s;
        return s;
    }

    struct Config
    {
        bool useAll = true;
        std::vector<std::string> use, off;
        int check = 8;
        bool checkAllRegs = false;
        bool profile = false;
    } g_cfg;

    std::string lower(std::string s)
    {
        for (char &c : s)
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return s;
    }
    std::string trim(const std::string &s)
    {
        size_t a = 0, b = s.size();
        while (a < b && std::isspace(static_cast<unsigned char>(s[a])))
            ++a;
        while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1])))
            --b;
        return s.substr(a, b - a);
    }
    std::vector<std::string> words(const std::string &s)
    {
        std::vector<std::string> out;
        std::string cur;
        for (char c : s)
        {
            if (c == ',' || std::isspace(static_cast<unsigned char>(c)))
            {
                if (!cur.empty())
                    out.push_back(lower(cur));
                cur.clear();
            }
            else
                cur.push_back(c);
        }
        if (!cur.empty())
            out.push_back(lower(cur));
        return out;
    }
    void setKey(const std::string &k, const std::string &v)
    {
        if (k == "use")
        {
            const std::vector<std::string> w = words(v);
            g_cfg.useAll = w.empty() || (w.size() == 1 && w[0] == "all");
            g_cfg.use = w.size() == 1 && (w[0] == "all" || w[0] == "none") ? std::vector<std::string>() : w;
            if (w.size() == 1 && w[0] == "none")
                g_cfg.useAll = false;
        }
        else if (k == "off")
            g_cfg.off = words(v);
        else if (k == "check")
            g_cfg.check = std::max(0, std::atoi(v.c_str()));
        else if (k == "check_regs")
            g_cfg.checkAllRegs = lower(trim(v)) == "all";
        else if (k == "profile")
            g_cfg.profile = std::atoi(v.c_str()) != 0;
    }
    void loadConfig()
    {
        std::ifstream in(ps2xUserDir() + "decomp.ini");
        for (std::string line; std::getline(in, line);)
        {
            const size_t hash = line.find('#');
            if (hash != std::string::npos)
                line.erase(hash);
            const size_t eq = line.find('=');
            if (eq == std::string::npos)
                continue;
            setKey(lower(trim(line.substr(0, eq))), trim(line.substr(eq + 1)));
        }
        static const char *kEnv[][2] = {{"PS2X_DECOMP", "use"}, {"PS2X_DECOMP_OFF", "off"}, {"PS2X_DECOMP_CHECK", "check"},
                                        {"PS2X_DECOMP_CHECK_REGS", "check_regs"}, {"PS2X_DECOMP_PROFILE", "profile"}};
        for (const auto &e : kEnv)
            if (const char *v = std::getenv(e[0]))
                setKey(e[1], v);
#ifdef PS2X_NO_RECOMPILED_5548
        // port 5548: built without the recompiled code (NORECOMP=1): every hand-written function is used and nothing is
        // checked against recompiled code, whatever decomp.ini / PS2X_DECOMP say (there is nothing to go back to)
        if (!g_cfg.useAll || !g_cfg.use.empty() || !g_cfg.off.empty() || g_cfg.check)
            std::fprintf(stderr, "[decomp] port 5548: no recompiled code in this build: decomp.ini / PS2X_DECOMP use, off and "
                                 "check are ignored (all hand-written)\n");
        g_cfg.useAll = true;
        g_cfg.use.clear();
        g_cfg.off.clear();
        g_cfg.check = 0;
#endif
    }
    bool listed(const std::vector<std::string> &list, const ps2x_decomp::Entry &e)
    {
        for (const std::string &w : list)
        {
            if (w == lower(e.name))
                return true;
            char *end = nullptr;
            const unsigned long a = std::strtoul(w.c_str(), &end, 16); // "1a2b30" or "0x1a2b30"
            if (end && *end == '\0' && a == e.addr)
                return true;
        }
        return false;
    }

    // --- the game's function list (tools/recomp/sho_functions.csv: Name,Start,End,Size) ---
    struct Func
    {
        uint32_t start, end;
        std::string name;
    };
    std::vector<Func> g_funcs; // sorted by start
    uint64_t g_codeBytes = 0;
    void loadFunctions()
    {
        std::vector<std::string> paths;
        if (const char *e = std::getenv("PS2X_FUNCTIONS"); e && *e)
            paths.emplace_back(e);
        const std::string dir = ps2xUserDir();
        paths.push_back(dir + "sho_functions.csv");
        paths.push_back(dir + "../../tools/sho_functions.csv");
        for (const std::string &path : paths)
        {
            std::ifstream in(path);
            if (!in)
                continue;
            std::string line;
            std::getline(in, line); // header
            while (std::getline(in, line))
            {
                std::stringstream ss(line);
                std::string name, s, e;
                if (!std::getline(ss, name, ',') || !std::getline(ss, s, ',') || !std::getline(ss, e, ','))
                    continue;
                const uint32_t start = static_cast<uint32_t>(std::strtoul(s.c_str(), nullptr, 0));
                const uint32_t end = static_cast<uint32_t>(std::strtoul(e.c_str(), nullptr, 0));
                if (end > start)
                    g_funcs.push_back({start, end, trim(name)});
            }
            if (!g_funcs.empty())
                break;
        }
        std::sort(g_funcs.begin(), g_funcs.end(), [](const Func &a, const Func &b) { return a.start < b.start; });
        for (const Func &f : g_funcs)
            g_codeBytes += f.end - f.start;
    }
    const Func *funcAt(uint32_t pc)
    {
        auto it = std::upper_bound(g_funcs.begin(), g_funcs.end(), pc, [](uint32_t a, const Func &f) { return a < f.start; });
        if (it == g_funcs.begin())
            return nullptr;
        --it;
        return pc < it->end ? &*it : nullptr;
    }
    uint32_t funcSize(uint32_t addr)
    {
        const Func *f = funcAt(addr);
        return f && f->start == addr ? f->end - f->start : 0u;
    }
    // the csv's name (the old project also looked in sho_names_us.csv, patch 0128: not ported yet)
    std::string nameOf(const Func &f) { return f.name; }

    bool tableSlot(uint32_t addr, uint32_t &slot)
    {
        if ((addr & 3u) || addr < g_gameFunctionTableBase || addr >= g_gameFunctionTableEnd)
            return false;
        slot = (addr - g_gameFunctionTableBase) >> 2;
        return slot < g_gameFunctionTableSlotCount;
    }

    // --- the checker ---
    thread_local bool t_inCheck = false;
    const char *kRegNames[32] = {"zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
                                 "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"};
    // what a caller can see after the call (sho patch 0303: v1 and f1 left out: the EE's gcc returns everything,
    // 64- and 128-bit values included, in v0 / f0, so v1 and f1 are scratch like t0-t9 and a hand-written function
    // needn't leave the recompiled one's leftovers there)
    bool abiReg(int n) { return n == 2 || (n >= 16 && n <= 23) || n >= 28; }

    struct Snapshot
    {
        std::unique_ptr<uint8_t[]> ram{new uint8_t[PS2_RAM_SIZE]};
        uint8_t spr[PS2_SCRATCHPAD_SIZE];
        std::unique_ptr<R5900Context> ctx{new R5900Context()};
        void take(const uint8_t *rdram, const R5900Context *c)
        {
            std::memcpy(ram.get(), rdram, PS2_RAM_SIZE);
            if (const uint8_t *s = ps2GetScratchpadHostPtr())
                std::memcpy(spr, s, sizeof spr);
            *ctx = *c;
        }
        void put(uint8_t *rdram, R5900Context *c) const
        {
            std::memcpy(rdram, ram.get(), PS2_RAM_SIZE);
            if (uint8_t *s = ps2GetScratchpadHostPtr())
                std::memcpy(s, spr, sizeof spr);
            *c = *ctx;
        }
    };

    // differing ranges of two buffers, 16-byte granules merged; `skip` = [lo, hi) not compared
    void diffRanges(const uint8_t *a, const uint8_t *b, uint32_t size, uint32_t base, uint32_t skipLo, uint32_t skipHi,
                    std::vector<std::pair<uint32_t, uint32_t>> &out, size_t &total)
    {
        for (uint32_t off = 0; off < size; off += 4096u)
        {
            const uint32_t n = std::min<uint32_t>(4096u, size - off);
            if (std::memcmp(a + off, b + off, n) == 0)
                continue;
            for (uint32_t g = off; g < off + n; g += 16u)
            {
                const uint32_t addr = base + g;
                if (addr >= skipLo && addr < skipHi)
                    continue;
                if (std::memcmp(a + g, b + g, std::min<uint32_t>(16u, size - g)) == 0)
                    continue;
                ++total;
                if (!out.empty() && out.back().second == addr)
                    out.back().second = addr + 16u;
                else if (out.size() < 8)
                    out.emplace_back(addr, addr + 16u);
            }
        }
    }

    void hexLine(const char *label, const uint8_t *p, uint32_t n)
    {
        std::fprintf(stderr, "[decomp]     %s", label);
        for (uint32_t i = 0; i < n; ++i)
            std::fprintf(stderr, "%s%02x", (i && !(i & 3)) ? " " : "", p[i]);
        std::fprintf(stderr, "\n");
    }

    // port 5550: the checker's two 32 MB copies of EE RAM are made at the first check and freed for good once no
    // function has checks left (they used to stay for the whole run). PS2X_5550_OFF=1 keeps them like before.
    std::unique_ptr<Snapshot> g_in5550, g_orig5550;
    bool off5550()
    {
        static const bool off = [] { const char *v = std::getenv("PS2X_5550_OFF"); return v && *v && *v != '0'; }();
        return off;
    }
    void freeSnapshots5550()
    {
        if (off5550() || !g_in5550)
            return;
        for (const ps2x_decomp::Entry *x : entries())
            if (x->checksLeft > 0)
                return;
        g_in5550.reset();
        g_orig5550.reset();
        std::fprintf(stderr, "[decomp] port 5550: no checks left, freed the checker's 64 MB of RAM copies\n");
    }

    void check(ps2x_decomp::Entry &e, uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        if (!g_in5550)
        {
            g_in5550.reset(new Snapshot()); // 2 x 32 MB, only while checks run
            g_orig5550.reset(new Snapshot());
        }
        Snapshot *const s_in = g_in5550.get(), *const s_orig = g_orig5550.get();
        t_inCheck = true;
        const uint32_t entrySp = ps2x_decomp::reg(ctx, 29), callerRa = ps2x_decomp::reg(ctx, 31);
        s_in->take(rdram, ctx);

        uint64_t before = g_ps2xDispatchCount;
        try
        {
            NoYieldScope noYield;
            e.orig(rdram, ctx, rt);
        }
        catch (const EeDispatcherTransfer &)
        {
            // 0003: the recompiled one waited or switched threads, so it ran for real and goes on as the game does
            std::fprintf(stderr, "[decomp] %s (0x%x): the recompiled one waited or switched threads, so it can't be"
                                 " checked (left as it ran; no more checks for it)\n",
                         e.name, e.addr);
            e.checksLeft = 0;
            t_inCheck = false;
            freeSnapshots5550(); // port 5550
            throw;
        }
        if (g_ps2xDispatchCount != before)
        {
            std::fprintf(stderr, "[decomp] %s (0x%x): the recompiled one called another function, so it can't be"
                                 " checked by running it twice (left as it ran; no more checks for it)\n",
                         e.name, e.addr);
            e.checksLeft = 0;
            t_inCheck = false;
            freeSnapshots5550(); // port 5550
            return;
        }
        s_orig->take(rdram, ctx);
        s_in->put(rdram, ctx);

        before = g_ps2xDispatchCount;
        {
            NoYieldScope noYield;
            e.fn(rdram, ctx, rt);
        }
        const bool decompCalled = g_ps2xDispatchCount != before;

        // registers
        const R5900Context &o = *s_orig->ctx;
        int regDiffs = 0;
        char regText[1024] = {};
        size_t used = 0;
        auto note = [&](const char *name, uint64_t a, uint64_t b)
        {
            ++regDiffs;
            if (used < sizeof regText - 64)
                used += static_cast<size_t>(std::snprintf(regText + used, sizeof regText - used, " %s %llx/%llx", name,
                                                          static_cast<unsigned long long>(a), static_cast<unsigned long long>(b)));
        };
        if (o.pc != ctx->pc)
            note("pc", o.pc, ctx->pc);
        for (int n = 1; n < 32; ++n)
        {
            if (!g_cfg.checkAllRegs && !abiReg(n))
                continue;
            if (n == 2 && (e.flags & ps2x_decomp::Void) && !g_cfg.checkAllRegs) // 0304: returns nothing
                continue;
            if (std::memcmp(&o.r[n], &ctx->r[n], g_cfg.checkAllRegs ? 16 : 8) != 0)
                note(kRegNames[n], ps2x_decomp::reg64(&o, n), ps2x_decomp::reg64(ctx, n));
        }
        for (int n = 0; n < 32; ++n)
        {
            if (!g_cfg.checkAllRegs && n > 0)
                break;
            if (std::memcmp(&o.f[n], &ctx->f[n], 4) != 0)
            {
                char fn[8];
                std::snprintf(fn, sizeof fn, "f%d", n);
                uint32_t a, b;
                std::memcpy(&a, &o.f[n], 4);
                std::memcpy(&b, &ctx->f[n], 4);
                note(fn, a, b);
            }
        }
        if (g_cfg.checkAllRegs && (o.hi != ctx->hi || o.lo != ctx->lo))
            note("hi/lo", o.hi ^ ctx->hi, o.lo ^ ctx->lo);

        // memory: the stack below sp at entry is the function's own dead frame (the recompiled one leaves its saved
        // registers and locals there; a hand-written one usually has none), so 64 KB under it isn't compared
        std::vector<std::pair<uint32_t, uint32_t>> ramDiffs, sprDiffs;
        size_t ramTotal = 0, sprTotal = 0;
        const uint32_t sp = entrySp & PS2_RAM_MASK;
        diffRanges(s_orig->ram.get(), rdram, PS2_RAM_SIZE, 0u, sp > 0x10000u ? sp - 0x10000u : 0u, sp, ramDiffs, ramTotal);
        if (const uint8_t *spr = ps2GetScratchpadHostPtr())
            diffRanges(s_orig->spr, spr, PS2_SCRATCHPAD_SIZE, PS2_SCRATCHPAD_BASE, 0u, 0u, sprDiffs, sprTotal);

        ++e.checksDone;
        --e.checksLeft;
        const bool same = regDiffs == 0 && ramTotal == 0 && sprTotal == 0;
        if (!same)
        {
            e.failed = true;
            e.on = false;
            e.checksLeft = 0;
            std::fprintf(stderr, "[decomp] MISMATCH %s (0x%x, %s) on check %d, called with a0-a3 %x %x %x %x, ra %x:"
                                 " back to the recompiled one\n",
                         e.name, e.addr, e.file, e.checksDone, ps2x_decomp::reg(s_in->ctx.get(), 4), ps2x_decomp::reg(s_in->ctx.get(), 5),
                         ps2x_decomp::reg(s_in->ctx.get(), 6), ps2x_decomp::reg(s_in->ctx.get(), 7), callerRa);
            if (regDiffs)
                std::fprintf(stderr, "[decomp]   registers (recompiled/hand-written):%s\n", regText);
            for (int k = 0; k < 2; ++k)
            {
                const auto &d = k ? sprDiffs : ramDiffs;
                const size_t total = k ? sprTotal : ramTotal;
                if (!total)
                    continue;
                std::fprintf(stderr, "[decomp]   %s: %zu x 16 bytes differ, first at:", k ? "scratchpad" : "EE RAM", total);
                for (const auto &r : d)
                    std::fprintf(stderr, " %x-%x", r.first, r.second);
                std::fprintf(stderr, "\n");
                const uint32_t a = d.front().first;
                const uint8_t *oa = k ? s_orig->spr + (a - PS2_SCRATCHPAD_BASE) : s_orig->ram.get() + a;
                const uint8_t *da = k ? ps2GetScratchpadHostPtr() + (a - PS2_SCRATCHPAD_BASE) : rdram + a;
                hexLine("recompiled  : ", oa, 16);
                hexLine("hand-written: ", da, 16);
            }
        }
        else if (decompCalled)
        {
            std::fprintf(stderr, "[decomp] %s (0x%x) is marked Leaf but the hand-written one calls something: not checked"
                                 " further (mark it ps2x_decomp::Calls)\n",
                         e.name, e.addr);
            e.checksLeft = 0;
        }
        else if (e.checksLeft == 0)
            std::fprintf(stderr, "[decomp] %s (0x%x): %d checks matched the recompiled one; it runs on its own now\n", e.name,
                         e.addr, e.checksDone);

        s_orig->put(rdram, ctx); // the game goes on from the recompiled one's result
        t_inCheck = false;
        if (e.checksLeft == 0)
            freeSnapshots5550(); // port 5550
    }

    // --- the profile ---
    void profileThread()
    {
        std::vector<uint32_t> counts(g_funcs.size(), 0u);
        uint64_t samples = 0, game = 0, unknown = 0;
        const auto start = std::chrono::steady_clock::now();
        auto last = start;
        const std::string path = ps2xUserDir() + "logs/decomp_profile.txt";
        for (;;)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            ++samples;
            if (g_ps2xActivity.load(std::memory_order_relaxed) == 0)
                if (const uint32_t *pc = g_ps2xSamplePc.load(std::memory_order_relaxed))
                {
                    ++game;
                    const Func *f = funcAt(*pc & ~3u);
                    if (f)
                        ++counts[static_cast<size_t>(f - g_funcs.data())];
                    else
                        ++unknown;
                }
            const auto now = std::chrono::steady_clock::now();
            if (now - last < std::chrono::seconds(30))
                continue;
            last = now;
            std::vector<size_t> order;
            for (size_t i = 0; i < counts.size(); ++i)
                if (counts[i])
                    order.push_back(i);
            std::sort(order.begin(), order.end(), [&](size_t a, size_t b) { return counts[a] > counts[b]; });
            std::FILE *f = std::fopen(path.c_str(), "w");
            if (!f)
                continue;
            uint64_t doneBytes = 0;
            size_t done = 0;
            for (const ps2x_decomp::Entry *e : entries())
                if (e->orig && e->on)
                {
                    ++done;
                    doneBytes += funcSize(e->addr);
                }
            std::fprintf(f, "# Where the game (EE) thread spends its time in game code: sampled every 1 ms (sho patch 0302)\n");
            std::fprintf(f, "# %llu samples over %.0f s; game code %.1f%% of them (the rest is VU1, GS, IOP, movies, waits, idle)",
                         static_cast<unsigned long long>(samples), std::chrono::duration<double>(now - start).count(),
                         samples ? 100.0 * static_cast<double>(game) / static_cast<double>(samples) : 0.0);
            if (unknown)
                std::fprintf(f, "; %llu outside any listed function", static_cast<unsigned long long>(unknown));
            std::fprintf(f, "\n# hand-written and in use: %zu of %zu functions, %llu of %llu bytes (%.2f%%)\n", done, g_funcs.size(),
                         static_cast<unsigned long long>(doneBytes), static_cast<unsigned long long>(g_codeBytes),
                         g_codeBytes ? 100.0 * static_cast<double>(doneBytes) / static_cast<double>(g_codeBytes) : 0.0);
            std::fprintf(f, "# share = of the game-code samples; done = hand-written (on / off / failed)\n");
            std::fprintf(f, "%5s %7s %7s  %-10s %6s %8s  %-6s %s\n", "rank", "share", "total", "address", "bytes", "samples", "done", "name");
            double cumul = 0.0;
            for (size_t k = 0; k < order.size() && k < 300; ++k)
            {
                const Func &fn = g_funcs[order[k]];
                const double share = game ? 100.0 * static_cast<double>(counts[order[k]]) / static_cast<double>(game) : 0.0;
                cumul += share;
                const char *done = "-";
                for (const ps2x_decomp::Entry *e : entries())
                    if (e->addr == fn.start && e->orig)
                        done = e->failed ? "failed" : e->on ? "on" : "off";
                std::fprintf(f, "%5zu %6.2f%% %6.2f%%  0x%08x %6u %8u  %-6s %s\n", k + 1, share, cumul, fn.start,
                             fn.end - fn.start, counts[order[k]], done, nameOf(fn).c_str());
            }
            std::fclose(f);
        }
    }
}

bool ps2x_decomp::add(Entry &e, Fn gate)
{
    entries().push_back(&e);
    gates().push_back(gate);
    return true;
}

// port 6101: which hand-written functions actually ran. Every gate already counts its calls (Entry::calls); every
// 30 s and at exit logs/decomp_ran.txt lists each installed one with its call count (0 = never ran this session,
// so in-game it is untested). function_list.bat (6100) reads it. Nothing is added per call. PS2X_6101_OFF=1: off.
static void writeRan6101()
{
    static std::mutex s_m;
    std::lock_guard<std::mutex> lock(s_m);
    const std::string path = ps2xUserDir() + "logs/decomp_ran.txt";
    std::FILE *f = std::fopen(path.c_str(), "w");
    if (!f)
        return;
    size_t ran = 0, all = 0;
    for (const ps2x_decomp::Entry *e : entries())
        if (e->orig)
        {
            ++all;
            ran += e->calls != 0;
        }
    std::fprintf(f, "# port 6101: hand-written functions and how often the game called them this session (%zu of %zu ran)\n", ran, all);
    std::fprintf(f, "# address calls state name (state: on = hand-written ran, off = recompiled ran, failed = checker found a difference)\n");
    for (const ps2x_decomp::Entry *e : entries())
        if (e->orig)
            std::fprintf(f, "0x%08x %llu %s %s\n", e->addr, static_cast<unsigned long long>(e->calls),
                         e->failed ? "failed" : e->on ? "on" : "off", e->name);
    std::fclose(f);
}
static void start6101()
{
    const char *off = std::getenv("PS2X_6101_OFF");
    if ((off && off[0] == '1') || !ps2xDebugTools()) // port 6406: a test tool (needs debug\sho_debug.dll)
        return;
    std::atexit(writeRan6101);
    std::thread([]
                {
                    for (;;)
                    {
                        std::this_thread::sleep_for(std::chrono::seconds(30));
                        writeRan6101();
                    }
                })
        .detach();
    std::fprintf(stderr, "[decomp] port 6101: logs/decomp_ran.txt lists which hand-written functions ran (every 30 s and at exit)\n");
}

// port 5504: PS2X_5504_TRACE=1 logs the first 3000 hand-written entries and calls ([decomp] trace lines)
static bool trace5504()
{
    static const bool s_on = []
    {
        const char *e = ps2xDebugEnv("PS2X_5504_TRACE"); // port 6406
        return e && e[0] == '1';
    }();
    return s_on;
}
static std::atomic<int> s_traceLines5504{0};
#define TRACE5504(...)                                                                                                 \
    do                                                                                                                 \
    {                                                                                                                  \
        if (trace5504() && s_traceLines5504.fetch_add(1) < 3000)                                                       \
            std::fprintf(stderr, __VA_ARGS__);                                                                         \
    } while (0)


// port 5510: PS2X_5510_PROF=1 shows where the hand-written code is. The game's pc doesn't move while hand-written
// code runs (so the 0302 profile and the hang lines say pc=0x0); instead each hand-written function marks itself
// while it runs, and a 1 ms sampler counts which one is innermost, which hand-written one called it, and which game
// function it is calling right now. Every 10 s: logs/decomp_where_5510.txt (since start and the last 10 s) and the
// top 5 of the last 10 s as "[decomp] port 5510:" lines in the log. Off unless asked (two atomic stores per call).
static bool prof5510()
{
    static const bool s_on = []
    {
        const char *e = ps2xDebugEnv("PS2X_5510_PROF"); // port 6406
        return e && e[0] == '1';
    }();
    return s_on;
}
namespace
{
    constexpr int kStack5510 = 64;
    std::atomic<const ps2x_decomp::Entry *> g_stack5510[kStack5510];
    std::atomic<int> g_depth5510{0};
    std::atomic<uint32_t> g_callee5510{0};
    struct Mark5510
    {
        int d;
        uint32_t callee;
        explicit Mark5510(const ps2x_decomp::Entry *e)
        {
            d = g_depth5510.load(std::memory_order_relaxed);
            if (d < kStack5510)
                g_stack5510[d].store(e, std::memory_order_relaxed);
            callee = g_callee5510.exchange(0u, std::memory_order_relaxed);
            g_depth5510.store(d + 1, std::memory_order_release);
        }
        ~Mark5510()
        {
            g_depth5510.store(d, std::memory_order_release);
            g_callee5510.store(callee, std::memory_order_relaxed);
        }
    };
    struct Callee5510
    {
        uint32_t old;
        explicit Callee5510(uint32_t fn) : old(g_callee5510.exchange(fn, std::memory_order_relaxed)) {}
        ~Callee5510() { g_callee5510.store(old, std::memory_order_relaxed); }
    };
    std::string name5510(uint32_t addr)
    {
        if (addr == 1u)
            return "(waiting in place: other threads, interrupts)";
        char buf[96];
        for (const ps2x_decomp::Entry *e : entries())
            if (e->addr == addr && e->orig)
            {
                std::snprintf(buf, sizeof buf, "%s (0x%x)", e->name, addr);
                return buf;
            }
        if (const Func *f = funcAt(addr); f && f->start == addr)
        {
            std::snprintf(buf, sizeof buf, "%s (0x%x)", f->name.c_str(), addr);
            return buf;
        }
        std::snprintf(buf, sizeof buf, "0x%x", addr);
        return buf;
    }
    void sampler5510()
    {
        struct Key
        {
            uint32_t inner, outer, callee;
            int depth;
            bool operator<(const Key &o) const
            {
                return inner != o.inner ? inner < o.inner : outer != o.outer ? outer < o.outer : callee != o.callee ? callee < o.callee : depth < o.depth;
            }
        };
        std::map<Key, uint64_t> total, last;
        uint64_t samples = 0, winSamples = 0, none = 0, winNone = 0;
        const auto start = std::chrono::steady_clock::now();
        auto lastDump = start;
        const std::string path = ps2xUserDir() + "logs/decomp_where_5510.txt";
        for (;;)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            ++samples;
            ++winSamples;
            const int d = g_depth5510.load(std::memory_order_acquire);
            if (d <= 0)
            {
                ++none;
                ++winNone;
            }
            else
            {
                const int top = std::min(d, kStack5510) - 1;
                const ps2x_decomp::Entry *in = g_stack5510[top].load(std::memory_order_relaxed);
                const ps2x_decomp::Entry *out = top > 0 ? g_stack5510[top - 1].load(std::memory_order_relaxed) : nullptr;
                const Key k{in ? in->addr : 0u, out ? out->addr : 0u, g_callee5510.load(std::memory_order_relaxed), d};
                ++total[k];
                ++last[k];
            }
            const auto now = std::chrono::steady_clock::now();
            if (now - lastDump < std::chrono::seconds(10))
                continue;
            lastDump = now;
            auto sorted = [](const std::map<Key, uint64_t> &m)
            {
                std::vector<std::pair<Key, uint64_t>> v(m.begin(), m.end());
                std::sort(v.begin(), v.end(), [](const auto &a, const auto &b) { return a.second > b.second; });
                return v;
            };
            const auto vt = sorted(total), vl = sorted(last);
            const double secs = std::chrono::duration<double>(now - start).count();
            for (size_t i = 0; i < vl.size() && i < 5; ++i)
                std::fprintf(stderr, "[decomp] port 5510: last 10 s %5.1f%% in %s, called from %s, calling %s (depth %d)\n",
                             100.0 * static_cast<double>(vl[i].second) / static_cast<double>(winSamples),
                             name5510(vl[i].first.inner).c_str(), vl[i].first.outer ? name5510(vl[i].first.outer).c_str() : "game code",
                             vl[i].first.callee ? name5510(vl[i].first.callee).c_str() : "nothing (own code)", vl[i].first.depth);
            std::fprintf(stderr, "[decomp] port 5510: last 10 s %5.1f%% with no hand-written function running\n",
                         winSamples ? 100.0 * static_cast<double>(winNone) / static_cast<double>(winSamples) : 0.0);
            if (std::FILE *f = std::fopen(path.c_str(), "w"))
            {
                std::fprintf(f, "# Where the hand-written game code is (port 5510, PS2X_5510_PROF=1), sampled every 1 ms; %.0f s\n", secs);
                std::fprintf(f, "# share | innermost hand-written function | the hand-written one that called it | game function it is calling now | depth\n");
                auto table = [&](const char *title, const std::vector<std::pair<Key, uint64_t>> &v, uint64_t n, uint64_t no)
                {
                    std::fprintf(f, "\n## %s: %llu samples, %.1f%% with no hand-written function running\n", title,
                                 static_cast<unsigned long long>(n), n ? 100.0 * static_cast<double>(no) / static_cast<double>(n) : 0.0);
                    for (size_t i = 0; i < v.size() && i < 80; ++i)
                        std::fprintf(f, "%6.2f%%  %-44s  from %-44s  calling %-40s  %d\n",
                                     n ? 100.0 * static_cast<double>(v[i].second) / static_cast<double>(n) : 0.0,
                                     name5510(v[i].first.inner).c_str(), v[i].first.outer ? name5510(v[i].first.outer).c_str() : "game code",
                                     v[i].first.callee ? name5510(v[i].first.callee).c_str() : "-", v[i].first.depth);
                };
                table("last 10 s", vl, winSamples, winNone);
                table("since start", vt, samples, none);
                std::fclose(f);
            }
            last.clear();
            winSamples = winNone = 0;
        }
    }
}

// port 5517: a call trace to diff the hand-written code against the recompiled code. PS2X_5517_TRACE=N records
// the first N million calls that reach a hand-written function's gate (every game function has one: with it off,
// the gate runs the recompiled one), each as 48 bytes {function, game thread, a0-a3 (64 bits), f12, f13}, to
// logs/trace5517_hw.bin. PS2X_5517_REF=1 keeps the gates but turns every hand-written function off (the
// recompiled code runs, as with use = none) and writes logs/trace5517_ref.bin. tools/compare_5517.py lines the two
// up per thread and lists the first calls whose arguments differ: the caller (or what it called before) is wrong.
// v2: PS2X_5517_SKIP=M starts recording after the first M million calls (to reach later parts of the game).
// Off unless asked.
namespace
{
#pragma pack(push, 1)
    struct Rec5517
    {
        uint32_t fn, thread;
        uint64_t a[4];
        uint32_t f12, f13;
    };
#pragma pack(pop)
    static_assert(sizeof(Rec5517) == 48, "48-byte records");
    struct Trace5517
    {
        bool on = false, ref = false;
        uint64_t limit = 0, n = 0, skip = 0, seen = 0;
        uint32_t fromFn = 0;          // port 5520: start at the fromN-th call of this function
        uint64_t fromN = 0, fromSeen = 0;
        bool started = true;
        std::FILE *f = nullptr;
        std::vector<Rec5517> buf;
    };
    Trace5517 &trace5517()
    {
        static Trace5517 t = []
        {
            Trace5517 t;
            const char *e = ps2xDebugEnv("PS2X_5517_TRACE"); // port 6406: the call trace needs the debug tools
            const char *r = ps2xDebugEnv("PS2X_5517_REF");
            t.ref = r && r[0] == '1';
            const long m = e ? std::strtol(e, nullptr, 10) : 0;
            const char *sk = ps2xDebugEnv("PS2X_5517_SKIP"); // v2: start after this many million calls
            const long skipM = sk ? std::strtol(sk, nullptr, 10) : 0;
            t.skip = skipM > 0 ? static_cast<uint64_t>(skipM) * 1000000ull : 0u;
            if (const char *fr = ps2xDebugEnv("PS2X_5517_FROM")) // port 5520: "0x2250A8:300" = from its 300th call on
            {
                char *end = nullptr;
                t.fromFn = static_cast<uint32_t>(std::strtoul(fr, &end, 16));
                t.fromN = (end && *end == ':') ? std::strtoull(end + 1, nullptr, 10) : 1u;
                t.started = t.fromFn == 0u;
                std::fprintf(stderr, "[decomp] port 5520: the call trace starts at call %llu of 0x%x\n",
                             static_cast<unsigned long long>(t.fromN), t.fromFn);
            }
            if (m > 0)
            {
                t.limit = static_cast<uint64_t>(m) * 1000000ull;
                const std::string path = ps2xUserDir() + (t.ref ? "logs/trace5517_ref.bin" : "logs/trace5517_hw.bin");
                t.f = std::fopen(path.c_str(), "wb");
                t.on = t.f != nullptr;
                t.buf.reserve(1u << 16);
                std::fprintf(stderr, "[decomp] port 5517: call trace (%s) of %ld million calls after the first %ld million to %s%s\n",
                             t.ref ? "recompiled reference" : "hand-written", m, skipM, path.c_str(), t.on ? "" : ": CAN'T OPEN");
            }
            return t;
        }();
        return t;
    }
    std::mutex s_m5517;
    void flush5517(Trace5517 &t)
    {
        if (!t.buf.empty())
            std::fwrite(t.buf.data(), sizeof(Rec5517), t.buf.size(), t.f);
        t.buf.clear();
        std::fflush(t.f);
    }
    void record5517(const ps2x_decomp::Entry &e, R5900Context *ctx, PS2Runtime *rt)
    {
        Trace5517 &t = trace5517();
        if (!t.on)
            return;
        std::lock_guard<std::mutex> lk(s_m5517);
        if (t.n >= t.limit)
            return;
        if (!t.started)
        {
            if (e.addr != t.fromFn || ++t.fromSeen < t.fromN)
                return;
            t.started = true;
            std::fprintf(stderr, "[decomp] port 5520: call trace started (call %llu of 0x%x)\n",
                         static_cast<unsigned long long>(t.fromSeen), t.fromFn);
        }
        if (t.seen++ < t.skip)
            return;
        Rec5517 r{};
        r.fn = e.addr;
        r.thread = static_cast<uint32_t>(rt->eeScheduler().currentThreadId());
        for (int i = 0; i < 4; ++i)
            std::memcpy(&r.a[i], &ctx->r[4 + i], 8);
        std::memcpy(&r.f12, &ctx->f[12], 4);
        std::memcpy(&r.f13, &ctx->f[13], 4);
        t.buf.push_back(r);
        if (++t.n == t.limit)
        {
            flush5517(t);
            std::fprintf(stderr, "[decomp] port 5517: call trace full (%llu calls)\n", static_cast<unsigned long long>(t.n));
        }
        else if (t.buf.size() >= (1u << 16))
            flush5517(t);
    }
}

// port 5539 (12-03, requested: "compare the differences" between our hand-written runtime and the recompiled one): the
// recompiled game gives way to other threads, interrupts and the scheduler's events only at the bottom of a loop
// (eeCheckpointDue at each back edge) and in its waits (syscalls); never at a function call. call() (port 5504)
// stopped before EVERY call it made, so with hand-written code on, other threads and the vblank interrupt ran in the
// middle of straight-line code where the recompiled game (and the PS2, which has no time slices) never switches:
// the RenderStateGet freeze (5537) was one case of it. Now a call only counts its time (port 5512) unless it is a
// call this hand-written function already made in this run, which means the caller is going round a loop, the
// recompiled code's stop point. Waits inside a call (the callee comes back at a due stop, or a syscall waits) still
// wait in place as before. Inside an interrupt handler the recompiled code stops at its back edges too (the
// scheduler handles its events and goes on with the same interrupt); call() ran callees there under NoYield, so a
// callee's wait loop could spin with nothing handled: now a callee's due stop waits in place at the interrupt's
// depth, and pollStop inside a handler does the same (as 5534's pollStopAnyDepth). The PS2-side rules stay as they
// are (5536: nothing else runs while interrupts are off). PS2X_5539_OFF=1: as before.
// port 5541: the scratchpad for mem() / ld / st (ps2x_decomp.h)
uint8_t *ps2x_decomp::scratch5541()
{
    static const bool s_off = []
    {
        const char *e = std::getenv("PS2X_5541_OFF");
        return e && e[0] == '1';
    }();
    return s_off ? nullptr : ps2ScratchpadForUse(PS2_SCRATCHPAD_BASE, "hand-written ld/st"); // port 12415: made if needed
}

static bool off5539()
{
    static const bool s_off = []
    {
        const char *e = std::getenv("PS2X_5539_OFF");
        return e && e[0] == '1';
    }();
    return s_off;
}
struct Frame5539
{
    uint32_t fns[24];
    uint32_t n = 0;
};
static thread_local Frame5539 *t_frame5539 = nullptr; // the innermost running hand-written function's calls
static bool loopCall5539(uint32_t fn)
{
    Frame5539 *f = t_frame5539;
    if (!f)
        return true; // not inside a hand-written function: as before
    for (uint32_t i = 0; i < f->n; ++i)
        if (f->fns[i] == fn)
            return true; // called again in this run: a loop
    if (f->n < 24u)
        f->fns[f->n++] = fn;
    return false;
}
// a wait in place runs other threads' hand-written code on this host thread (and, with 5511, on other host stacks):
// they start with no list of their own, and this function gets its own back after the wait
static void waitInPlace5539(EeScheduler *ee, int tid, size_t d)
{
    Frame5539 *const mine = t_frame5539;
    t_frame5539 = nullptr;
    ee->waitInPlace(tid, d);
    t_frame5539 = mine;
}

static void once5547(const uint8_t *rdram); // port 5547, below
void ps2x_decomp::run(Entry &e, uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
{
    once5547(rdram);
    ++e.calls;
    record5517(e, ctx, rt); // port 5517
    if (e.on)
        TRACE5504("[decomp] trace: enter %s (0x%x) a0-a3 %x %x %x %x ra %x sp %x status %x\n", e.name, e.addr, reg(ctx, 4),
                  reg(ctx, 5), reg(ctx, 6), reg(ctx, 7), reg(ctx, 31), reg(ctx, 29), ctx->cop0_status);
    if (!e.on)
    {
        e.orig(rdram, ctx, rt);
        return;
    }
    std::optional<Mark5510> mark;
    if (prof5510())
        mark.emplace(&e);
    Frame5539 frame5539; // port 5539
    struct Restore5539
    {
        Frame5539 *outer;
        ~Restore5539() { t_frame5539 = outer; }
    } restore5539{t_frame5539};
    t_frame5539 = &frame5539;
    if (e.checksLeft > 0 && !t_inCheck)
    {
        check(e, rdram, ctx, rt);
        return;
    }
    e.fn(rdram, ctx, rt);
    TRACE5504("[decomp] trace: leave %s (0x%x) v0 %x pc %x\n", e.name, e.addr, reg(ctx, 2), ctx->pc);
}

// port 5512: the EE clock (which the vsyncs wait for, as well as for the PC's time) counts the time hand-written
// code takes. Recompiled code counts cycles for each piece it runs; hand-written code counted only 8 per stop, so
// with it on the clock ran slow: a frame turn polling in 0x22E120 took ~600,000 polls per vsync and the game ran at
// ~62% speed with no idle time. Now each stop counts the PC time since the last one as EE cycles (294.912 MHz, at
// most ~7 ms at once); time spent waiting in place is not counted twice. PS2X_5512_OFF=1: 8 per stop as before.
static thread_local std::chrono::steady_clock::time_point t_last5512{};
static void restart5512() { t_last5512 = std::chrono::steady_clock::now(); } // after a wait in place
static uint32_t stopCycles5512()
{
    static const bool s_off = []
    {
        const char *e = std::getenv("PS2X_5512_OFF");
        return e && e[0] == '1';
    }();
    if (s_off)
        return EeScheduler::kGuestDispatchCycles;
    const auto now = std::chrono::steady_clock::now();
    const int64_t ns = t_last5512 == std::chrono::steady_clock::time_point{}
                           ? 0
                           : std::chrono::duration_cast<std::chrono::nanoseconds>(now - t_last5512).count();
    t_last5512 = now;
    const uint64_t cycles = ns > 0 ? static_cast<uint64_t>(ns) * 294912u / 1000000u : 0u;
    return static_cast<uint32_t>(std::clamp<uint64_t>(cycles, EeScheduler::kGuestDispatchCycles, 2000000u));
}

static bool off5504()
{
    static const bool s_off = []
    {
        const char *e = std::getenv("PS2X_5504_OFF");
        return e && e[0] == '1';
    }();
    return s_off;
}

// port 5538 (12-03, after 5537): the game's soft-float and 64-bit math library (libgcc: 0x1F69B0-0x1F818F without
// the 0x1F6C20 jump, and muldi3 0x1F9390) and its maths library (libm: 0x26BE20 Cos to 0x272ED7, sin/cos/atan2/
// sqrt/pow/floor...) only work on their arguments: they never wait, never talk to the hardware.
// A call into it from hand-written code still stopped before each of its inner calls (port 5504), so other threads
// and interrupts ran in the middle of the caller (drawing, collision, animation) where the recompiled game does not
// give way (5537 was one such case: RenderStateGet's alpha reference, the freeze and leak after OK). Now these
// calls run straight through with no stops. PS2X_5538_OFF=1: as before.
static bool pureMath5538(uint32_t fn)
{
    static const bool s_off = []
    {
        const char *e = std::getenv("PS2X_5538_OFF");
        return e && e[0] == '1';
    }();
    if (s_off)
        return false;
    return (fn >= 0x1F69B0u && fn < 0x1F8190u && fn != 0x1F6C20u) || fn == 0x1F9390u || (fn >= 0x26BE20u && fn < 0x272ED8u);
}

// port 5536 (12-03, 5535's log: the vblank handler's RunGsCommandList waited forever for PATH3 to be masked): the
// game turns interrupts off (DI) around its DMA kick (SwapPacketBuffers 0x22E120: di; 0x22D460(-1); ei, and the
// material packet starts). On the PS2 nothing else runs then: no interrupt, no other thread. But a hand-written
// stop inside that window waited in place, the scheduler went on with another thread, and the vblank interrupt
// ran on that one, so a second RunGsCommandList ran in the middle of the first (the PS2X_EE_HONOR_DI rule, patch
// 0040, only looks at the thread that has them off). Now a stop with interrupts off only counts its cycles (the
// timers go on; the graphics thread works by itself) and the code goes on. PS2X_5536_OFF=1: as before.
static bool diSpin5536(R5900Context *ctx, PS2Runtime *rt)
{
    static const bool s_off = []
    {
        const char *e = std::getenv("PS2X_5536_OFF");
        return e && e[0] == '1';
    }();
    if (s_off || (ctx->cop0_status & 0x10000u) != 0u)
        return false;
    ++g_ps2xNoYield; // counted, never a stop
    rt->eeCheckpointDue(stopCycles5512());
    --g_ps2xNoYield;
    return true;
}

// port 5551 (12-03, laptop: a scripted run's time limit left the game thread spinning for ever in the hand-written
// SwapPacketBuffers' "wait for the GS" loop, called from ShutdownGameSystems' last shadow render, and the window
// never closed): once the run is stopping, the GS / DMA side no longer answers, so a hand-written wait never ends.
// The recompiled loops go back to the dispatcher at their next safe point when a stop is asked for, and the whole
// call chain unwinds; the hand-written safe points (pollStop, pollStopAnyDepth, the stops inside call()) skipped
// themselves instead. Now they unwind the hand-written frames the same way (EeDispatcherTransfer, as the
// scheduler's own waitInPlace does when stopping). PS2X_5551_OFF=1: as before.
static void unwindIfStopping5551(PS2Runtime *rt)
{
    static const bool s_off = []
    {
        const char *e = std::getenv("PS2X_5551_OFF");
        return e && e[0] == '1';
    }();
    if (s_off || !rt->isStopRequested() || !rt->eeScheduler().currentThread())
        return;
    static std::atomic<int> s_logged{0};
    if (s_logged.fetch_add(1) == 0)
        std::fprintf(stderr, "[decomp] port 5551: the run is stopping: unwinding the hand-written code\n");
    throw EeDispatcherTransfer{};
}

void ps2x_decomp::pollStop(uint8_t *, R5900Context *ctx, PS2Runtime *rt)
{
    unwindIfStopping5551(rt); // port 5551
    if (off5504() || t_inCheck || g_ps2xNoYield != 0)
        return;
    if (diSpin5536(ctx, rt)) // port 5536: interrupts off: nothing else runs
        return;
    EeScheduler *ee = &rt->eeScheduler();
    const GuestThread *self = ee->currentThread();
    if (!self || rt->isStopRequested())
        return;
    if (!self->invocations.empty())
    {
        // port 5539: inside an interrupt handler a due stop waits in place at the handler's depth (the recompiled
        // loop returns to the scheduler there and goes on with the same interrupt); before, nothing (off: as before)
        if (!off5539() && rt->eeCheckpointDue(stopCycles5512()))
        {
            waitInPlace5539(ee, ee->currentThreadId(), self->invocations.size());
            restart5512();
        }
        return;
    }
    if (rt->eeCheckpointDue(stopCycles5512())) // port 5512: the PC time since the last stop
    {
        TRACE5504("[decomp] trace:   poll stop at pc %x (thread %d)\n", ctx->pc, ee->currentThreadId());
        std::optional<Callee5510> waiting;
                if (prof5510())
                    waiting.emplace(1u);
        waitInPlace5539(ee, ee->currentThreadId(), 0u);
        restart5512(); // port 5512
    }
}

// port 5534 (12-03: with all hand-written code the game froze 100% in RunGsCommandList 0x22D460 <- the hand-written
// VblankHandler 0x22DA28, run as an interrupt inside SwapPacketBuffers' wait): pollStop does nothing inside an
// interrupt handler, so a hand-written wait there (RunGsCommandList's "until the GS is idle" loops) spun with the EE
// clock standing still and the scheduler's events (the DMA / GS ends) never handled. The recompiled loop counts its
// cycles at every back edge and, when a stop is due, returns to the scheduler, which handles the events and goes on
// with the same interrupt. This does the same: outside an interrupt it is pollStop; inside one the stop counts even
// under a NoYieldScope and waits in place at the interrupt's depth. PS2X_5534_OFF=1: pollStop as before.
static bool off5534()
{
    static const bool s_off = []
    {
        const char *e = std::getenv("PS2X_5534_OFF");
        return e && e[0] == '1';
    }();
    return s_off;
}
namespace ps2x_decomp
{
    void pollStopAnyDepth(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt);
}
void ps2x_decomp::pollStopAnyDepth(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
{
    unwindIfStopping5551(rt); // port 5551
    EeScheduler *ee = &rt->eeScheduler();
    const GuestThread *self = ee->currentThread();
    if (off5534() || !self || self->invocations.empty())
        return pollStop(rdram, ctx, rt);
    if (off5504() || t_inCheck || rt->isStopRequested())
        return;
    if (diSpin5536(ctx, rt)) // port 5536: interrupts off (inside a handler too): count the cycles only
        return;
    const int noYield = g_ps2xNoYield;
    g_ps2xNoYield = 0;
    const bool due = rt->eeCheckpointDue(stopCycles5512());
    g_ps2xNoYield = noYield;
    if (!due)
        return;
    std::optional<Callee5510> waiting;
    if (prof5510())
        waiting.emplace(1u);
    waitInPlace5539(ee, ee->currentThreadId(), self->invocations.size());
    restart5512();
}

// port 5514: the call site the PC's call-site fixes look for. Hand-written code calls with the pc at its own entry;
// port 5408 (ps2_runtime.cpp) then looks for the one `jal fn` from there up to the next recompiled entry, but
// PS2Recomp also makes entries inside functions (jump-table cases: RunSteps 0x1515F8 has one at 0x1516A8), so it
// stopped before the jal and the fixes keyed on it never fired: with all hand-written code on, the boot language
// screen (0x1516AC) and the hidden aspect-ratio screen (0x1516C0) were never answered and the game sat on the
// saves popup. Here the search runs to the next real function (the next hand-written one; every game function has
// one) and the jal's own address is passed on. More than one jal to fn there: the entry, as before.
// PS2X_5514_OFF=1: as before.
// port 9703 (native/ps2x_mem_9700.c): the jal sites from a table made once, not read from the old MIPS code each time
extern "C" int ps2xJalSites9703(const uint8_t *rdram, uint32_t from, uint32_t end, uint32_t jal, uint32_t *site,
                                uint32_t *found);
static uint32_t callSite5514(const uint8_t *rdram, uint32_t from, uint32_t fn, bool *noJal5515 = nullptr)
{
    static const bool s_off = []
    {
        const char *e = std::getenv("PS2X_5514_OFF");
        return e && e[0] == '1';
    }();
    if (s_off || !rdram || (from & 3u) || from < 0x100000u || from >= PS2_RAM_SIZE || fn >= 0x10000000u)
        return from;
    static std::vector<uint32_t> s_starts;
    static std::unordered_map<uint64_t, uint32_t> s_sites;
    static std::unordered_map<uint64_t, bool> s_noJal; // port 5515
    if (s_starts.empty())
    {
        for (const ps2x_decomp::Entry *e : entries())
            s_starts.push_back(e->addr);
        std::sort(s_starts.begin(), s_starts.end());
        s_starts.erase(std::unique(s_starts.begin(), s_starts.end()), s_starts.end());
    }
    const uint64_t key = (static_cast<uint64_t>(from) << 32) | fn;
    if (const auto it = s_sites.find(key); it != s_sites.end())
    {
        if (noJal5515)
            *noJal5515 = s_noJal[key];
        return it->second;
    }
    const auto next = std::upper_bound(s_starts.begin(), s_starts.end(), from);
    const uint32_t end = std::min<uint32_t>(next == s_starts.end() ? from + 0x4000u : *next, from + 0x10000u);
    const uint32_t jal = 0x0C000000u | ((fn >> 2) & 0x03FFFFFFu);
    uint32_t site = 0, found = 0;
    if (!ps2xJalSites9703(rdram, from, end, jal, &site, &found)) // port 9703: from the table, not the old code
    for (uint32_t a = from; a < end && a + 4u <= PS2_RAM_SIZE; a += 4u)
    {
        uint32_t w;
        std::memcpy(&w, rdram + a, 4);
        if (w == jal)
        {
            site = a;
            ++found;
        }
    }
    const uint32_t out = found == 1u ? site : from;
    if (s_sites.size() > 65536u)
    {
        s_sites.clear();
        s_noJal.clear();
    }
    s_sites[key] = out;
    s_noJal[key] = found == 0u;
    if (noJal5515)
        *noJal5515 = found == 0u;
    return out;
}

// port 5515: a hand-written caller whose callee is called from more than one jal in the game's function (so 5514's
// search can't tell which) names the jal itself, just before the call: nextCallSite5515(0x1B5998). The next call()
// on this host thread takes it (read at once, before anything can wait). Declared where it is used, not in
// ps2x_decomp.h, so only the files that use it rebuild. PS2X_5515_OFF=1: ignored (5514's answer, as before).
namespace
{
    thread_local uint32_t t_nextSite5515 = 0u;
    bool off5515()
    {
        static const bool s_off = []
        {
            const char *e = std::getenv("PS2X_5515_OFF");
            return e && e[0] == '1';
        }();
        return s_off;
    }
}

namespace ps2x_decomp
{
    void nextCallSite5515(uint32_t site);
}

void ps2x_decomp::nextCallSite5515(uint32_t site)
{
    if (!off5515())
        t_nextSite5515 = site;
}

// port 9903: the plain-C functions (sho_c_9903.h) reach the scratchpad and hardware registers through here, as the
// C++ Guest helper does (main RAM they read themselves)
#include "sho_c_9903.h"
extern "C" uint32_t ps2xGuestLoad9903(const ShoGuest *g, uint32_t addr, uint32_t bytes)
{
    const ps2x_decomp::Guest gg{g->ram, static_cast<R5900Context *>(g->ctx), static_cast<PS2Runtime *>(g->rt)};
    return bytes == 1u ? gg.ld8(addr) : bytes == 2u ? gg.ld16(addr) : gg.ld32(addr);
}
extern "C" void ps2xGuestStore9903(const ShoGuest *g, uint32_t addr, uint32_t value, uint32_t bytes)
{
    const ps2x_decomp::Guest gg{g->ram, static_cast<R5900Context *>(g->ctx), static_cast<PS2Runtime *>(g->rt)};
    if (bytes == 1u)
        gg.st8(addr, static_cast<uint8_t>(value));
    else if (bytes == 2u)
        gg.st16(addr, static_cast<uint16_t>(value));
    else
        gg.st32(addr, value);
}

// port 9901 (ps2_runtime.cpp): the fast lane for calls the PC doesn't watch (9900's list): no call-site search, no
// dispatchGuestBranch. A caller that names its call site (5515) always takes the full path.
bool ps2xFastWanted9901(PS2Runtime *rt, const uint8_t *rdram, uint32_t fn, uint32_t from);
int ps2xFastCall9901(PS2Runtime *rt, uint8_t *rdram, R5900Context *ctx, uint32_t fn, uint32_t backPc,
                     PS2Runtime::GameFunction direct);

// port 9902: on the fast lane, a small hand-written function that calls nothing (Leaf: memset, strcmp, the maths
// helpers, field getters... about 2,200 of them) runs its own body straight away, without its table entry (run():
// the 5517 call trace, the 5510 profile marks, 5539's per-run call list, the checker). Its call count (6101) still
// goes up. Only when those debug tools are off and the function isn't being checked; otherwise as 9901.
// PS2X_9902_OFF=1: through the table entry, as 9901.
namespace
{
    struct Leaf9902
    {
        std::vector<uint32_t> addr;            // sorted
        std::vector<ps2x_decomp::Entry *> entry; // same order
        std::vector<uint8_t> bits;             // one bit per word of 0x100000-0x400000: a leaf starts there
    };
    const Leaf9902 &leaves9902()
    {
        static const Leaf9902 s = []
        {
            Leaf9902 l;
            const char *e = std::getenv("PS2X_9902_OFF");
            const bool off = (e && e[0] && e[0] != '0') || trace5504() || prof5510() || trace5517().on;
            l.bits.assign((0x400000u - 0x100000u) / 32u, 0u);
            std::vector<std::pair<uint32_t, ps2x_decomp::Entry *>> v;
            for (ps2x_decomp::Entry *x : entries())
                if (!off && (x->flags & ps2x_decomp::Leaf) != 0u && x->on && x->fn && x->addr >= 0x100000u &&
                    x->addr < 0x400000u && (x->addr & 3u) == 0u)
                    v.emplace_back(x->addr, x);
            std::sort(v.begin(), v.end(), [](const auto &a, const auto &b) { return a.first < b.first; });
            for (const auto &p : v)
            {
                if (!l.addr.empty() && l.addr.back() == p.first)
                    continue;
                l.addr.push_back(p.first);
                l.entry.push_back(p.second);
                const uint32_t w = (p.first - 0x100000u) >> 2;
                l.bits[w >> 3] = static_cast<uint8_t>(l.bits[w >> 3] | (1u << (w & 7u)));
            }
            std::fprintf(stderr, "[calls] port 9902: %zu small functions (call nothing) run straight from the fast lane%s\n",
                         l.addr.size(), off ? " -- OFF (PS2X_9902_OFF=1 or a debug trace / profile on)" : "");
            return l;
        }();
        return s;
    }
    PS2Runtime::GameFunction leafBody9902(uint32_t fn)
    {
        const Leaf9902 &l = leaves9902();
        if (fn < 0x100000u || fn >= 0x400000u || (fn & 3u) != 0u)
            return nullptr;
        const uint32_t w = (fn - 0x100000u) >> 2;
        if (((l.bits[w >> 3] >> (w & 7u)) & 1u) == 0u)
            return nullptr;
        const auto it = std::lower_bound(l.addr.begin(), l.addr.end(), fn);
        ps2x_decomp::Entry *e = l.entry[static_cast<size_t>(it - l.addr.begin())];
        if (e->checksLeft > 0 || t_inCheck || !e->on)
            return nullptr;
        ++e->calls; // (6101's counts, as run() does)
        return e->fn;
    }
}

uint32_t ps2x_decomp::call(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, uint32_t fn, std::initializer_list<uint32_t> args)
{
    const uint32_t namedSite5515 = t_nextSite5515; // port 5515
    t_nextSite5515 = 0u;
    const bool fast9901 = namedSite5515 == 0u && ps2xFastWanted9901(rt, rdram, fn, ctx->pc); // port 9901
    const PS2Runtime::GameFunction leaf9902 = fast9901 ? leafBody9902(fn) : nullptr;          // port 9902
    // port 5515: a callee the game's function never jals (it is reached through a pointer: a vtable method, the
    // engine's RwRenderStateSet...) goes to the PC as the jalr it is, so the fixes that wait on IndirectCall (librw's
    // render-state note: which picture, blending, for the 2D/3D drawn from calls) see it as with recompiled code.
    bool noJal5515 = false;
    const uint32_t site5515 = fast9901        ? ctx->pc // port 9901: nothing looks at it
                              : namedSite5515 ? namedSite5515
                                              : callSite5514(rdram, ctx->pc, fn, &noJal5515);
    const PS2Runtime::GuestBranchKind kind5515 = (noJal5515 && !off5515()) ? PS2Runtime::GuestBranchKind::IndirectCall
                                                                            : PS2Runtime::GuestBranchKind::DirectCall;
    static const uint32_t kBack = 0x00000008u; // nothing there: only compared with the pc the callee leaves
    // sho patch 0400 (third decomp thread): the caller's registers are kept whole (all 128 bits), not as 32-bit values written back
    // sign-extended (that lost the upper half of 64-bit values in s0-s7 across every call)
    static const int kKept[12] = {16, 17, 18, 19, 20, 21, 22, 23, 28, 29, 30, 31};
    std::remove_reference_t<decltype(ctx->r[0])> saved[12];
    for (int i = 0; i < 12; ++i)
        std::memcpy(&saved[i], &ctx->r[kKept[i]], sizeof saved[i]);
    int n = 4;
    for (uint32_t a : args)
        if (n <= 11)
            setReg(ctx, n++, a);
    setReg(ctx, 31, kBack);
    const uint32_t from = ctx->pc;
    std::optional<Callee5510> calling; // port 5510
    if (prof5510())
        calling.emplace(fn);
    // base patch 0003: the callee may wait (WaitSema, SleepThread, VSync...), give way to another thread, or run a
    // callback. PS2Recomp does that by unwinding to the scheduler and later going on from the thread's pc, which
    // would lose this function's C frame; so here the switch is caught and the scheduler runs on top of this frame
    // (EeScheduler::waitInPlace) until this thread is back, then the callee goes on from its pc, function by
    // function, until it returns to kBack. If the thread ends meanwhile, waitInPlace throws and this frame goes too.
    {
        EeScheduler *ee = &rt->eeScheduler();
        const int threadId = ee->currentThreadId();
        const GuestThread *self = ee->currentThread();
        const size_t depth = self ? self->invocations.size() : 0u;
        // port 5504: the callee stops as the game's code does (its loops' safe points, its calls) and each stop waits
        // in place here: interrupts, SIF commands, vsyncs and other threads get their turn, then the callee goes on
        // from its pc. Before, nothing stopped inside a call from hand-written code, so a loop polling for one of
        // them (SifInitRpc 0x324390 waiting for the IOP's answer, the SIF RPC binds and calls, GsRpcInit...)
        // polled forever: the stall at start with hand-written code on ("EE at pc=0x0, vsync tick=0"). Only when
        // nothing further out on this thread asked for no stops (the checker, Level Select, the save list, an
        // older-style call), and not inside an interrupt handler (those run to the end on the PS2): then as before.
        // PS2X_5504_OFF=1: as before.
        const bool stops = !off5504() && self && depth == 0u && !t_inCheck && g_ps2xNoYield == 0 &&
                           !pureMath5538(fn); // port 5538
        // port 5539: inside an interrupt handler the callee's due stops wait in place at the handler's depth
        const bool irqStops5539 = !off5539() && !off5504() && self && depth > 0u && !t_inCheck && g_ps2xNoYield == 0 &&
                                  !pureMath5538(fn);
        // port 12402 (arenas, from 12400's count: one 1-byte new per call, ~100,000 a second): the scope lives on the
        // stack (std::optional) instead of the heap; it is made and ended at the same points as before
        std::optional<NoYieldScope> noYield;
        if (!(stops || irqStops5539))
            noYield.emplace();
        auto stop = [&]
        {
            unwindIfStopping5551(rt); // port 5551
            if (irqStops5539)
            {
                if (diSpin5536(ctx, rt))
                    return;
                if (!rt->isStopRequested() && rt->eeCheckpointDue(stopCycles5512()))
                {
                    waitInPlace5539(ee, threadId, depth);
                    restart5512();
                }
                return;
            }
            if (stops && diSpin5536(ctx, rt)) // port 5536: interrupts off: nothing else runs, the cycles count
                return;
            if (stops && !rt->isStopRequested() && rt->eeCheckpointDue(stopCycles5512())) // port 5512
            {
                TRACE5504("[decomp] trace:   stop in call to 0x%x at pc %x (thread %d)\n", fn, ctx->pc, threadId);
                std::optional<Callee5510> waiting;
        if (prof5510())
            waiting.emplace(1u);
                waitInPlace5539(ee, threadId, depth);
                restart5512(); // port 5512
            }
        };
        TRACE5504("[decomp] trace:   call 0x%x from %x a0-a3 %x %x %x %x thread %d depth %zu noYield %d stops %d\n", fn, from,
                  reg(ctx, 4), reg(ctx, 5), reg(ctx, 6), reg(ctx, 7), threadId, depth, g_ps2xNoYield, stops ? 1 : 0);
        bool first = true;
        for (;;)
        {
            try
            {
                if (first)
                {
                    first = false;
                    // port 5539: at a call, as the recompiled code: only count the time, unless the caller is
                    // going round a loop (it made this call before in this run): then a stop, its back edge
                    if (off5539() || loopCall5539(fn))
                        stop();
                    else if (stops || irqStops5539)
                    {
                        ++g_ps2xNoYield;
                        (void)rt->eeCheckpointDue(stopCycles5512());
                        --g_ps2xNoYield;
                    }
                    if (fast9901) // port 9901
                    {
                        if (ps2xFastCall9901(rt, rdram, ctx, fn, kBack, leaf9902) == 1)
                            break;
                    }
                    else if (rt->dispatchGuestBranch(rdram, ctx, fn, site5515, kBack, kind5515, "decomp"))
                        break;
                }
                while (ctx->pc != kBack && ctx->pc != 0u && rt->hasFunction(ctx->pc))
                {
                    stop();
                    if (ctx->pc == kBack || ctx->pc == 0u || !rt->hasFunction(ctx->pc))
                        break;
                    rt->lookupFunction(ctx->pc)(rdram, ctx, rt);
                }
                if (ctx->pc != kBack)
                {
                    static int s_reports = 0;
                    if (s_reports++ < 16)
                        std::fprintf(stderr, "[decomp] call to 0x%x didn't come back (pc %x)\n", fn, ctx->pc);
                }
                break;
            }
            catch (const EeDispatcherTransfer &)
            {
                if (!self)
                    throw; // no guest thread (not under the scheduler): as before
                waitInPlace5539(ee, threadId, depth);
                restart5512(); // port 5512
            }
        }
    }
    const uint32_t v0 = reg(ctx, 2);
    TRACE5504("[decomp] trace:   back from 0x%x v0 %x pc %x\n", fn, v0, ctx->pc);
    for (int i = 0; i < 12; ++i)
        std::memcpy(&ctx->r[kKept[i]], &saved[i], sizeof saved[i]);
    ctx->pc = from;
    return v0;
}

// port 5505: the game's library functions PS2Recomp replaces with its own PC stand-ins (the stubs list in
// tools\sho_recomp.toml: sceSifInitRpc, sceCdInit, sceSifLoadModule, sin/cos, scePad*...). The recompiled entry
// there is a wrapper calling the runtime's stub, and the IOP the stubs talk to has no RPC servers for the game's
// own SIF code, so the hand-written copy of the library code waited for them forever (the stall at start with
// hand-written code on: SifInitRpc, sceSifSyncIop, sceCdInit, sceCdMmode, _sceSifLoadModule). Those are left as
// the runtime has them, as with use = none. build\recomp.toml's list is read when it is there (it is what the
// build used); otherwise this copy of it (125 addresses, 11-28). PS2X_5505_OFF=1: hand-written ones used anyway.
static const uint32_t kStubbed5505[] = {
    0x1F6980u, 0x26BE20u, 0x26BF28u, 0x26C708u, 0x26C850u, 0x270368u, 0x271810u, 0x2722B8u, 0x272660u, 0x2726B8u,
    0x293728u, 0x2938C0u, 0x293AD8u, 0x293CC0u, 0x293E18u, 0x293E90u, 0x293F10u, 0x293FC8u, 0x294030u, 0x294168u,
    0x294220u, 0x2942E8u, 0x2943E0u, 0x294450u, 0x2945F0u, 0x294708u, 0x294A80u, 0x294B40u, 0x294D28u, 0x294DC0u,
    0x2950D8u, 0x295218u, 0x2958A8u, 0x295A88u, 0x295AE8u, 0x295BB0u, 0x295EF8u, 0x2961F8u, 0x296370u, 0x296410u,
    0x2965D8u, 0x296AD8u, 0x296CF8u, 0x296DB0u, 0x296E88u, 0x296EB8u, 0x296EF0u, 0x296F28u, 0x296F60u, 0x2970F0u,
    0x2972F8u, 0x297330u, 0x297358u, 0x297438u, 0x297618u, 0x297680u, 0x297708u, 0x297748u, 0x2977F0u, 0x2F8D10u,
    0x2F97B8u, 0x2F9878u, 0x2F98C8u, 0x2F9948u, 0x2F9960u, 0x2F9AE0u, 0x2FA698u, 0x2FD6C8u, 0x2FDAA8u, 0x2FDAC8u,
    0x302CC8u, 0x302DB0u, 0x302F00u, 0x302FE0u, 0x312364u, 0x317420u, 0x3218E8u, 0x321968u, 0x321AE8u, 0x321C18u,
    0x321FD0u, 0x3220C0u, 0x322228u, 0x322470u, 0x322608u, 0x322780u, 0x322850u, 0x323C48u, 0x323EC8u, 0x323F18u,
    0x323F90u, 0x323FE0u, 0x324118u, 0x324158u, 0x324198u, 0x3242E0u, 0x324390u, 0x324620u, 0x324650u, 0x3249D8u,
    0x324BB8u, 0x324DB8u, 0x325428u, 0x325508u, 0x3257A0u, 0x3257D8u, 0x325A68u, 0x325BE0u, 0x325E20u, 0x326090u,
    0x326628u, 0x3266B0u, 0x326720u, 0x326968u, 0x326BD8u, 0x326D30u, 0x326D80u, 0x3273A8u, 0x328480u, 0x3284D0u,
    0x328500u, 0x328530u, 0x328568u, 0x328720u, 0x328AE0u,
};
static std::vector<uint32_t> stubbed5505()
{
    std::vector<uint32_t> out;
    for (const char *rel : {"../recomp.toml", "recomp.toml"})
    {
        std::ifstream in(ps2xUserDir() + rel);
        if (!in)
            continue;
        bool inStubs = false;
        for (std::string line; std::getline(in, line);)
        {
            const std::string t = trim(line);
            if (!inStubs)
            {
                inStubs = t.rfind("stubs", 0) == 0 && t.find('[') != std::string::npos;
                if (!inStubs)
                    continue;
            }
            for (size_t at = t.find("@0x"); at != std::string::npos; at = t.find("@0x", at + 3))
                out.push_back(static_cast<uint32_t>(std::strtoul(t.c_str() + at + 1, nullptr, 16)));
            if (t.find(']') != std::string::npos)
                break;
        }
        if (!out.empty())
        {
            std::fprintf(stderr, "[decomp] port 5505: %zu runtime stubs from %s\n", out.size(), (ps2xUserDir() + rel).c_str());
            break;
        }
    }
    if (out.empty())
    {
        out.assign(std::begin(kStubbed5505), std::end(kStubbed5505));
        std::fprintf(stderr, "[decomp] port 5505: %zu runtime stubs (built-in list; no recomp.toml found)\n", out.size());
    }
    // port 5552 (12-03, off PS2Recomp step 3): library functions whose hand-written copy is plain host code (no soft
    // doubles, no IOP / disc side) run hand-written instead of PS2Recomp's stand-in: the game's own float kernels and
    // VU0 product give the PS2's results (the stand-ins call the PC's cosf / sinf and ignore the second argument).
    // ZeroBytes (memclr), memcmp, strrchr, fabs, __divdi3, sceVu0MulMatrix, __kernel_cosf, __kernel_sinf,
    // __ieee754_rem_pio2f. PS2X_5552_OFF=1: the stand-ins as before.
    {
        static const uint32_t kOwn5552[] = {0x2972F8u, 0x312364u, 0x317420u, 0x272660u, 0x328AE0u,
                                            0x2977F0u, 0x271810u, 0x2722B8u, 0x270368u};
        const char *e = std::getenv("PS2X_5552_OFF");
        if (!(e && e[0] == '1'))
        {
            const size_t before = out.size();
            out.erase(std::remove_if(out.begin(), out.end(),
                                     [](uint32_t a) { return std::find(std::begin(kOwn5552), std::end(kOwn5552), a) != std::end(kOwn5552); }),
                      out.end());
            std::fprintf(stderr, "[decomp] port 5552: %zu library functions run hand-written instead of the stand-ins\n",
                         before - out.size());
        }
    }
    // port 5553 (12-04, off PS2Recomp step 3, groups C and D): the DMA library (sceDmaGetChan / Reset / PutEnv /
    // Send / SendN / Sync / Pause) and the GS library (sceGsResetGraph ... sceGsPutDrawEnv, 13) run hand-written: they
    // write the DMA / GS registers and call the kernel as the PS2 does, instead of PS2Recomp's stand-ins.
    // PS2X_5553_DMA_OFF=1 / PS2X_5553_GS_OFF=1: that group's stand-ins as before.
    {
        static const uint32_t kDma5553[] = {0x297330u, 0x297358u, 0x297438u, 0x297618u, 0x297680u, 0x297708u, 0x297748u};
        static const uint32_t kGs5553[] = {0x294450u, 0x2945F0u, 0x294708u, 0x294A80u, 0x294B40u, 0x294D28u, 0x294DC0u,
                                           0x2950D8u, 0x295218u, 0x2958A8u, 0x295A88u, 0x295AE8u, 0x295BB0u};
        // 5553b (Ally 12-04: with the GS library hand-written the game drew one frame and stopped before reading
        // the disc): the GS group is off unless PS2X_5553_GS=1; the GS library stays our own PC code (librw draws)
        const auto drop = [&](const uint32_t *b, const uint32_t *e, const char *env, const char *what)
        {
            const char *v = std::getenv(env);
            if (v && v[0] == '1')
                return;
            if (e == std::end(kGs5553))
            {
                const char *on = std::getenv("PS2X_5553_GS");
                if (!(on && on[0] == '1'))
                {
                    std::fprintf(stderr, "[decomp] port 5553b: the GS library stays the PC's (PS2X_5553_GS=1: hand-written)\n");
                    return;
                }
            }
            const size_t before = out.size();
            out.erase(std::remove_if(out.begin(), out.end(), [&](uint32_t a) { return std::find(b, e, a) != e; }), out.end());
            std::fprintf(stderr, "[decomp] port 5553: the %s library runs hand-written (%zu functions; %s=1: stand-ins)\n", what,
                         before - out.size(), env);
        };
        drop(std::begin(kDma5553), std::end(kDma5553), "PS2X_5553_DMA_OFF", "DMA");
        drop(std::begin(kGs5553), std::end(kGs5553), "PS2X_5553_GS_OFF", "GS");
    }
    std::sort(out.begin(), out.end());
    return out;
}

// port 5509: the game's thread bodies that wait in a loop for ever (the stream thread 0x312208 and its queue pump
// 0x2E9220, the memory card server 0x2F1888, the TTY thread 0x321EF8). A hand-written function that waits keeps
// its C frame on the host stack and the scheduler runs on top of it (waitInPlace), so a thread parked further out
// can only run again once the ones parked above it have returned; two such loops waiting for each other never do
// (with hand-written code on, the disc was never read). Until each guest thread gets its own host stack these
// stay recompiled (recompiled code waits by unwinding, so it keeps no frame). PS2X_5509_OFF=1: used anyway.
static const uint32_t kWaitLoops5509[] = {0x2E9220u, 0x2F1888u, 0x312208u, 0x321EF8u};
// port 5511: each scheduler step with hand-written code gets its own host stack (EeScheduler.cpp), so a waiting
// hand-written frame no longer holds up the threads waiting further out, and the 5509 loops are hand-written too.
// PS2X_5511_OFF=1: as before (nested on one stack, 5509 loops recompiled).
extern std::atomic<bool> g_ps2xFibers5511; // EeScheduler.cpp (port 5511)

// port 5546 (TEST ONLY, PS2X_5546=1): WHAT STILL NEEDS THE RECOMPILED CODE. Every table entry that isn't a
// hand-written function in use or one of the runtime's own stubs (5505) gets a counter in front of it: the first time
// the game reaches one, the log says which ("[decomp] port 5546: recompiled 0x.. (name) reached, ra .."), and the
// recompiled code still runs, so one run lists everything (the next step is taking the recompiled code out of the
// build). Every 30 s logs/recomp_used_5546.txt gets the whole list with hit counts.
// v2: one counter function for all entries (v1's 4096 numbered ones were used up at start: the table has ~169,000
// entries, most of them PS2Recomp's labels inside functions); it knows the entry by the pc it is entered at, which
// every way in (the dispatcher, call(), thread and interrupt starts) sets first.
namespace census5546
{
    std::unique_ptr<PS2Runtime::GameFunction[]> s_orig;
    std::unique_ptr<std::atomic<uint32_t>[]> s_hits;
    std::atomic<size_t> s_count{0};
    std::string nameAt(uint32_t addr);
    void tramp(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const uint32_t pc = ctx->pc;
        uint32_t slot = 0;
        const bool known = (pc & 3u) == 0u && pc >= g_gameFunctionTableBase && pc < g_gameFunctionTableEnd &&
                           (slot = (pc - g_gameFunctionTableBase) >> 2) < g_gameFunctionTableSlotCount &&
                           s_orig[slot] != nullptr;
        if (!known)
        {
            std::fprintf(stderr, "[decomp] port 5546: a watched entry was entered with pc %x (not one of them): stopping; run "
                                 "without PS2X_5546\n", pc);
            std::fflush(stderr);
            std::abort();
        }
        if (s_hits[slot].fetch_add(1, std::memory_order_relaxed) == 0u)
            std::fprintf(stderr, "[decomp] port 5546: recompiled 0x%x (%s) reached, ra %x\n", pc, nameAt(pc).c_str(),
                         ps2x_decomp::reg(ctx, 31));
        s_orig[slot](rdram, ctx, rt);
    }
    void writer()
    {
        for (;;)
        {
            std::this_thread::sleep_for(std::chrono::seconds(30));
            std::ofstream out(ps2xUserDir() + "logs/recomp_used_5546.txt");
            size_t used = 0;
            for (uint32_t i = 0; i < g_gameFunctionTableSlotCount; ++i)
                if (s_orig[i] && s_hits[i].load())
                    ++used;
            out << "# port 5546: recompiled entries reached (" << used << " of " << s_count.load() << " watched): address name hits\n";
            for (uint32_t i = 0; i < g_gameFunctionTableSlotCount; ++i)
                if (const uint32_t h = s_orig[i] ? s_hits[i].load() : 0u)
                {
                    char b[32];
                    const uint32_t addr = g_gameFunctionTableBase + i * 4u;
                    std::snprintf(b, sizeof(b), "0x%08x ", addr);
                    out << b << nameAt(addr) << " " << h << "\n";
                }
        }
    }
}

// port 5547: THE SYSCALL WRAPPERS' SECOND HALF. The game's library calls the kernel through two-instruction wrappers
// ("li v1, n; syscall" then "jr ra; nop": SleepThread 0x321240, SignalSema 0x321340, WaitSema 0x321360...). When the
// kernel call switches threads, the thread later goes on at the instruction after the syscall, so PS2Recomp made an
// entry there (0x321248, ...), and that piece was still recompiled code: the census (5546b, Ally 12-03 10:31 AM CT)
// found it the only recompiled code reached besides two misplaced entries. Here each "syscall; jr ra; nop" in the
// game gets its own native second half (back to ra), as the PS2 does. PS2X_5547_OFF=1: as before.
#ifdef PS2X_NO_RECOMPILED_5548
static constexpr bool kNoRecomp5548 = true; // port 5548: built without the recompiled code
#else
static constexpr bool kNoRecomp5548 = false;
#endif
static void resumeAfterSyscall5547(uint8_t *, R5900Context *ctx, PS2Runtime *)
{
    ctx->pc = ps2x_decomp::reg(ctx, 31); // jr ra (its delay slot is a nop)
}
static bool g_want5547 = false;
static size_t installSyscallResumes5547(const uint8_t *rdram)
{
    static const bool s_off = [] { const char *e = std::getenv("PS2X_5547_OFF"); return e && e[0] == '1'; }();
    if ((s_off && !kNoRecomp5548) || !rdram) // port 5548: always on without the recompiled code
        return 0;
    size_t n = 0;
    const uint32_t end = std::min<uint32_t>(g_gameFunctionTableEnd, PS2_RAM_SIZE - 12u);
    for (uint32_t a = g_gameFunctionTableBase; a + 12u <= end; a += 4u)
    {
        uint32_t w[3];
        std::memcpy(w, rdram + a, sizeof w);
        if (w[0] != 0x0000000Cu || w[1] != 0x03E00008u || w[2] != 0u) // syscall; jr ra; nop
            continue;
        uint32_t slot = 0;
#ifdef PS2X_NO_RECOMPILED_5548
        if (!tableSlot(a + 4u, slot)) // port 5548: the table has no labels inside functions: the slot is made here
            continue;
#else
        if (!tableSlot(a + 4u, slot) || !g_gameFunctionTable[slot])
            continue;
#endif
        g_gameFunctionTable[slot] = &resumeAfterSyscall5547;
        ++n;
    }
    return n;
}

static void once5547(const uint8_t *rdram)
{
    static std::once_flag s_once;
    if (!g_want5547)
        return;
    std::call_once(s_once, [&] {
        if (const size_t n = installSyscallResumes5547(rdram))
            std::fprintf(stderr, "[decomp] port 5547: %zu syscall wrappers go on after their syscall natively (not recompiled)\n", n);
    });
}

// At start (PS2Runtime::run, before the game thread): each hand-written function goes in the table.
void ps2xDecompInstall()
{
    static bool s_done = false;
    if (s_done)
        return;
    s_done = true;
    loadConfig();
    if (!g_cfg.useAll && g_cfg.use.empty())
    {
        // use = none: the function table is left exactly as the recompiler made it (no gates in front of the
        // recompiled functions either), so the game runs as the build without hand-written code would
        std::fprintf(stderr, "[decomp] use = none: no hand-written function installed (%zu built in)\n", entries().size());
        return;
    }
    loadFunctions();
    static const bool s_off5505 = []
    {
        const char *e = std::getenv("PS2X_5505_OFF");
        return e && e[0] == '1';
    }();
    const std::vector<uint32_t> stubbed = s_off5505 ? std::vector<uint32_t>() : stubbed5505();
    size_t stubSkipped = 0;
    static const bool s_off5509 = []
    {
        const char *e = std::getenv("PS2X_5509_OFF");
        return e && e[0] == '1';
    }();
    static const bool s_off5511 = []
    {
        const char *e = std::getenv("PS2X_5511_OFF");
        return e && e[0] == '1';
    }();
    size_t on = 0, checked = 0;
    uint64_t bytes = 0, bytesOn = 0;
    auto &es = entries();
    for (size_t i = 0; i < es.size(); ++i)
    {
        ps2x_decomp::Entry &e = *es[i];
        uint32_t slot = 0;
        if (!tableSlot(e.addr, slot) || !g_gameFunctionTable[slot])
        {
            std::fprintf(stderr, "[decomp] %s (0x%x, %s): no recompiled function there; not used\n", e.name, e.addr, e.file);
            continue;
        }
        if (std::binary_search(stubbed.begin(), stubbed.end(), e.addr))
        {
            ++stubSkipped; // port 5505: the runtime's own stand-in stays
            continue;
        }
        if (!kNoRecomp5548 && !s_off5509 && s_off5511 && std::find(std::begin(kWaitLoops5509), std::end(kWaitLoops5509), e.addr) != std::end(kWaitLoops5509))
        {
            std::fprintf(stderr, "[decomp] port 5509: %s (0x%x) loops waiting for ever: left recompiled\n", e.name, e.addr);
            continue;
        }
        bool dup = false;
        for (size_t j = 0; j < i; ++j)
            dup = dup || es[j]->addr == e.addr;
        if (dup)
        {
            std::fprintf(stderr, "[decomp] %s (0x%x, %s): a second hand-written one for that address; not used\n", e.name, e.addr, e.file);
            continue;
        }
        const uint32_t size = funcSize(e.addr);
        if (!g_funcs.empty() && !size)
            std::fprintf(stderr, "[decomp] %s (0x%x): not the start of a function in sho_functions.csv\n", e.name, e.addr);
        e.orig = g_gameFunctionTable[slot];
        g_gameFunctionTable[slot] = gates()[i];
        e.on = (g_cfg.useAll || listed(g_cfg.use, e)) && !listed(g_cfg.off, e);
        e.checksLeft = e.on && (e.flags & ps2x_decomp::Leaf) ? g_cfg.check : 0;
        bytes += size;
        if (e.on)
        {
            ++on;
            bytesOn += size;
        }
        if (e.checksLeft)
            ++checked;
    }
#ifdef PS2X_NO_RECOMPILED_5548
    if (false) // port 5548: no recompiled reference to run
#else
    if (trace5517().ref) // port 5517: the reference run: gates only, every function recompiled
#endif
    {
        for (ps2x_decomp::Entry *e : es)
        {
            e->on = false;
            e->checksLeft = 0;
        }
        on = checked = 0;
        bytesOn = 0;
        std::fprintf(stderr, "[decomp] port 5517: PS2X_5517_REF=1: every hand-written function off (recompiled reference)\n");
    }
    std::fprintf(stderr, "[decomp] hand-written functions: %zu (%llu bytes), %zu in use (%llu bytes, %.2f%% of %zu functions /"
                         " %llu bytes of game code), %zu checked for their first %d calls%s\n",
                 es.size(), static_cast<unsigned long long>(bytes), on, static_cast<unsigned long long>(bytesOn),
                 g_codeBytes ? 100.0 * static_cast<double>(bytesOn) / static_cast<double>(g_codeBytes) : 0.0, g_funcs.size(),
                 static_cast<unsigned long long>(g_codeBytes), checked, g_cfg.check,
                 g_funcs.empty() ? " (sho_functions.csv not found: no sizes)" : "");
    if (on && !s_off5511)
    {
        g_ps2xFibers5511.store(true, std::memory_order_relaxed);
        std::fprintf(stderr, "[decomp] port 5511: each game thread step runs on its own host stack (waits in place"
                             " don't hold up other threads; the 5509 thread loops are hand-written too). PS2X_5511_OFF=1: off\n");
    }
    if (stubSkipped)
        std::fprintf(stderr, "[decomp] port 5505: %zu hand-written library functions left to the runtime's stubs (PS2X_5505_OFF=1: used)\n",
                     stubSkipped);
    for (const ps2x_decomp::Entry *e : es)
        if (e->orig && ps2xDebugTools()) // port 6406: the list (one line a function) only with the debug tools
            std::fprintf(stderr, "[decomp]   0x%08x %-32s %s%s\n", e->addr, e->name, e->on ? "on" : "off",
                         e->checksLeft ? ", checked" : "");
    start6101(); // port 6101
    if (prof5510())
    {
        std::fprintf(stderr, "[decomp] port 5510: where-is-the-code sampler on (logs/decomp_where_5510.txt every 10 s)\n");
        std::thread(sampler5510).detach();
    }
    g_want5547 = on != 0; // port 5547: done at the first hand-written call (it needs the game's memory)
    if (const char *e = ps2xDebugEnv("PS2X_5546"); e && e[0] == '1') // port 5546 (test only; 6406: needs the debug tools)
    {
        std::vector<uint32_t> handled;
        for (const ps2x_decomp::Entry *x : es)
            if (x->on && x->orig)
                handled.push_back(x->addr);
        handled.insert(handled.end(), stubbed.begin(), stubbed.end());
        std::sort(handled.begin(), handled.end());
        const uint32_t slots = g_gameFunctionTableSlotCount;
        census5546::s_orig.reset(new PS2Runtime::GameFunction[slots]());
        census5546::s_hits.reset(new std::atomic<uint32_t>[slots]());
        size_t n = 0;
        for (uint32_t slot = 0; slot < slots; ++slot)
        {
            if (!g_gameFunctionTable[slot])
                continue;
            const uint32_t addr = g_gameFunctionTableBase + slot * 4u;
            if (std::binary_search(handled.begin(), handled.end(), addr))
                continue;
            census5546::s_orig[slot] = g_gameFunctionTable[slot];
            g_gameFunctionTable[slot] = &census5546::tramp;
            ++n;
        }
        census5546::s_count.store(n);
        std::fprintf(stderr, "[decomp] port 5546 v2: PS2X_5546=1: %zu recompiled entries watched; first use of each is logged, "
                             "the list goes to logs/recomp_used_5546.txt every 30 s\n", n);
        std::thread(census5546::writer).detach();
    }
    if (g_cfg.profile)
    {
        if (g_funcs.empty())
            std::fprintf(stderr, "[decomp] profile: needs sho_functions.csv (tools\\, next to the exe, or PS2X_FUNCTIONS): off\n");
        else
        {
            std::fprintf(stderr, "[decomp] profile on: logs/decomp_profile.txt every 30 s\n");
            std::thread(profileThread).detach();
        }
    }
}

// port 5546: the function list's name for an address (or "inside <name>+off" for PS2Recomp's mid-function entries)
std::string census5546::nameAt(uint32_t addr)
{
    if (const Func *f = funcAt(addr))
    {
        if (f->start == addr)
            return f->name;
        char b[96];
        std::snprintf(b, sizeof(b), "%s+0x%x", f->name.c_str(), addr - f->start);
        return b;
    }
    return "?";
}
