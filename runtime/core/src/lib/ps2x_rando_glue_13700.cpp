// port 13700: RANDOMIZER part 1, the game-side calls (the settings, seeds and picks are plain C in
// native/ps2x_rando_13700.c). This file only reads the game's memory and calls the game's own functions, as the game
// would, at these hooks (each chained onto whatever was installed before it, so 13113 / 13115 still run):
//   Call179FF8_6A0888 (0x1CF978, New Game's first zone): a seed picked, kept with the modes in the new game's save
//     (the switch store's DataTriggers section, keys ps2xRandoSeed / ps2xRandoModes, as 13113 keeps its difficulty).
//   Setup_179FF8 (every zone change): the seed of the game being played read back from its save (a save without
//     it, a Level Select start or a test run: no randomizing), and after New Game's first zone the starting weapon.
//   SetupItem_191B50 (an item placed in its room, item+0xC0 its own name, +0xC4 its kind's name, +0xC8 the kind):
//     a health / ammo / weapon pickup not yet taken becomes the kind the seed says, loaded as the game loads kinds
//     (FindOrAddNamed_18D538 on the inventory 0x338B2C, as PickItemName_18BA50 does); +0xC4 then points at that
//     kind's own name in the game's kind list, so the game's reload message (0x6BF898) finds the same kind again.
//   port 13701, ENEMIES: the spawners' record readers (CGenericSpawner ReadRecords_149AA0, CRecyclerSpawner
//     ReadRecords_14B3E0, run as a room loads): +0x54 is the monster it makes ("CEnemyBehaviour.<Name>", handed to
//     the spawn queue AddRecord_1497A0 and made by CreateFromEntry, which loads a kind that isn't loaded yet), +0x10
//     the spawner's own name. A regular monster becomes the one the seed picks for that spawner; the new name lives in
//     a block of the game's heap kept for the whole run (OperatorNewArrayTagged_202490, as SpawnNamed_18DBA8 keeps its
//     names), and the kind is loaded right then (LoadEntryContents, as FindOrAddNamed_18D538 loads item kinds), while
//     the room is still loading, so nothing is read from the disc in play.
//   port 13704, ROOMS: in the Setup_179FF8 hook, a door from the room being left (the last zone set up) to a1 by entrance
//     a2 that the seed's room layout (native/ps2x_rando_rooms_13704.inc) sends elsewhere gets the other room and
//     entrance, copies kept in the game's heap like 13701's names (the command list keeps the pointers).
//   port 13702, KEYS: in the same SetupItem_191B50 hook, before the item check: a pickup whose own name the seed's
//     key layout (native/ps2x_rando_keys_13702.inc) lists takes the other pickup's own name (+0xC0, a copy kept in the game's heap like 13701's
//     monster names) and kind. The game's taken check (HasName_190DF0 on +0xC0), the doors' key checks (HasName20 on
//     the key list by own name) and the save all go by that own name, so a moved key opens its doors and stays
//     taken, and the pickup's own messages (a key shown by spawnKey, a cutscene on pick-up) stay with the spot.
#include "ps2_runtime.h"
#include "runtime/ee_scheduler.h"
#include "runtime/ps2_memory.h"
#include "ps2_runtime_macros.h"
#include "native/ps2x_rando_13700.h"

#include <cctype>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <initializer_list>
#include <string>
#include <type_traits>

std::string ps2xUserDir();             // ps2_runtime.cpp (0112)
extern thread_local int g_ps2xNoYield; // EeScheduler.cpp (0002)

namespace
{
    // --- registers and guest memory (as ps2x_extras_glue_13100.cpp) ---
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
    void st32(uint8_t *rdram, uint32_t a, uint32_t v)
    {
        for (uint32_t i = 0; i < 4u; ++i)
            st8(rdram, a + i, static_cast<uint8_t>(v >> (8u * i)));
    }
    void stStr(uint8_t *rdram, uint32_t a, const char *s)
    {
        for (;; ++s, ++a)
        {
            st8(rdram, a, static_cast<uint8_t>(*s));
            if (!*s)
                break;
        }
    }
    std::string ldStr(uint8_t *rdram, uint32_t a, uint32_t n)
    {
        std::string s;
        if (a == 0u)
            return s;
        for (uint32_t i = 0; i < n; ++i)
        {
            const char c = static_cast<char>(ld8(rdram, a + i));
            if (!c)
                break;
            s += c;
        }
        return s;
    }
    std::string lower(std::string s)
    {
        for (char &c : s)
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return s;
    }

    // Calls a game function as a jal would (as ps2x_extras_glue_13100.cpp's call): a0.. = args, returns v0; s0-s7 gp
    // sp fp ra come back as they were. The callee may wait (an item kind's model read from the disc): the scheduler
    // then runs on top of this frame until the thread is back (EeScheduler::waitInPlace).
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
                        if (rt->dispatchGuestBranch(rdram, ctx, fn, from, kBack, PS2Runtime::GuestBranchKind::DirectCall, "rando 13700"))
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
                        std::fprintf(stderr, "[rando] port 13700: a call to 0x%X didn't come back\n", fn);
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

    // The hooked function's own arguments a0 .. t3 put back after our calls (13106's lesson: call() keeps only the
    // saved registers, so a0 / a1 must be restored before the game's function runs)
    struct ArgRegs
    {
        R5900Context *ctx;
        std::remove_reference_t<decltype(ctx->r[0])> r[8];
        uint64_t pc;
        explicit ArgRegs(R5900Context *c) : ctx(c), pc(c->pc)
        {
            for (int i = 0; i < 8; ++i)
                std::memcpy(&r[i], &ctx->r[4 + i], sizeof r[i]);
        }
        ~ArgRegs()
        {
            for (int i = 0; i < 8; ++i)
                std::memcpy(&ctx->r[4 + i], &r[i], sizeof r[i]);
            ctx->pc = static_cast<uint32_t>(pc);
        }
    };

    constexpr uint32_t kInventory = 0x338B2Cu;    // the inventory object, also the item kind list's owner
    constexpr uint32_t kDataTriggers = 0x6944C0u; // "DataTriggers": the switch store section saved with the story

    Ps2xRando13700 g_ini;
    uint32_t g_seed = 0u;  // the game being played: 0 = not randomized
    uint32_t g_modes = 0u; // its modes (ps2xRando13700Pack)
    std::string g_text;    // port 13703: its seed as text ("" = a save made before 13703: the number is shown)
    bool g_giveStart = false;
    std::string g_zone;

    std::string iniPath() { return ps2xUserDir() + "randomizer.ini"; }
    std::filesystem::path spoilerDir()
    {
        for (const char *name : {"PS2X_SAVE_DIR", "PS2X_MC_ROOT"})
            if (const char *e = std::getenv(name); e && *e)
                return std::filesystem::path(e) / "randomizer";
        return std::filesystem::path(ps2xUserDir()) / "gamedata" / "saves" / "randomizer";
    }
    void note(const std::string &line)
    {
        std::error_code ec;
        const std::filesystem::path dir = spoilerDir();
        std::filesystem::create_directories(dir, ec);
        if (!g_text.empty()) // port 13703: seed_<text>.txt
            ps2xRando13703Note(dir.string().c_str(), g_text.c_str(), line.c_str());
        else
            ps2xRando13700Note(dir.string().c_str(), g_seed, line.c_str());
    }
    std::string seedName() { return g_text.empty() ? std::to_string(g_seed) : g_text; } // port 13703

    // --- the game's save: DataTriggers keys (as 13113's ps2xDifficulty) ---
    uint32_t section(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, bool make)
    {
        const uint32_t db = call(rdram, ctx, rt, 0x1F48D0u, {}); // FindOrCreate_6B4144
        return db != 0u ? call(rdram, ctx, rt, 0x1F4F58u, {db, kDataTriggers, make ? 1u : 0u}) : 0u; // FindOrAddByName
    }
    bool readKey(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, const char *key, uint32_t &value)
    {
        const uint32_t sec = section(rdram, ctx, rt, false);
        if (sec == 0u)
            return false;
        Frame f(ctx, 0x40);
        stStr(rdram, f.at(0), key);
        st32(rdram, f.at(0x30), 0u);
        const uint32_t found = call(rdram, ctx, rt, 0x1F4D20u, {sec, f.at(0), f.at(0x30)});
        value = ld32(rdram, f.at(0x30));
        return found != 0u;
    }
    void writeKey(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, const char *key, uint32_t value)
    {
        const uint32_t sec = section(rdram, ctx, rt, true);
        if (sec == 0u)
            return;
        Frame f(ctx, 0x40);
        stStr(rdram, f.at(0), key);
        call(rdram, ctx, rt, 0x1F4BB8u, {sec, f.at(0), value});
    }

    // port 13703: the seed's text in the save too, 4 letters a key (ps2xRandoText0..3), so a loaded game shows it
    void writeText13703(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, const std::string &text)
    {
        for (int k = 0; k < 4; ++k)
        {
            uint32_t w = 0u;
            for (int i = 0; i < 4; ++i)
            {
                const size_t at = static_cast<size_t>(k * 4 + i);
                w |= static_cast<uint32_t>(at < text.size() ? static_cast<uint8_t>(text[at]) : 0u) << (8 * i);
            }
            const std::string key = "ps2xRandoText" + std::to_string(k);
            writeKey(rdram, ctx, rt, key.c_str(), w);
        }
    }
    std::string readText13703(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        std::string text;
        for (int k = 0; k < 4; ++k)
        {
            uint32_t w = 0u;
            const std::string key = "ps2xRandoText" + std::to_string(k);
            if (!readKey(rdram, ctx, rt, key.c_str(), w))
                return std::string();
            for (int i = 0; i < 4; ++i)
            {
                const char c = static_cast<char>((w >> (8 * i)) & 0xFFu);
                if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))
                    text += c;
            }
        }
        return text;
    }

    std::string modesText(uint32_t modes)
    {
        int items, weapons, start;
        ps2xRando13700Unpack(modes, &items, &weapons, &start);
        return std::string("ITEMS ") + ps2xRando13700ModeName(items) + ", WEAPONS " + ps2xRando13700ModeName(weapons) + ", START " +
               ps2xRando13700StartName(start) + ", ENEMIES " + ps2xRando13701ModeName(ps2xRando13701Enemies(modes)) + // (port 13701)
               ", KEYS " + ps2xRando13702ModeName(ps2xRando13702Keys(modes)) + // (port 13702)
               ", UNLOCKABLES " + (ps2xRando13703Unlocks(modes) ? "ON" : "OFF") + // (port 13703)
               ", ROOMS " + (ps2xRando13704Rooms(modes) ? "ON" : "OFF"); // (port 13704)
    }

    PS2Runtime::GameFunction g_prevFirst = nullptr; // Call179FF8_6A0888 (0x1CF978): New Game's first zone
    PS2Runtime::GameFunction g_prevSetup = nullptr; // Setup_179FF8: a zone change
    PS2Runtime::GameFunction g_prevItem = nullptr;  // SetupItem_191B50: a pickup placed in its room

    void firstHook(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        {
            ArgRegs keep(ctx);
            ps2xRando13700Load(iniPath().c_str(), &g_ini); // read at every New Game: the launcher may have changed it
            if (g_ini.on)
            {
                const uint64_t clock = static_cast<uint64_t>(std::chrono::high_resolution_clock::now().time_since_epoch().count());
                g_seed = ps2xRando13703NewSeed(&g_ini, clock); // port 13703: the typed text seed, else a new 16-character one
                g_text = g_ini.lastText;
                g_modes = ps2xRando13700Pack(&g_ini);
                writeKey(rdram, ctx, rt, "ps2xRandoSeed", g_seed);
                writeKey(rdram, ctx, rt, "ps2xRandoModes", g_modes);
                writeText13703(rdram, ctx, rt, g_text);
                g_giveStart = true;
                ps2xRando13700Save(iniPath().c_str(), &g_ini);
                std::fprintf(stderr, "[rando] port 13700: New Game randomized: seed %s (%s), kept in the save\n", g_text.c_str(), modesText(g_modes).c_str());
                note("=== New Game, seed " + g_text + ": " + modesText(g_modes));
                if (ps2xRando13702Layout(g_seed, g_modes) >= 0) // port 13702
                    note("key layout " + std::to_string(ps2xRando13702Layout(g_seed, g_modes)) + " (each one checked finishable)");
                const char *df = nullptr, *dt = nullptr, *dn = nullptr; // port 13704: the doors that lead elsewhere
                int changed = 0;
                for (; ps2xRando13704Changed(g_seed, g_modes, changed, &df, &dt, &dn); ++changed)
                    note(std::string("door: ") + df + " -> " + dt + " now leads to " + dn);
                if (ps2xRando13704Rooms(g_modes))
                    std::fprintf(stderr, "[rando] port 13704: rooms: %d door ends lead elsewhere this game\n", changed);
            }
            else
            {
                uint32_t old = 0u;
                if (readKey(rdram, ctx, rt, "ps2xRandoSeed", old) && old != 0u)
                    writeKey(rdram, ctx, rt, "ps2xRandoSeed", 0u); // a switch store left from a randomized game: not this one
                g_seed = 0u;
                g_modes = 0u;
                g_text.clear();
                g_giveStart = false;
            }
        }
        g_prevFirst(rdram, ctx, rt);
    }

    void giveNamed(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, const char *name)
    {
        const uint32_t inv = ld32(rdram, kInventory);
        if (inv == 0u || !name)
            return;
        Frame f(ctx, 0x40);
        stStr(rdram, f.at(0), name);
        const uint32_t made = call(rdram, ctx, rt, 0x18DBA8u, {inv, f.at(0), f.at(0), 1u, 0u}); // SpawnNamed_18DBA8, as the game gives its extras
        std::fprintf(stderr, "[rando] port 13700: starting with %s%s\n", name, made != 0u ? "" : " (the game made nothing)");
    }

    // port 13704: the room and entrance names a changed door hands Setup_179FF8, in heap blocks of the game's that are
    // never given back (its command list keeps the pointers until the room has loaded), made again if the heap was
    // started over
    struct Kept13704
    {
        std::string name;
        uint32_t at = 0u;
    };
    Kept13704 g_kept13704[128];
    uint32_t keptName13704(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, const char *text)
    {
        const std::string name = text ? text : "";
        Kept13704 *slot = nullptr;
        for (Kept13704 &k : g_kept13704)
            if (k.name == name || (k.name.empty() && !slot))
            {
                slot = &k;
                if (k.name == name)
                    break;
            }
        if (!slot || name.empty())
            return 0u;
        if (slot->at == 0u || ldStr(rdram, slot->at, 64u) != name)
        {
            slot->at = call(rdram, ctx, rt, 0x202490u, {static_cast<uint32_t>(name.size() + 1u), 2u}); // OperatorNewArrayTagged_202490
            if (slot->at == 0u)
                return 0u;
            stStr(rdram, slot->at, name.c_str());
            slot->name = name;
        }
        return slot->at;
    }
    bool g_rooms13704 = true; // PS2X_13704_OFF=1 turns it off

    void setupHook(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        uint32_t newZone = 0u, newEntrance = 0u; // port 13704: a door that leads elsewhere this game
        {
            ArgRegs keep(ctx);
            const std::string from = g_zone; // port 13704: the room being left
            g_zone = lower(ldStr(rdram, reg(ctx, 5), 64u));
            uint32_t seed = 0u, modes = 0u;
            const bool has = readKey(rdram, ctx, rt, "ps2xRandoSeed", seed) && seed != 0u;
            if (has)
                readKey(rdram, ctx, rt, "ps2xRandoModes", modes);
            if (!has)
                seed = modes = 0u;
            std::string text = has ? readText13703(rdram, ctx, rt) : std::string(); // port 13703
            if (!text.empty() && ps2xRando13703SeedOf(text.c_str()) != seed)
                text.clear(); // left from another game: not this one's
            if (seed != g_seed || modes != g_modes)
            {
                g_text = text;
                if (seed)
                    std::fprintf(stderr, "[rando] port 13700: this game is randomized: seed %s (%s, from its save)\n", seedName().c_str(), modesText(modes).c_str());
                else
                    std::fprintf(stderr, "[rando] port 13700: this game is not randomized\n");
                g_giveStart = false; // a loaded game has had its start already
            }
            g_seed = seed;
            g_modes = modes;
            g_text = text;
            if (g_rooms13704 && seed != 0u && ps2xRando13704Rooms(modes) && !from.empty()) // port 13704: ROOMS
            {
                const std::string entrance = ldStr(rdram, reg(ctx, 6), 64u);
                const char *spawnAt = nullptr;
                if (const char *to = ps2xRando13704Door(seed, modes, from.c_str(), g_zone.c_str(), entrance.c_str(), &spawnAt))
                {
                    newZone = keptName13704(rdram, ctx, rt, to);
                    newEntrance = keptName13704(rdram, ctx, rt, spawnAt);
                    std::fprintf(stderr, "[rando] port 13704: door %s -> %s (%s) leads to %s (%s) this game%s\n", from.c_str(), g_zone.c_str(),
                                 entrance.c_str(), to, spawnAt ? spawnAt : "", newZone && newEntrance ? "" : ": NOT changed (no heap block)");
                    if (newZone && newEntrance)
                        g_zone = lower(to);
                }
            }
        }
        if (newZone != 0u && newEntrance != 0u) // after ArgRegs put a0..t3 back: the door's room and entrance swapped
        {
            setReg(ctx, 5, newZone);
            setReg(ctx, 6, newEntrance);
        }
        g_prevSetup(rdram, ctx, rt);
        if (g_giveStart && g_seed != 0u)
        {
            g_giveStart = false;
            const uint32_t pc = ctx->pc;
            const auto v0 = ctx->r[2];
            const char *ammo = nullptr;
            const char *weapon = ps2xRando13700Start(g_seed, g_modes, &ammo);
            if (weapon)
            {
                giveNamed(rdram, ctx, rt, weapon);
                if (ammo)
                    giveNamed(rdram, ctx, rt, ammo);
                note(std::string("start: ") + weapon + (ammo ? std::string(" + ") + ammo : std::string()));
            }
            ctx->pc = pc;
            ctx->r[2] = v0;
        }
    }

    // the kind list's entry made for name (its name copy lives as long as the kind): {count +0xB0, head +0xB4},
    // nodes {entry, next, prev}, the entry's name at +0, its kind at +0x2C (FindOrAddNamed_18D538's answer)
    uint32_t kindEntry(uint8_t *rdram, uint32_t inv, uint32_t def)
    {
        uint32_t node = ld32(rdram, inv + 0xB4u);
        for (int guard = 0; node != 0u && guard < 512; ++guard)
        {
            const uint32_t e = ld32(rdram, node);
            if (e != 0u && (ld32(rdram, e + 0x2Cu) == def || ld32(rdram, e + 0x28u) == def))
                return e;
            node = ld32(rdram, node + 4u);
        }
        return 0u;
    }

    bool g_keys13702 = true; // PS2X_13702_OFF=1: keys left alone
    struct Kept13702
    {
        std::string name;
        uint32_t at = 0u;
    };
    Kept13702 g_kept13702[64];

    // a pickup's new own name in a heap block of the game's that is never given back (the pickup, the taken list
    // and the save read it later), made again if the game's heap was started over
    uint32_t keptName13702(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, const std::string &name)
    {
        Kept13702 *slot = nullptr;
        for (Kept13702 &k : g_kept13702)
            if (k.name == name || (k.name.empty() && !slot))
            {
                slot = &k;
                if (k.name == name)
                    break;
            }
        if (!slot)
            return 0u;
        if (slot->at == 0u || ldStr(rdram, slot->at, 64u) != name)
        {
            slot->at = call(rdram, ctx, rt, 0x202490u, {static_cast<uint32_t>(name.size() + 1u), 2u}); // OperatorNewArrayTagged_202490
            if (slot->at == 0u)
                return 0u;
            stStr(rdram, slot->at, name.c_str());
            slot->name = name;
        }
        return slot->at;
    }

    // port 13702: the pickup takes the name and kind the layout gives its spot. true = it was changed (then 13700's
    // item pick leaves it alone: it is a moved key, or the health/ammo that moved into a key's place)
    bool keyMove13702(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, uint32_t item, uint32_t inv)
    {
        if (!g_keys13702 || ps2xRando13702Keys(g_modes) == 0)
            return false;
        const std::string spot = ldStr(rdram, ld32(rdram, item + 0xC0u), 64u);
        const char *kind = nullptr;
        const char *to = spot.empty() ? nullptr : ps2xRando13702Key(g_seed, g_modes, spot.c_str(), &kind);
        if (!to || !kind)
            return false;
        uint32_t newDef = 0u;
        {
            Frame f(ctx, 0x40);
            stStr(rdram, f.at(0), kind);
            newDef = call(rdram, ctx, rt, 0x18D538u, {inv, f.at(0)}); // FindOrAddNamed_18D538
        }
        const uint32_t newEntry = newDef != 0u ? kindEntry(rdram, inv, newDef) : 0u;
        const uint32_t name = keptName13702(rdram, ctx, rt, to);
        if (newDef == 0u || newEntry == 0u || name == 0u)
        {
            std::fprintf(stderr, "[rando] port 13702: %s: NOT moved (the kind %s didn't load)\n", spot.c_str(), kind);
            return false;
        }
        st32(rdram, item + 0xC0u, name); // its new own name
        st32(rdram, item + 0xC8u, newDef);
        st32(rdram, item + 0xC4u, newEntry);
        std::fprintf(stderr, "[rando] port 13702: %s now holds %s (%s)\n", spot.c_str(), to, kind);
        note(g_zone + ": key spot " + spot + " -> " + to + " (" + kind + ")");
        return true;
    }

    void itemHook(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const uint32_t item = reg(ctx, 4);
        const uint32_t inv = ld32(rdram, kInventory);
        if (g_seed != 0u && item != 0u && inv != 0u)
        {
            bool moved = false;
            {
                ArgRegs keep13702(ctx);
                moved = keyMove13702(rdram, ctx, rt, item, inv);
            }
            if (moved)
            {
                g_prevItem(rdram, ctx, rt);
                return;
            }
            ArgRegs keep(ctx);
            const uint32_t spotName = ld32(rdram, item + 0xC0u), def = ld32(rdram, item + 0xC8u);
            const std::string spot = ldStr(rdram, spotName, 64u);
            std::string kind = ldStr(rdram, ld32(rdram, item + 0xC4u), 64u);
            const uint32_t oldEntry = def != 0u ? kindEntry(rdram, inv, def) : 0u;
            if (kind.empty() && oldEntry != 0u)
                kind = ldStr(rdram, oldEntry, 0x21u);
            const char *to = spot.empty() || def == 0u ? nullptr : ps2xRando13700Pick(g_seed, g_modes, kind.c_str(), spot.c_str());
            // already taken: left as it is (the game's own early return follows; nothing is loaded for it)
            if (to && call(rdram, ctx, rt, 0x190DF0u, {inv, spotName}) == 0u) // HasName_190DF0
            {
                uint32_t newDef = 0u;
                {
                    Frame f(ctx, 0x40);
                    stStr(rdram, f.at(0), to);
                    newDef = call(rdram, ctx, rt, 0x18D538u, {inv, f.at(0)}); // FindOrAddNamed_18D538
                }
                const uint32_t newEntry = newDef != 0u ? kindEntry(rdram, inv, newDef) : 0u;
                if (newDef != 0u && newEntry != 0u)
                {
                    st32(rdram, item + 0xC8u, newDef);
                    st32(rdram, item + 0xC4u, newEntry); // the entry starts with its name
                    std::fprintf(stderr, "[rando] port 13700: %s: %s -> %s\n", spot.c_str(), kind.c_str(), to);
                    note(g_zone + ": " + spot + ": " + lower(kind) + " -> " + to);
                }
                else
                    std::fprintf(stderr, "[rando] port 13700: %s: %s NOT changed (the kind %s didn't load)\n", spot.c_str(), kind.c_str(), to);
            }
        }
        g_prevItem(rdram, ctx, rt);
    }
    // ===================================================================== port 13701: ENEMIES
    PS2Runtime::GameFunction g_prevGenRead13701 = nullptr; // CGenericSpawner ReadRecords_149AA0
    PS2Runtime::GameFunction g_prevRecRead13701 = nullptr; // CRecyclerSpawner ReadRecords_14B3E0
    struct Kept13701
    {
        std::string name;
        uint32_t at = 0u;
        bool loaded = false;
    };
    Kept13701 g_kept13701[16];

    // the monster's name in a heap block of the game's that is never given back (so the spawn queue and
    // CreateFromEntry can hold it), loaded once per run
    uint32_t keptName13701(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, const std::string &name)
    {
        Kept13701 *slot = nullptr;
        for (Kept13701 &k : g_kept13701)
            if (k.name == name || (k.name.empty() && !slot))
            {
                slot = &k;
                if (k.name == name)
                    break;
            }
        if (!slot)
            return 0u;
        if (slot->at == 0u || ldStr(rdram, slot->at, 64u) != name) // (made again if the game's heap was started over)
        {
            slot->at = call(rdram, ctx, rt, 0x202490u, {static_cast<uint32_t>(name.size() + 1u), 2u}); // OperatorNewArrayTagged_202490
            slot->loaded = false;
            if (slot->at == 0u)
                return 0u;
            stStr(rdram, slot->at, name.c_str());
            slot->name = name;
        }
        if (!slot->loaded)
        {
            slot->loaded = true;
            call(rdram, ctx, rt, 0x1FE088u, {slot->at, 0u}); // LoadEntryContents: read now, while the room loads
        }
        return slot->at;
    }

    void spawnerRead13701(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, PS2Runtime::GameFunction prev)
    {
        const uint32_t obj = reg(ctx, 4);
        prev(rdram, ctx, rt);
        if (g_seed == 0u || ps2xRando13701Enemies(g_modes) == 0 || obj == 0u)
            return;
        const uint32_t pc = ctx->pc;
        const auto v0 = ctx->r[2];
        const std::string type = ldStr(rdram, ld32(rdram, obj + 0x54u), 64u);
        const std::string spawner = ldStr(rdram, ld32(rdram, obj + 0x10u), 64u);
        if (const char *to = ps2xRando13701Enemy(g_seed, g_modes, g_zone.c_str(), spawner.c_str(), type.c_str()))
        {
            const std::string want = to;
            const uint32_t at = keptName13701(rdram, ctx, rt, want);
            if (at != 0u)
            {
                st32(rdram, obj + 0x54u, at);
                std::fprintf(stderr, "[rando] port 13701: %s %s: %s -> %s\n", g_zone.c_str(), spawner.c_str(), type.c_str() + 16, want.c_str() + 16);
                note(g_zone + ": monster " + spawner + ": " + (type.c_str() + 16) + " -> " + (want.c_str() + 16));
            }
        }
        ctx->pc = pc;
        ctx->r[2] = v0;
    }
    void genReadHook13701(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt) { spawnerRead13701(rdram, ctx, rt, g_prevGenRead13701); }
    void recReadHook13701(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt) { spawnerRead13701(rdram, ctx, rt, g_prevRecRead13701); }
} // namespace

// port 13703: a New Game started now is randomized (randomizer.ini read fresh, as firstHook does): the Extras page's
// 13105 then hands no unlocked extras over
bool ps2xRandoNewGameBlocksExtras13703()
{
    if (!ps2xRando13700Available())
        return false;
    if (const char *e = std::getenv("PS2X_13703_OFF"); e && *e == '1')
        return false;
    Ps2xRando13700 ini;
    ps2xRando13700Load(iniPath().c_str(), &ini);
    if (ini.on)
        std::fprintf(stderr, "[rando] port 13703: randomized New Game: the unlocked extras are not handed over%s\n",
                     ini.unlocks ? " (UNLOCKABLES ON: they can lie in the world)" : "");
    return ini.on != 0;
}

void ps2xRandoInstall13700(PS2Runtime &runtime)
{
    if (!ps2xRando13700Available())
    {
        std::fprintf(stderr, "[rando] port 13700: off (PS2X_13700_OFF=1)\n");
        return;
    }
    ps2xRando13700Load(iniPath().c_str(), &g_ini);
    if (!std::filesystem::exists(iniPath()))
        ps2xRando13700Save(iniPath().c_str(), &g_ini); // every line explained, all off
    g_prevFirst = runtime.lookupFunction(0x1CF978u);
    g_prevSetup = runtime.lookupFunction(0x179FF8u);
    g_prevItem = runtime.lookupFunction(0x191B50u);
    const bool a = g_prevFirst && runtime.replaceFunction(0x1CF978u, &firstHook);
    const bool b = g_prevSetup && runtime.replaceFunction(0x179FF8u, &setupHook);
    const bool c = g_prevItem && runtime.replaceFunction(0x191B50u, &itemHook);
    std::fprintf(stderr, "[rando] port 13700: hooks %s (New Game %s, zone change %s, items %s); new games %s\n", a && b && c ? "on" : "NOT all on",
                 a ? "ok" : "missing", b ? "ok" : "missing", c ? "ok" : "missing", g_ini.on ? "randomized" : "as made (randomizer=0)");
    if (const char *e = std::getenv("PS2X_13701_OFF"); !(e && *e == '1')) // port 13701: ENEMIES
    {
        g_prevGenRead13701 = runtime.lookupFunction(0x149AA0u);
        g_prevRecRead13701 = runtime.lookupFunction(0x14B3E0u);
        const bool d = g_prevGenRead13701 && runtime.replaceFunction(0x149AA0u, &genReadHook13701);
        const bool f = g_prevRecRead13701 && runtime.replaceFunction(0x14B3E0u, &recReadHook13701);
        std::fprintf(stderr, "[rando] port 13701: monster hooks %s (spawners %s, recyclers %s)\n", d && f ? "on" : "NOT all on", d ? "ok" : "missing", f ? "ok" : "missing");
    }
    if (const char *e = std::getenv("PS2X_13704_OFF"); e && *e == '1') // port 13704: ROOMS (rides on the zone change hook)
        g_rooms13704 = false;
    std::fprintf(stderr, "[rando] port 13704: rooms %s\n", g_rooms13704 ? "on (when a game's seed asks for them)" : "off (PS2X_13704_OFF=1)");
    if (const char *e = std::getenv("PS2X_13702_OFF"); e && *e == '1') // port 13702: KEYS (rides on the items hook)
        g_keys13702 = false;
    std::fprintf(stderr, "[rando] port 13702: keys %s\n", g_keys13702 ? "on (when a game's seed asks for them)" : "off (PS2X_13702_OFF=1)");
}
