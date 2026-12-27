// ports 13100-13105: the game-side calls of the Extras page (new unlockables and modes). The settings and files are
// plain C (native/ps2x_ngplus_13100.c and the ones after it); this file only reads the game's memory and calls the
// game's own functions, as the game would, at the hooks below.
//   13100 the Extras page (its NEW GAME PLUS carry-over taken out again by 13105).
//   13101 DIFFICULTY: Burn_1268F8 (every loss of health): the amount scaled for NIGHTMARE.
//   13102 GAME MODE / BOSS RUSH: Setup_179FF8 (every zone change: ps2xBossRushOnSetup13102 in ps2_runtime.cpp, by
//         Level Select) and HandleLoadMenuEvent_1D2208 (a save loaded ends a run).
//   13103 SURVIVAL: CheckNearby_14B1E8 (a spawner: more monsters at a time) and Burn_1268F8 (Travis died: the run's end).
//   13105 UNLOCKABLES: the system save (saves\system.sav): ApplyTableEntry3388B8 / 3388F0, ApplySettingsAndOpen_1D2840,
//         LinkNamedPairs_1CF748, Startup4_1D1018 + its first zone 0x1CF978.
#include "ps2_runtime.h"
#include "runtime/ee_scheduler.h"
#include "runtime/ps2_memory.h"
#include "ps2_runtime_macros.h"
#include "native/ps2x_ngplus_13100.h" // port 13100
#include "native/ps2x_nightmare_13101.h" // port 13101
#include "native/ps2x_modes_13102.h" // port 13102
#include "native/ps2x_survival_13103.h" // port 13103
#include "native/ps2x_sysunlock_13105.h" // port 13105

#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <initializer_list>
#include <string>
#include <type_traits>
std::string ps2xExtrasSavePath13100(const char *file); // (port 13110: used above its definition)

void ps2xBossRushOnSetup13102(PS2Runtime *rt, uint8_t *rdram, R5900Context *ctx); // port 13102 (ps2_runtime.cpp)

std::string ps2xUserDir();             // ps2_runtime.cpp (0112)
extern thread_local int g_ps2xNoYield; // EeScheduler.cpp (0002)

bool ps2xRandoNewGameBlocksExtras13703(); // port 13703 (ps2x_rando_glue_13700.cpp): randomizer.ini says randomizer=1

namespace
{
    // --- registers and guest memory (as ps2x_save_list.cpp) ---
    uint32_t reg(const R5900Context *ctx, int n)
    {
        uint32_t v;
        std::memcpy(&v, &ctx->r[n], 4);
        return v;
    }
    void setReg(R5900Context *ctx, int n, uint32_t v)
    {
        const int64_t v64 = static_cast<int32_t>(v);
        std::memcpy(&ctx->r[n], &v64, 8);
    }
    uint8_t ld8(uint8_t *rdram, uint32_t a)
    {
        const uint8_t *p = getMemPtr(rdram, a);
        return p ? *p : 0u;
    }
    void st8(uint8_t *rdram, uint32_t a, uint8_t v)
    {
        if (uint8_t *p = getMemPtr(rdram, a))
            *p = v;
    }
    uint32_t ld32(uint8_t *rdram, uint32_t a)
    {
        return ld8(rdram, a) | static_cast<uint32_t>(ld8(rdram, a + 1)) << 8 | static_cast<uint32_t>(ld8(rdram, a + 2)) << 16 |
               static_cast<uint32_t>(ld8(rdram, a + 3)) << 24;
    }
    float ldf(uint8_t *rdram, uint32_t a)
    {
        const uint32_t b = ld32(rdram, a);
        float f;
        std::memcpy(&f, &b, 4);
        return f;
    }
    void st32(uint8_t *rdram, uint32_t a, uint32_t v) // port 13103
    {
        for (uint32_t i = 0; i < 4u; ++i)
            st8(rdram, a + i, static_cast<uint8_t>(v >> (8u * i)));
    }
    void ldBytes(uint8_t *rdram, uint32_t a, uint8_t *out, uint32_t n)
    {
        for (uint32_t i = 0; i < n; ++i)
            out[i] = ld8(rdram, a + i);
    }
    void stBytes(uint8_t *rdram, uint32_t a, const uint8_t *in, uint32_t n)
    {
        for (uint32_t i = 0; i < n; ++i)
            st8(rdram, a + i, in[i]);
    }
    // a guest string at a, at most n bytes
    std::string ldStr(uint8_t *rdram, uint32_t a, uint32_t n)
    {
        std::string s;
        for (uint32_t i = 0; i < n; ++i)
        {
            const char c = static_cast<char>(ld8(rdram, a + i));
            if (!c)
                break;
            s += c;
        }
        return s;
    }
    bool sameNoCase(const std::string &a, const std::string &b)
    {
        if (a.size() != b.size())
            return false;
        for (size_t i = 0; i < a.size(); ++i)
            if (std::tolower(static_cast<unsigned char>(a[i])) != std::tolower(static_cast<unsigned char>(b[i])))
                return false;
        return true;
    }

    // Calls a game function as a jal would (as ps2x_save_list.cpp's call): a0.. = args, returns v0; s0-s7 gp sp fp
    // ra come back as they were. The callee may wait (an item's model and textures read from the disc): the
    // scheduler then runs on top of this frame until the thread is back (EeScheduler::waitInPlace).
    uint32_t call(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, uint32_t fn, std::initializer_list<uint32_t> args = {})
    {
        static const uint32_t kBack = 0x00000008u;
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
        {
            const int noYield = g_ps2xNoYield;
            g_ps2xNoYield = 0; // the callee may wait in place
            struct Done
            {
                int n;
                ~Done() { g_ps2xNoYield = n; }
            } done{noYield};
            EeScheduler *ee = &rt->eeScheduler();
            const int threadId = ee->currentThreadId();
            const GuestThread *self = ee->currentThread();
            const size_t depth = self ? self->invocations.size() : 0u;
            bool first = true;
            for (;;)
            {
                try
                {
                    if (first)
                    {
                        first = false;
                        if (rt->dispatchGuestBranch(rdram, ctx, fn, from, kBack, PS2Runtime::GuestBranchKind::DirectCall, "extras 13100"))
                            break;
                    }
                    while (ctx->pc != kBack && ctx->pc != 0u && rt->hasFunction(ctx->pc))
                    {
                        if (self)
                            ee->waitInPlace(threadId, depth);
                        if (ctx->pc == kBack)
                            break;
                        rt->lookupFunction(ctx->pc)(rdram, ctx, rt);
                    }
                    if (ctx->pc != kBack)
                        std::fprintf(stderr, "[extras] a call to 0x%X didn't come back\n", fn);
                    break;
                }
                catch (const EeDispatcherTransfer &)
                {
                    if (!self)
                        throw;
                    ee->waitInPlace(threadId, depth);
                }
            }
        }
        const uint32_t v0 = reg(ctx, 2);
        for (int i = 0; i < 12; ++i)
            std::memcpy(&ctx->r[kKept[i]], &saved[i], sizeof saved[i]);
        ctx->pc = from;
        return v0;
    }

    // guest stack room while it lives
    struct Frame
    {
        R5900Context *ctx;
        uint32_t oldSp, base;
        Frame(R5900Context *c, uint32_t bytes) : ctx(c), oldSp(reg(c, 29))
        {
            base = (oldSp - ((bytes + 15u) & ~15u)) & ~15u;
            setReg(ctx, 29, base);
        }
        ~Frame() { setReg(ctx, 29, oldSp); }
        uint32_t at(uint32_t o) const { return base + o; }
    };

    std::filesystem::path savesDir13100()
    {
        for (const char *name : {"PS2X_SAVE_DIR", "PS2X_MC_ROOT"})
            if (const char *e = std::getenv(name); e && *e)
                return std::filesystem::path(e);
        return std::filesystem::path(ps2xUserDir()) / "gamedata" / "saves";
    }

    // ===================================================================== port 13105: UNLOCKABLES (system save)
    // port 13106: the Boss Rush hang (12-24, 674 build log: "BOSS RUSH over: Travis died at HOSPITAL (0 s)", then
    // the loading screen stuck): 13105's New Game hook called the game's functions BEFORE handing the new game's own
    // call on, and those calls left their own arguments in a0 / a1, so Call179FF8_6A0888 was handed index numbers
    // instead of the zone and entrance names (every New Game with 13105, not only Boss Rush). The argument registers
    // are now put back as they came.
    struct ArgRegs13106
    {
        R5900Context *ctx;
        std::remove_reference_t<decltype(ctx->r[0])> r[8];
        explicit ArgRegs13106(R5900Context *c) : ctx(c)
        {
            for (int i = 0; i < 8; ++i)
                std::memcpy(&r[i], &ctx->r[4 + i], sizeof r[i]);
        }
        void put() const
        {
            for (int i = 0; i < 8; ++i)
                std::memcpy(&ctx->r[4 + i], &r[i], sizeof r[i]);
        }
        ~ArgRegs13106() { put(); }
    };

    // (replaces 13100's NEW GAME PLUS carry-over: 12-24 "Drop it but keep unlockables as a separate system save
    // file"; "We also need to ability to start without the unlockables as well")
    Ps2xSys13105 g_sys13105;
    bool g_sysRead13105 = false;
    std::string sysPath13105() { return (savesDir13100() / "system.sav").string(); }
    Ps2xSys13105 &sys13105()
    {
        if (!g_sysRead13105)
        {
            g_sysRead13105 = true;
            const bool had = ps2xSys13105Load(sysPath13105().c_str(), &g_sys13105) != 0;
            std::fprintf(stderr, "[extras] port 13105: system save %s: %s (%d accolades, %d unlockables, finished %d times)\n",
                         sysPath13105().c_str(), had ? "read" : "none yet", ps2xSys13105Count(&g_sys13105, 0),
                         ps2xSys13105Count(&g_sys13105, 1), g_sys13105.cleared);
        }
        return g_sys13105;
    }
    void sysWrite13105()
    {
        std::error_code ec;
        std::filesystem::create_directories(savesDir13100(), ec);
        if (!ps2xSys13105Save(sysPath13105().c_str(), &sys13105()))
            std::fprintf(stderr, "[extras] port 13105: system save %s NOT written\n", sysPath13105().c_str());
    }

    PS2Runtime::GameFunction g_prevAcc13105 = nullptr;   // ApplyTableEntry3388B8(index, value): an accolade set
    PS2Runtime::GameFunction g_prevUnl13105 = nullptr;   // ApplyTableEntry3388F0(index, value): an unlockable set
    PS2Runtime::GameFunction g_prevApply13105 = nullptr; // ApplySettingsAndOpen_1D2840: the cleared save is written
    PS2Runtime::GameFunction g_prevLink13105 = nullptr;  // LinkNamedPairs_1CF748: a cleared save starts its new game
    PS2Runtime::GameFunction g_prevStart13105 = nullptr; // Startup4_1D1018: New Game
    PS2Runtime::GameFunction g_prevFirst13105 = nullptr; // Call179FF8_6A0888 (0x1CF978): the new game's first zone
    bool g_inStart13105 = false;
    bool g_pushing13105 = false; // our own store writes (not noted again)

    void noteHook13105(int table, uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const int index = static_cast<int>(reg(ctx, 4)), value = static_cast<int>(reg(ctx, 5));
        (table == 0 ? g_prevAcc13105 : g_prevUnl13105)(rdram, ctx, rt);
        if (!g_pushing13105 && ps2xSys13105Note(&sys13105(), table, index, value))
        {
            sysWrite13105();
            std::fprintf(stderr, "[extras] port 13105: %s %d earned (value %d): kept in the system save\n",
                         table == 0 ? "accolade" : "unlockable", index, value);
        }
    }
    void accHook13105(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt) { noteHook13105(0, rdram, ctx, rt); }
    void unlHook13105(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt) { noteHook13105(1, rdram, ctx, rt); }

    // the cleared save is written: everything the game holds now goes into the system save too
    void applyHook13105(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        // port 13106: the game's own arguments (a0 .. t3) kept over our calls (call() keeps only s0-s7, gp, sp, fp, ra)
        ArgRegs13106 keep(ctx);
        Ps2xSys13105 &s = sys13105();
        int changed = 0;
        for (int i = 0; i < SYS13105_ACC; ++i)
            changed += ps2xSys13105Note(&s, 0, i, static_cast<int>(call(rdram, ctx, rt, 0x17E5F0u, {static_cast<uint32_t>(i)})));
        for (int i = 0; i < SYS13105_UNL; ++i)
            changed += ps2xSys13105Note(&s, 1, i, static_cast<int>(call(rdram, ctx, rt, 0x17E820u, {static_cast<uint32_t>(i)})));
        const int finished = static_cast<int>(ldf(rdram, 0x6BF9A0u + 9u * 4u)); // stat 9, GamesCompleted
        if (finished > s.cleared)
        {
            s.cleared = finished;
            ++changed;
        }
        sysWrite13105();
        std::fprintf(stderr, "[extras] port 13105: the cleared save is written: system save has %d accolades, %d unlockables, "
                             "finished %d times (%d new)\n",
                     ps2xSys13105Count(&s, 0), ps2xSys13105Count(&s, 1), s.cleared, changed);
        keep.put(); // port 13106: the game's own arguments back before its own function runs
        g_prevApply13105(rdram, ctx, rt);
    }

    // the system save's values into the game data (each only when higher), as the game sets them
    void pushStore13105(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, bool unlockables, int *acc, int *unl)
    {
        const Ps2xSys13105 &s = sys13105();
        g_pushing13105 = true;
        for (int i = 0; i < SYS13105_ACC; ++i)
            if (s.acc[i] != 0 && static_cast<int>(call(rdram, ctx, rt, 0x17E5F0u, {static_cast<uint32_t>(i)})) < s.acc[i])
            {
                call(rdram, ctx, rt, 0x17E668u, {static_cast<uint32_t>(i), static_cast<uint32_t>(s.acc[i])});
                ++*acc;
            }
        if (unlockables)
            for (int i = 0; i < SYS13105_UNL; ++i)
                if (s.unl[i] != 0 && static_cast<int>(call(rdram, ctx, rt, 0x17E820u, {static_cast<uint32_t>(i)})) < s.unl[i])
                {
                    call(rdram, ctx, rt, 0x17E898u, {static_cast<uint32_t>(i), static_cast<uint32_t>(s.unl[i])});
                    ++*unl;
                }
        g_pushing13105 = false;
    }

    // LinkNamedPairs_1CF748's loop: each unlockable set in the game data with its item's two names is handed over
    // (port 13703: none in a New Game the randomizer is on for; RANDOMIZER UNLOCKABLES can lay them in the world)
    int giveExtras13105(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        int given = 0;
        for (uint32_t i = 0; i < SYS13105_UNL; ++i)
        {
            if (call(rdram, ctx, rt, 0x17E820u, {i}) == 0u)
                continue;
            const uint32_t p = call(rdram, ctx, rt, 0x180740u, {i}); // FindById3389EC
            if (p == 0u)
                continue;
            const uint32_t a = ld32(rdram, p + 0x44u), b = ld32(rdram, p + 0x48u);
            if (a == 0u || b == 0u || ld8(rdram, a) == 0 || ld8(rdram, b) == 0)
                continue;
            call(rdram, ctx, rt, 0x18DBA8u, {ld32(rdram, 0x338B2Cu), a, b, 1u, 0u}); // SpawnNamed_18DBA8
            ++given;
        }
        return given;
    }

    // a cleared save starts its new game: ON = the system save's extras join the save's own; OFF = none handed over
    // (the game's own call to Setup_179FF8 for IntroRoad still made)
    void linkHook13105(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        int acc = 0, unl = 0;
        const bool on = ps2xNgp13100Enabled() != 0 && !ps2xRandoNewGameBlocksExtras13703(); // port 13703: not in a randomized game
        pushStore13105(rdram, ctx, rt, on, &acc, &unl);
        if (on)
        {
            std::fprintf(stderr, "[extras] port 13105: cleared save started with UNLOCKABLES ON: %d accolades and %d unlockables "
                                 "added from the system save; the game hands over its extras\n", acc, unl);
            g_prevLink13105(rdram, ctx, rt);
            return;
        }
        const uint32_t ra = reg(ctx, 31);
        call(rdram, ctx, rt, 0x179FF8u, {ld32(rdram, 0x33870Cu), 0x6A0888u, 0u, 0u, 0x3399D8u, 0x3399F0u, 0u});
        std::fprintf(stderr, "[extras] port 13105: cleared save started with UNLOCKABLES OFF: no extras handed over\n");
        ctx->pc = ra;
    }

    void startHook13105(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        g_inStart13105 = true;
        g_prevStart13105(rdram, ctx, rt);
        g_inStart13105 = false;
    }

    // New Game's first zone (after the game data was reset): ON = everything earned in any save handed over first
    void firstHook13105(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        if (g_inStart13105)
        {
            g_inStart13105 = false; // once
            ArgRegs13106 keep(ctx); // port 13106: the zone and entrance (a0 / a1) the new game asked for survive our calls
            int acc = 0, unl = 0;
            const bool on = ps2xNgp13100Enabled() != 0 && !ps2xRandoNewGameBlocksExtras13703(); // port 13703: not in a randomized game
            pushStore13105(rdram, ctx, rt, on, &acc, &unl);
            const int given = on ? giveExtras13105(rdram, ctx, rt) : 0;
            std::fprintf(stderr, "[extras] port 13105: New Game with UNLOCKABLES %s: %d accolades and %d unlockables from the "
                                 "system save, %d extras handed over\n", on ? "ON" : "OFF", acc, unl, given);
        }
        g_prevFirst13105(rdram, ctx, rt);
    }

    // ===================================================================== port 13114: HARD's numbers
    // (12-25: "hard will make it harder by adding more enemy spawns. Bosses I say 150% health 125% damage. Enemies
    // will have 125% more health and deal 110% damage"; read as 1.25x health). On HARD and every EXTREME (13101's
    // NIGHTMARE level) in place of NIGHTMARE's 2x / 0.5x, all through Burn_1268F8 (every loss of health, a monster's
    // through TakeDamage_12AEB8 after its stage cap): a monster loses 1 / 1.5 of the amount in a boss room (150%
    // health) and 1 / 1.25 elsewhere (125%); Travis loses 1.25x in a boss room (the boss's 125% damage) and 1.1x
    // elsewhere (110%). Boss rooms = the zones of LEVEL SELECT's six boss jumps (kLsAreas: HO_1_KauffmansOffice_D,
    // SA_1_MommasRoom_D, TH_1_Cave_D, MO_1_Kitchen, MO_1_Room500_D, EG_Cult), the zone being the last one Setup_179FF8
    // was asked for. More monsters: the street spawners (CRecyclerSpawner, CheckNearby_14B1E8) may have 4 out at a time
    // instead of 3 (the same count trick as SURVIVAL). PS2X_13114_OFF=1: NIGHTMARE's 2x / 0.5x and 3 at a time
    bool hard13114On()
    {
        static const bool on = [] { const char *e = std::getenv("PS2X_13114_OFF"); return !(e && *e == '1'); }();
        return on;
    }
    constexpr uint32_t kHardCap13114 = 4u;
    int (*g_level13115)() = nullptr; // port 13115: the game's difficulty (set at install; 0 NORMAL, 1 HARD, 2+ EXTREME)
    int lvl13114() { return g_level13115 ? g_level13115() : (ps2xDiff13101Level() != kDiff13101Normal ? 1 : 0); }
    bool g_bossZone13114 = false;
    PS2Runtime::GameFunction g_prevSetup13114 = nullptr;  // Setup_179FF8(world, zone a1, entrance a2, ...)
    PS2Runtime::GameFunction g_prevNearby13114 = nullptr; // CheckNearby_14B1E8(spawner)
    void setupHook13114(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const uint32_t name = reg(ctx, 5);
        if (name != 0u)
        {
            static const char *const kBoss[] = {"ho_1_kauffmansoffice_d", "sa_1_mommasroom_d", "th_1_cave_d", "mo_1_kitchen", "mo_1_room500_d", "eg_cult"};
            std::string z = ldStr(rdram, name, 64u);
            for (char &c : z)
                c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            bool boss = false;
            for (const char *b : kBoss)
                boss = boss || z == b;
            if (boss != g_bossZone13114 && ps2xDiff13101Level() != kDiff13101Normal)
                std::fprintf(stderr, "[extras] port 13114: HARD: %s (%s)\n", boss ? "a boss room: bosses 150% health, 125% damage" : "out of the boss room", z.c_str());
            g_bossZone13114 = boss;
        }
        g_prevSetup13114(rdram, ctx, rt);
    }
    void nearbyHook13114(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const uint32_t state = ld32(rdram, 0x3390A0u);
        uint32_t lowered = 0u;
        if (state != 0u && ps2xDiff13101Level() != kDiff13101Normal && !ps2xSurv13103Active())
        {
            const uint32_t out = ld32(rdram, state + 8u);
            const uint32_t cap = lvl13114() >= 2 ? 2u * kHardCap13114 : kHardCap13114; // port 13115: EXTREME: double HARD's
            if (out >= kHardCap13114 - 1u && out < cap) // the game's limit (3) reached: seen as 2, so one more may come
            {
                lowered = out - (kHardCap13114 - 2u);
                st32(rdram, state + 8u, out - lowered);
            }
        }
        g_prevNearby13114(rdram, ctx, rt);
        if (lowered != 0u)
            st32(rdram, state + 8u, ld32(rdram, state + 8u) + lowered);
    }

    // ===================================================================== port 13101: DIFFICULTY
    constexpr uint32_t kPlayer13101 = 0x6F895Cu; // the player (Addr6F8948_1D8030's +0x14, set by ConstructPlayer_12C3B0)
    PS2Runtime::GameFunction g_prevBurn13101 = nullptr; // Burn_1268F8(character, f12 = amount)
    void burnHook13101(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const float amount = ctx->f[12];
        if (amount > 0.0f && ps2xDiff13101Level() != kDiff13101Normal)
        {
            const bool player = reg(ctx, 4) == ld32(rdram, kPlayer13101);
            ctx->f[12] = amount * ps2xDiff13101Factor(player ? 1 : 0);
            if (hard13114On()) // port 13114: HARD's numbers (boss room or not)
                ctx->f[12] = amount * (player ? (g_bossZone13114 ? (lvl13114() >= 2 ? 1.35f : 1.25f) : 1.1f) // (port 13115: EXTREME bosses 135%)
                                              : (g_bossZone13114 ? 1.0f / 1.5f : 1.0f / 1.25f));
            // port 13118 (12-25 card: EXTREME 2 .. 10 get harder): each EXTREME level above 1 adds 10% to the
            // monsters' and bosses' health and damage (EXTREME k: x (1 + 0.1 (k - 1)), EXTREME 10 +90%) on top of
            // 13114 / 13115's numbers. PS2X_13118_OFF=1: every EXTREME as EXTREME 1
            static const bool on13118 = [] { const char *e = std::getenv("PS2X_13118_OFF"); return !(e && *e == '1'); }();
            if (hard13114On() && on13118 && lvl13114() >= 3)
            {
                const float s = 1.0f + 0.1f * static_cast<float>(std::min(lvl13114(), 11) - 2);
                ctx->f[12] *= player ? s : 1.0f / s;
            }
            static int s_said = 0;
            if (s_said < 6)
            {
                ++s_said;
                std::fprintf(stderr, "[extras] port %s: %s loses %.2f instead of %.2f%s\n", hard13114On() ? "13114: HARD" : "13101: NIGHTMARE",
                             player ? "the player" : "a monster", ctx->f[12], amount, hard13114On() && g_bossZone13114 ? " (boss room)" : "");
            }
        }
        g_prevBurn13101(rdram, ctx, rt);
    }
}


    // ===================================================================== port 13102: BOSS RUSH
    PS2Runtime::GameFunction g_prevSetup13102 = nullptr; // Setup_179FF8(world, zone, entrance, ...)
    PS2Runtime::GameFunction g_prevLoad13102 = nullptr;  // HandleLoadMenuEvent_1D2208(menu, event, extra)
    void setupHook13102(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        ps2xBossRushOnSetup13102(rt, rdram, ctx);
        g_prevSetup13102(rdram, ctx, rt);
    }
    void loadHook13102(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const uint32_t ev = reg(ctx, 5);
        if (ps2xRush13102Active() && ev != 0u && ld32(rdram, ev) == 13u) // event 13: a save is loaded
        {
            ps2xRush13102End();
            std::fprintf(stderr, "[extras] port 13102: BOSS RUSH given up (a save was loaded)\n");
        }
        if (ps2xSurv13103Active() && ev != 0u && ld32(rdram, ev) == 13u) // port 13103
        {
            ps2xSurv13103End();
            std::fprintf(stderr, "[extras] port 13103: SURVIVAL given up (a save was loaded)\n");
        }
        g_prevLoad13102(rdram, ctx, rt);
    }

    // port 13113 (12-25: "New Game -> Difficulty Selection(Normal and Hard aka nightmare)"; "instead extreme
    // appears and you can select which extreme per extreme you beat up until 10"). The difficulty a game was started
    // on is kept in its own save: the switch store's DataTriggers section (saved with the story switches), key
    // ps2xDifficulty = level + 1 (0 = not set: a save from before), written at New Game (Call179FF8_6A0888: the level
    // picked on the DIFFICULTY step, else 13101's) and when a cleared save starts its new game (LinkNamedPairs_1CF748:
    // 13101's), read back at every zone change (Setup_179FF8: a loaded save gets its own difficulty back). Finishing
    // the game (HandleMessage_17C868, the game-finished message) on HARD unlocks EXTREME 1 and on EXTREME k unlocks
    // k + 1, up to 10, in the system save. The key and the word live in the runtime's scratch at 0xFFE80 / 0xFFEF8
    // (13102's key room; never in use at the same time). Every call keeps the game's a0 .. t3
    int g_diffNow13113 = -1;
    PS2Runtime::GameFunction g_prevFirst13113 = nullptr; // Call179FF8_6A0888 (0x1CF978): New Game's first zone
    PS2Runtime::GameFunction g_prevLink13113 = nullptr;  // LinkNamedPairs_1CF748: a cleared save starts its new game
    PS2Runtime::GameFunction g_prevSetup13113 = nullptr; // Setup_179FF8: a zone change
    PS2Runtime::GameFunction g_prevDone13113 = nullptr;  // HandleMessage_17C868: the game finished
    constexpr uint32_t kDiffKey13113 = 0xFFE80u, kDiffWord13113 = 0xFFEF8u;
    uint32_t diffSection13113(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, bool make)
    {
        const char key[] = "ps2xDifficulty";
        stBytes(rdram, kDiffKey13113, reinterpret_cast<const uint8_t *>(key), sizeof key);
        const uint32_t db = call(rdram, ctx, rt, 0x1F48D0u, {});
        return db != 0u ? call(rdram, ctx, rt, 0x1F4F58u, {db, 0x6944C0u, make ? 1u : 0u}) : 0u; // "DataTriggers"
    }
    int diffRead13113(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt) // -1 = not in this save
    {
        const uint32_t sec = diffSection13113(rdram, ctx, rt, false);
        if (sec == 0u)
            return -1;
        st32(rdram, kDiffWord13113, 0u);
        const uint32_t found = call(rdram, ctx, rt, 0x1F4D20u, {sec, kDiffKey13113, kDiffWord13113});
        const int v = found != 0u ? static_cast<int>(ld32(rdram, kDiffWord13113)) : 0;
        return v >= 1 && v <= 12 ? v - 1 : -1;
    }
    void diffWrite13113(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, int level)
    {
        const uint32_t sec = diffSection13113(rdram, ctx, rt, true);
        if (sec != 0u)
            call(rdram, ctx, rt, 0x1F4BB8u, {sec, kDiffKey13113, static_cast<uint32_t>(level + 1)});
        g_diffNow13113 = level;
    }
    const char *diffName13113(int level, char *buf, size_t n)
    {
        if (level <= 0)
            return "NORMAL";
        if (level == 1)
            return "HARD";
        std::snprintf(buf, n, "EXTREME %d", level - 1);
        return buf;
    }
    void firstHook13113(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        {
            ArgRegs13106 keep(ctx);
            int level = ps2xDiff13113Pick();
            if (level < 0 || level > 1 + sys13105().extreme)
                level = ps2xDiff13101Level() != kDiff13101Normal ? 1 : 0;
            ps2xDiff13113SetPick(-1); // used once: a later start that skips the step (LEVEL SELECT, a test run) gets 13101's
            diffWrite13113(rdram, ctx, rt, level);
            char b[16];
            std::fprintf(stderr, "[extras] port 13113: New Game on %s (kept in the save)\n", diffName13113(level, b, sizeof b));
        }
        g_prevFirst13113(rdram, ctx, rt);
    }
    void linkHook13113(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        {
            ArgRegs13106 keep(ctx);
            diffWrite13113(rdram, ctx, rt, ps2xDiff13101Level() != kDiff13101Normal ? 1 : 0);
        }
        g_prevLink13113(rdram, ctx, rt);
    }
    void setupHook13113(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        {
            ArgRegs13106 keep(ctx);
            const int level = diffRead13113(rdram, ctx, rt);
            if (level >= 0 && level != g_diffNow13113)
            {
                ps2xDiff13101SetLevel(level >= 1 ? kDiff13101Nightmare : kDiff13101Normal); // the save's own difficulty (not written to the ini)
                char b[16];
                std::fprintf(stderr, "[extras] port 13113: this game is on %s (from its save)\n", diffName13113(level, b, sizeof b));
            }
            g_diffNow13113 = level;
        }
        g_prevSetup13113(rdram, ctx, rt);
    }
    void doneHook13113(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const uint32_t msg = reg(ctx, 5);
        const bool done = msg != 0u && ld32(rdram, msg) == ld32(rdram, 0x6BF928u);
        int level = -1;
        if (done)
        {
            ArgRegs13106 keep(ctx);
            level = diffRead13113(rdram, ctx, rt);
        }
        g_prevDone13113(rdram, ctx, rt);
        if (done && level >= 1 && ps2xMode13102() == kMode13102Normal)
        {
            Ps2xSys13105 &s = sys13105();
            const int unlock = std::min(level, 10); // HARD (1) -> EXTREME 1, EXTREME k (1 + k) -> k + 1
            char b[16];
            if (unlock > s.extreme)
            {
                s.extreme = unlock;
                sysWrite13105();
                std::fprintf(stderr, "[extras] port 13113: finished on %s: EXTREME %d unlocked\n", diffName13113(level, b, sizeof b), unlock);
            }
            else
                std::fprintf(stderr, "[extras] port 13113: finished on %s (EXTREME 1 .. %d already unlocked)\n", diffName13113(level, b, sizeof b), s.extreme);
        }
    }

    // ===================================================================== port 13115: EXTREME and healing items
    // (12-25: "Extreme will double the number of spawns exactly. First extreme keeps it as hard as hard is with
    // only a small boost to bosses being at 150% health and 135% damage"; "Hard should have less healing items as well
    // so as extreme than normal"). The game's difficulty = 13113's level of the game being played (its save), else
    // 13101's. EXTREME (every level for now): bosses deal 135% (13114's burn numbers otherwise), the street spawners
    // may have 8 out at a time (HARD's 4 doubled, 13114's hook), and every one-time spawn (CGenericSpawner's spawn,
    // CallWithFields50_149D30: one entry on the spawn queue AddRecord_1497A0, made by FlushQueue_149500) is queued
    // twice, outside the boss rooms (13114's list: no second boss). Healing items (pickups whose name key, def+0x50,
    // names HealthDrink, HealthKit, Ampoule or EnergyDrink) placed in a room (SetupItem_191B50) are left out by a fixed
    // rule on their own instance name (item+0xC0, FNV-1a): HARD leaves out 1 in 3, EXTREME 1 in 2, the same ones every
    // time; a left-out one is treated as already picked up (the game's own early return). LEVEL SELECT's and the
    // cleared save's given items are not pickups (untouched). PS2X_13115_OFF=1: EXTREME as HARD, every healing item
    bool ext13115On()
    {
        static const bool on = [] { const char *e = std::getenv("PS2X_13115_OFF"); return !(e && *e == '1'); }();
        return on;
    }
    int level13115()
    {
        if (g_diffNow13113 >= 0 && ps2xDiff13113On())
            return g_diffNow13113;
        return ps2xDiff13101Level() != kDiff13101Normal ? 1 : 0;
    }
    PS2Runtime::GameFunction g_prevSpawn13115 = nullptr; // CallWithFields50_149D30(spawner): a one-time spawn queued
    PS2Runtime::GameFunction g_prevItem13115 = nullptr;  // SetupItem_191B50(item): a pickup placed in its room
    void spawnHook13115(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const uint32_t obj = reg(ctx, 4);
        const bool twice = level13115() >= 2 && !g_bossZone13114 && !ps2xSurv13103Active() && !ps2xRush13102Active() && obj != 0u;
        R5900Context keep = *ctx;
        g_prevSpawn13115(rdram, ctx, rt);
        if (!twice)
            return;
        const uint32_t pc = ctx->pc;
        const __m128i v0 = ctx->r[2];
        *ctx = keep; // the same call again: a second entry on the queue
        g_prevSpawn13115(rdram, ctx, rt);
        ctx->pc = pc;
        ctx->r[2] = v0;
        static int s_said = 0;
        if (s_said < 4)
        {
            ++s_said;
            std::fprintf(stderr, "[extras] port 13115: EXTREME: a one-time spawn queued twice (%s)\n", ldStr(rdram, ld32(rdram, obj + 0x54u), 48u).c_str());
        }
    }
    void itemHook13115(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const int level = level13115();
        const uint32_t item = reg(ctx, 4);
        if (level >= 1 && item != 0u)
        {
            const uint32_t def = ld32(rdram, item + 0xC8u), inst = ld32(rdram, item + 0xC0u);
            std::string key = def != 0u ? ldStr(rdram, ld32(rdram, def + 0x50u), 64u) : std::string();
            for (char &c : key)
                c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            const bool heal = key.find("healthdrink") != std::string::npos || key.find("healthkit") != std::string::npos ||
                              key.find("ampoule") != std::string::npos || key.find("energydrink") != std::string::npos;
            if (heal && inst != 0u)
            {
                const std::string name = ldStr(rdram, inst, 64u);
                uint32_t h = 2166136261u;
                for (char c : name)
                    h = (h ^ static_cast<uint8_t>(std::tolower(static_cast<unsigned char>(c)))) * 16777619u;
                const bool out = level >= 2 ? (h % 2u) == 0u : (h % 3u) == 0u;
                if (out)
                {
                    std::fprintf(stderr, "[extras] port 13115: %s: healing item %s left out\n", level >= 2 ? "EXTREME" : "HARD", name.c_str());
                    ctx->r[2] = _mm_set_epi64x(0, 1);
                    ctx->pc = reg(ctx, 31);
                    return;
                }
            }
        }
        g_prevItem13115(rdram, ctx, rt);
    }

    // port 13112 (12-25: "100+ is the butcher ending, only    // port 13112 (12-25: "100+ is the butcher ending, only if you have beaten the game before. ie. have a beaten
    // game system save file"; "also allow the bad ending to happen from when a beaten system save happens. With
    // unlockables on."). The ending is picked by CEndingMovieRelay's HandleMessage_16A8C0 (EG_Cult, its chooseFMV
    // message, the id at obj+0x44): the butcher ending when stat 9 (GamesCompleted) is at least 1 and the kills
    // (stats 0 + 1 + 2) reach its count (obj+0x74), else the normal one. With UNLOCKABLES ON and the system save
    // beaten, stat 9 reads 1 for that one call (put back after it). And a finished game (HandleMessage_17C868's message
    // at 0x6BF928) now marks the system save beaten at once, saved or not. PS2X_13112_OFF=1: as before
    PS2Runtime::GameFunction g_prevEnding13112 = nullptr; // HandleMessage_16A8C0(obj, msg)
    PS2Runtime::GameFunction g_prevDone13112 = nullptr;   // HandleMessage_17C868(obj, msg)
    void endingHook13112(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const uint32_t obj = reg(ctx, 4), msg = reg(ctx, 5);
        constexpr uint32_t kStat9 = 0x6BF9A0u + 9u * 4u;
        const float was = ldf(rdram, kStat9);
        const bool lend = obj != 0u && msg != 0u && ld32(rdram, msg) == ld32(rdram, obj + 0x44u) && !(was >= 1.0f) &&
                          ps2xNgp13100Enabled() != 0 && ps2xSysBeaten13112() != 0;
        if (lend)
        {
            const float one = 1.0f;
            uint32_t bits = 0;
            std::memcpy(&bits, &one, 4);
            st32(rdram, kStat9, bits);
            std::fprintf(stderr, "[extras] port 13112: the ending is picked as after a finished game (system save beaten, UNLOCKABLES ON; kills %.0f)\n",
                         static_cast<double>(ldf(rdram, 0x6BF9A0u)) + ldf(rdram, 0x6BF9A4u) + ldf(rdram, 0x6BF9A8u));
        }
        g_prevEnding13112(rdram, ctx, rt);
        if (lend)
        {
            uint32_t bits = 0;
            std::memcpy(&bits, &was, 4);
            st32(rdram, kStat9, bits);
        }
    }
    void doneHook13112(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const uint32_t msg = reg(ctx, 5);
        const bool done = msg != 0u && ld32(rdram, msg) == ld32(rdram, 0x6BF928u);
        g_prevDone13112(rdram, ctx, rt);
        if (done)
        {
            Ps2xSys13105 &s = sys13105();
            const int finished = static_cast<int>(ldf(rdram, 0x6BF9A0u + 9u * 4u));
            const int now = finished > s.cleared ? finished : s.cleared + (finished > 0 ? 0 : 1);
            if (now != s.cleared)
            {
                s.cleared = now;
                sysWrite13105();
                std::fprintf(stderr, "[extras] port 13112: game finished: the system save now says beaten (%d times)\n", s.cleared);
            }
        }
    }
    // port 13110 (12-25 701 log: the last fight beaten, the ending, credits and ratings shown, then at the main
    // menu "BOSS RUSH given up at THE LAST FIGHT (... 544 s)": the last boss is never left through a door, so the run
    // was never counted as done). The game counts a finished game in HandleMessage_17C868 with the message id held at
    // 0x6BF928 (stat 9, GamesCompleted, +1): with BOSS RUSH at its last stage that is the run done (time kept, best
    // time file). Only reads a1. PS2X_13110_OFF=1: as before
    PS2Runtime::GameFunction g_prevDone13110 = nullptr;
    void doneHook13110(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const uint32_t msg = reg(ctx, 5);
        if (msg != 0u && ps2xRush13102Active() && ps2xRush13102Stage() == ps2xRush13102Count() - 1 &&
            ld32(rdram, msg) == ld32(rdram, 0x6BF928u))
        {
            double took = 0.0;
            if (ps2xRush13102Advance(&took) < 0)
            {
                const std::string best = ps2xExtrasSavePath13100("bossrush_best.txt");
                const int isBest = ps2xRush13102KeepBest(best.c_str(), took);
                std::fprintf(stderr, "[extras] port 13110: BOSS RUSH done in %.1f s%s (the game is finished)\n", took, isBest ? ", a new best" : "");
            }
        }
        g_prevDone13110(rdram, ctx, rt);
    }
    // port 13107: back at the main menu (its movie \MOVIES\M\MENUW.PSS starting, as 5104 finds it): a BOSS RUSH or
    // SURVIVAL run going is given up, so its clock stops. StartMovie_1821A0(name, ...): only reads a0
    PS2Runtime::GameFunction g_prevMovie13107 = nullptr;
    void movieHook13107(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const uint32_t a = reg(ctx, 4);
        if (a != 0u && (ps2xRush13102Active() || ps2xSurv13103Active()) && ps2xRush13107MenuMovie(ldStr(rdram, a, 128u).c_str()))
        {
            if (ps2xRush13102Active())
            {
                std::fprintf(stderr, "[extras] port 13107: BOSS RUSH given up at %s (back at the main menu, %.0f s)\n",
                             ps2xRush13102Name(ps2xRush13102Stage()), ps2xRush13102Seconds());
                ps2xRush13102End();
            }
            if (ps2xSurv13103Active())
            {
                std::fprintf(stderr, "[extras] port 13107: SURVIVAL given up (back at the main menu, %.0f s)\n", ps2xSurv13103Seconds());
                ps2xSurv13103End();
            }
        }
        g_prevMovie13107(rdram, ctx, rt);
    }
namespace
{
    // ===================================================================== port 13103: SURVIVAL
    PS2Runtime::GameFunction g_prevNearby13103 = nullptr; // CheckNearby_14B1E8(spawner)
    PS2Runtime::GameFunction g_prevBurn13103 = nullptr;   // Burn_1268F8(character, f12)
    double kills13103(uint8_t *rdram) { return static_cast<double>(ldf(rdram, 0x6BF9A0u)) + ldf(rdram, 0x6BF9A4u) + ldf(rdram, 0x6BF9A8u); }
    // the game lets a spawner send a monster while GetGlobal_1A47B0()->+8 (the monsters out) is below 3: with more
    // allowed, the count it sees is lowered for the one call (to 2) and put back after (by the same amount, so a
    // monster sent or taken back in the call still counts)
    void nearbyHook13103(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        if (!ps2xSurv13103Active())
        {
            g_prevNearby13103(rdram, ctx, rt);
            return;
        }
        ps2xSurv13103SeeKills(kills13103(rdram));
        const uint32_t state = ld32(rdram, 0x3390A0u);
        const uint32_t cap = static_cast<uint32_t>(ps2xSurv13103Cap());
        uint32_t lowered = 0u;
        if (state != 0u)
        {
            const uint32_t out = ld32(rdram, state + 8u);
            if (out >= SURV13103_GAME_CAP && out < cap)
            {
                lowered = out - (SURV13103_GAME_CAP - 1u);
                st32(rdram, state + 8u, out - lowered);
            }
        }
        g_prevNearby13103(rdram, ctx, rt);
        if (lowered != 0u)
            st32(rdram, state + 8u, ld32(rdram, state + 8u) + lowered);
        static uint32_t s_saidCap = SURV13103_GAME_CAP;
        if (cap > s_saidCap)
        {
            s_saidCap = cap;
            std::fprintf(stderr, "[extras] port 13103: SURVIVAL: %u monsters at a time now (%.0f s)\n", cap, ps2xSurv13103Seconds());
        }
    }
    void burnHook13103(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const uint32_t who = reg(ctx, 4);
        g_prevBurn13103(rdram, ctx, rt);
        if (!ps2xSurv13103Active() || who == 0u || who != ld32(rdram, 0x6F895Cu))
            return;
        if (ldf(rdram, who + 0xBDCu) > 0.0f)
            return;
        double secs = 0.0;
        int kills = 0;
        const std::string best = (savesDir13100() / "survival_best.txt").string();
        std::error_code ec;
        std::filesystem::create_directories(savesDir13100(), ec);
        const int isBest = ps2xSurv13103Over(kills13103(rdram), best.c_str(), &secs, &kills);
        std::fprintf(stderr, "[extras] port 13103: SURVIVAL over: Travis lasted %.1f s, %d kills%s\n", secs, kills, isBest ? ", a new best" : "");
    }
}

// port 13102: a file in the saves folder (BOSS RUSH's best time)
std::string ps2xExtrasSavePath13100(const char *file)
{
    std::error_code ec;
    std::filesystem::create_directories(savesDir13100(), ec);
    return (savesDir13100() / file).string();
}

// port 13112: the extras' one "beaten" test (the system save's cleared count)
int ps2xSysBeaten13112(void) { return ps2xSys13105Available() && sys13105().cleared >= 1 ? 1 : 0; }

// port 13113: the EXTREMEs unlocked, and the difficulty of the game being played
int ps2xSysExtreme13113(void) { return ps2xSys13105Available() ? sys13105().extreme : 0; }
int ps2xDiff13113Now(void) { return ps2xDiff13113On() ? g_diffNow13113 : -1; }

void ps2xExtrasInstall13100(PS2Runtime &runtime)
{
    if (ps2xSurv13103Available() && ps2xMode13102Available()) // port 13103
    {
        g_prevNearby13103 = runtime.lookupFunction(0x14B1E8u);
        g_prevBurn13103 = runtime.lookupFunction(0x1268F8u);
        const bool a = g_prevNearby13103 && runtime.replaceFunction(0x14B1E8u, &nearbyHook13103);
        const bool b = g_prevBurn13103 && runtime.replaceFunction(0x1268F8u, &burnHook13103);
        std::fprintf(stderr, "[extras] port 13103: SURVIVAL hooks %s (CheckNearby_14B1E8 %s, Burn_1268F8 %s)\n",
                     a && b ? "on" : "NOT all on", a ? "ok" : "missing", b ? "ok" : "missing");
    }
    else
        std::fprintf(stderr, "[extras] port 13103: SURVIVAL off (PS2X_13103_OFF=1 or PS2X_13102_OFF=1)\n");
    if (ps2xMode13102Available()) // port 13102
    {
        g_prevSetup13102 = runtime.lookupFunction(0x179FF8u);
        g_prevLoad13102 = runtime.lookupFunction(0x1D2208u);
        const bool a = g_prevSetup13102 && runtime.replaceFunction(0x179FF8u, &setupHook13102);
        const bool b = g_prevLoad13102 && runtime.replaceFunction(0x1D2208u, &loadHook13102);
        std::fprintf(stderr, "[extras] port 13102: GAME MODE hooks %s (Setup_179FF8 %s, HandleLoadMenuEvent_1D2208 %s)\n",
                     a && b ? "on" : "NOT all on", a ? "ok" : "missing", b ? "ok" : "missing");
    }
    else
        std::fprintf(stderr, "[extras] port 13102: GAME MODE off (PS2X_13102_OFF=1)\n");
    if (ps2xMode13102Available() && !(std::getenv("PS2X_13110_OFF") && *std::getenv("PS2X_13110_OFF") == '1')) // port 13110
    {
        g_prevDone13110 = runtime.lookupFunction(0x17C868u);
        const bool ok = g_prevDone13110 && runtime.replaceFunction(0x17C868u, &doneHook13110);
        std::fprintf(stderr, "[extras] port 13110: BOSS RUSH done when the game is finished (HandleMessage_17C868 %s)\n", ok ? "ok" : "missing");
    }
    if (ps2xMode13102Available() && ps2xRush13107On()) // port 13107
    {
        g_prevMovie13107 = runtime.lookupFunction(0x1821A0u);
        const bool ok = g_prevMovie13107 && runtime.replaceFunction(0x1821A0u, &movieHook13107);
        std::fprintf(stderr, "[extras] port 13107: butcher through the single bays' door; main menu ends a run (StartMovie_1821A0 %s)\n",
                     ok ? "ok" : "missing");
    }
    if (ps2xDiff13101Available()) // port 13101
    {
        g_prevBurn13101 = runtime.lookupFunction(0x1268F8u);
        const bool ok = g_prevBurn13101 && runtime.replaceFunction(0x1268F8u, &burnHook13101);
        std::fprintf(stderr, "[extras] port 13101: DIFFICULTY hook %s (Burn_1268F8)\n", ok ? "on" : "NOT on: Burn_1268F8 missing");
    }
    else
        std::fprintf(stderr, "[extras] port 13101: DIFFICULTY off (PS2X_13101_OFF=1)\n");
    if (hard13114On() && ps2xDiff13101Available()) // port 13114
    {
        g_prevSetup13114 = runtime.lookupFunction(0x179FF8u);
        g_prevNearby13114 = runtime.lookupFunction(0x14B1E8u);
        const bool a = g_prevSetup13114 && runtime.replaceFunction(0x179FF8u, &setupHook13114);
        const bool b = g_prevNearby13114 && runtime.replaceFunction(0x14B1E8u, &nearbyHook13114);
        std::fprintf(stderr, "[extras] port 13114: HARD hooks %s (Setup_179FF8 %s, CheckNearby_14B1E8 %s)\n", a && b ? "on" : "NOT all on",
                     a ? "ok" : "missing", b ? "ok" : "missing");
    }
    if (ext13115On() && ps2xDiff13101Available()) // port 13115
    {
        g_prevSpawn13115 = runtime.lookupFunction(0x149D30u);
        g_prevItem13115 = runtime.lookupFunction(0x191B50u);
        g_level13115 = &level13115;
        const bool a = g_prevSpawn13115 && runtime.replaceFunction(0x149D30u, &spawnHook13115);
        const bool b = g_prevItem13115 && runtime.replaceFunction(0x191B50u, &itemHook13115);
        std::fprintf(stderr, "[extras] port 13115: EXTREME / healing item hooks %s (CallWithFields50_149D30 %s, SetupItem_191B50 %s)\n",
                     a && b ? "on" : "NOT all on", a ? "ok" : "missing", b ? "ok" : "missing");
    }
    if (ps2xSys13105Available() && ps2xDiff13113On()) // port 13113
    {
        g_prevFirst13113 = runtime.lookupFunction(0x1CF978u);
        g_prevLink13113 = runtime.lookupFunction(0x1CF748u);
        g_prevSetup13113 = runtime.lookupFunction(0x179FF8u);
        g_prevDone13113 = runtime.lookupFunction(0x17C868u);
        const bool a = g_prevFirst13113 && runtime.replaceFunction(0x1CF978u, &firstHook13113);
        const bool b = g_prevLink13113 && runtime.replaceFunction(0x1CF748u, &linkHook13113);
        const bool c = g_prevSetup13113 && runtime.replaceFunction(0x179FF8u, &setupHook13113);
        const bool d = g_prevDone13113 && runtime.replaceFunction(0x17C868u, &doneHook13113);
        std::fprintf(stderr, "[extras] port 13113: DIFFICULTY hooks %s (Call179FF8_6A0888 %s, LinkNamedPairs_1CF748 %s, Setup_179FF8 %s, HandleMessage_17C868 %s)\n",
                     a && b && c && d ? "on" : "NOT all on", a ? "ok" : "missing", b ? "ok" : "missing", c ? "ok" : "missing", d ? "ok" : "missing");
    }
    if (ps2xSys13105Available() && !(std::getenv("PS2X_13112_OFF") && *std::getenv("PS2X_13112_OFF") == '1')) // port 13112
    {
        g_prevEnding13112 = runtime.lookupFunction(0x16A8C0u);
        g_prevDone13112 = runtime.lookupFunction(0x17C868u);
        const bool a = g_prevEnding13112 && runtime.replaceFunction(0x16A8C0u, &endingHook13112);
        const bool b = g_prevDone13112 && runtime.replaceFunction(0x17C868u, &doneHook13112);
        std::fprintf(stderr, "[extras] port 13112: butcher ending from a beaten system save (HandleMessage_16A8C0 %s, HandleMessage_17C868 %s)\n",
                     a ? "ok" : "missing", b ? "ok" : "missing");
    }
    if (ps2xSys13105Available()) // port 13105 (in place of 13100's NEW GAME PLUS hooks)
    {
        const struct { uint32_t at; PS2Runtime::GameFunction *prev; PS2Runtime::GameFunction hook; const char *name; } h[] = {
            {0x17E668u, &g_prevAcc13105, &accHook13105, "ApplyTableEntry3388B8"},
            {0x17E898u, &g_prevUnl13105, &unlHook13105, "ApplyTableEntry3388F0"},
            {0x1D2840u, &g_prevApply13105, &applyHook13105, "ApplySettingsAndOpen_1D2840"},
            {0x1CF748u, &g_prevLink13105, &linkHook13105, "LinkNamedPairs_1CF748"},
            {0x1D1018u, &g_prevStart13105, &startHook13105, "Startup4_1D1018"},
            {0x1CF978u, &g_prevFirst13105, &firstHook13105, "Call179FF8_6A0888"}};
        int on = 0;
        for (const auto &x : h)
        {
            *x.prev = runtime.lookupFunction(x.at);
            if (*x.prev && runtime.replaceFunction(x.at, x.hook))
                ++on;
            else
                std::fprintf(stderr, "[extras] port 13105: %s missing: not hooked\n", x.name);
        }
        std::fprintf(stderr, "[extras] port 13105: UNLOCKABLES system save hooks %d of 6 on\n", on);
    }
    else
        std::fprintf(stderr, "[extras] port 13105: UNLOCKABLES system save off (PS2X_13105_OFF=1): the game's own extras\n");
}
// port 13410: the game finished before, from 13105's system save (RAIN COLOUR BUTCHER's blood needs it)
int ps2xSysCleared13410() { return sys13105().cleared; }
