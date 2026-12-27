// sho port 8700: ARENAS AND POOLS (12-11: "we should do arena writing if we can to speed it up" ... "we can
// write that in C so it's done"). The code is plain C in include/sho_arena.h and include/sho_pool.h (C++ helpers
// in include/sho_arena.hpp); this file only builds it once, joins it to the 5900 RAM counter and checks it.
// Nothing in the game uses arenas yet: the frame / room / lasting arenas come in later 8700s ports.
//
// At start-up a self-test makes an arena and a pool, fills them, resets them and checks every answer; the
// result is written to the log at exit ("[mem] port 8700: arena self-test ..."), because the log file is
// only opened by main() after this file's start-up code has run.
// PS2X_8700_OFF=1: arenas and pools are plain malloc/free (the self-test checks that way instead).
// PS2X_8700_FILL=1: freed arena memory is filled with 0xDD.

#define SHO_ARENA_IMPLEMENTATION
#include "sho_arena.h"
#define SHO_POOL_IMPLEMENTATION
#include "sho_pool.h"
#include "sho_arena.hpp"
#include "ps2x_arena_8700.h"

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <vector>

#if __has_include("ps2x_mem_5900.h")
#include "ps2x_mem_5900.h"
#define PS2X_ARENA_8700_COUNT 1
#endif

namespace
{
    static_assert(SHO_ARENA_KIND_TEXTURES == 0 && SHO_ARENA_KIND_RUNTIME == 6, "arena kinds follow the 5900 counter's");

#ifdef PS2X_ARENA_8700_COUNT
    void countHook8700(int kind, long long delta) { ps2xMemAdd5900(kind, (int64_t)delta); }
#endif

    char g_result8700[256] = "[mem] port 8700: arena self-test did not run";

    // Returns 0 when everything matched, else the number of the first check that failed.
    int selfTest8700()
    {
        int check = 0;
        ShoArena a;
        if (++check, !sho_arena_init(&a, "self-test", SHO_ARENA_KIND_RUNTIME, 4096))
            return check;

        // 1: 16-byte aligned, one after the other
        unsigned char *p1 = (unsigned char *)sho_arena_alloc(&a, 1);
        unsigned char *p2 = (unsigned char *)sho_arena_alloc(&a, 17);
        if (++check, !p1 || !p2 || ((uintptr_t)p1 & 15u) || ((uintptr_t)p2 & 15u))
            return check;
        if (++check, !sho_arena_off() && p2 != p1 + 16)
            return check;
        if (++check, sho_arena_in_use(&a) != 48u)
            return check;

        // 2: a mark and a reset back to it
        ShoArenaMark m = sho_arena_mark(&a);
        int *ints = SHO_ARENA_ARRAY(&a, int, 100);
        for (int i = 0; i < 100; ++i)
            ints[i] = i;
        if (++check, ints[99] != 99 || sho_arena_in_use(&a) != 48u + 400u)
            return check;
        sho_arena_reset_to(&a, m);
        if (++check, sho_arena_in_use(&a) != 48u)
            return check;

        // 3: overflow past the block still works and is freed at reset
        void *big = sho_arena_alloc(&a, 10000);
        if (++check, !big || ((uintptr_t)big & 15u))
            return check;
        std::memset(big, 0x5A, 10000);
        if (++check, sho_arena_in_use(&a) != 48u + 10000u)
            return check;
        sho_arena_reset(&a);
        if (++check, sho_arena_in_use(&a) != 0u || a.pieces)
            return check;

        // 4: a std::vector on the arena (the C++ allocator)
        {
            ShoArenaScope scope(&a);
            std::vector<int, ShoArenaAllocator<int>> v{ShoArenaAllocator<int>(&a)};
            for (int i = 0; i < 300; ++i)
                v.push_back(i * 3);
            if (++check, v.size() != 300u || v[299] != 897)
                return check;
        }
        if (++check, sho_arena_in_use(&a) != 0u || a.pieces)
            return check;
        sho_arena_free(&a);

        // 5: a pool: slots reused after being given back
        ShoPool pool;
        sho_pool_init(&pool, "self-test", SHO_ARENA_KIND_RUNTIME, 24, 4);
        void *s[10];
        for (int i = 0; i < 10; ++i)
        {
            s[i] = sho_pool_take(&pool);
            if (++check, !s[i] || ((uintptr_t)s[i] & 15u))
                return check;
            std::memset(s[i], i, 24);
        }
        if (++check, pool.live != 10u || pool.peakLive != 10u)
            return check;
        void *given = s[3];
        sho_pool_give(&pool, given);
        void *again = sho_pool_take(&pool);
        if (++check, !sho_arena_off() && again != given)
            return check;
        if (++check, ((unsigned char *)again)[0] != 0) // slots come back zeroed
            return check;
        s[3] = again;
        for (int i = 0; i < 10; ++i)
            sho_pool_give(&pool, s[i]);
        if (++check, pool.live != 0u)
            return check;
        sho_pool_free(&pool);

        // 6: the typed C++ pool runs constructors and destructors
        struct Thing
        {
            int *dtors;
            int value;
            Thing(int *d, int v) : dtors(d), value(v) {}
            ~Thing() { ++*dtors; }
        };
        int dtors = 0;
        {
            ShoPoolOf<Thing> things("self-test things", SHO_ARENA_KIND_RUNTIME, 2);
            Thing *t1 = things.make(&dtors, 7);
            Thing *t2 = things.make(&dtors, 8);
            Thing *t3 = things.make(&dtors, 9);
            if (++check, t1->value != 7 || t2->value != 8 || t3->value != 9 || things.live() != 3u)
                return check;
            things.destroy(t1);
            things.destroy(t2);
            things.destroy(t3);
        }
        if (++check, dtors != 3)
            return check;
        return 0;
    }

    void printAtExit8700()
    {
        std::fprintf(stderr, "%s\n", g_result8700);
    }

    struct Start8700
    {
        Start8700()
        {
#ifdef PS2X_ARENA_8700_COUNT
            sho_arena_count_hook = countHook8700;
#endif
            sho_arena_log_hook = nullptr; // stderr, which main() points at logs\sho_run.log
            const int failed = selfTest8700();
            if (failed)
                std::snprintf(g_result8700, sizeof g_result8700, "[mem] port 8700: arena self-test FAILED at check %d (arenas %s)", failed,
                              sho_arena_off() ? "off" : "on");
            else
                std::snprintf(g_result8700, sizeof g_result8700, "[mem] port 8700: arena self-test OK (arenas %s; PS2X_8700_OFF=1: plain malloc)",
                              sho_arena_off() ? "OFF" : "on");
            std::atexit(printAtExit8700);
        }
    } g_start8700;
} // namespace

// ---------------------------------------------------------------------------------------------------------------
// port 8702: THE FRAME ARENA (12-11: "since the arena is already written, we should try to get it working").
// One 1 MB arena per thread that asks (the drawing thread's frame lists first: ps2xLibrwDrawScene's see-through and
// part-clear lists were made with malloc and freed every frame). The block is taken once; a frame that needs more
// gets malloc'd pieces until its reset (logged once). Each thread's peak is in the exit line. PS2X_8702_OFF=1:
// nullptr, the lists are plain new/delete as before.
namespace
{
    std::atomic<size_t> g_framePeak8702{0};
    std::atomic<int> g_frameThreads8702{0};

    bool frameOn8702()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_8702_OFF");
            return !(e && e[0] == '1') && !sho_arena_off();
        }();
        return on;
    }

    struct FrameArena8702
    {
        ShoArena a{};
        bool made = false;
        unsigned long long loads8704 = 0; // (port 8704)
        long long ms8705 = 0;             // (port 8705)
        ~FrameArena8702()
        {
            if (!made)
                return;
            size_t prev = g_framePeak8702.load(std::memory_order_relaxed);
            while (a.peak > prev && !g_framePeak8702.compare_exchange_weak(prev, a.peak, std::memory_order_relaxed))
            {
            }
            std::fprintf(stderr, "[mem] port 8702: %s's most in one frame: %zu KB\n", a.name, a.peak >> 10);
            sho_arena_free(&a);
        }
    };
    thread_local FrameArena8702 t_frame8702;
} // namespace

ShoArena *ps2xFrameArena8702()
{
    FrameArena8702 &f = t_frame8702;
    if (f.made)
    {
#ifdef PS2X_ARENA_8700_COUNT
        // port 8704: the game ends without running exit handlers (no self-test or peak line at exit in the 12-11
        // run), so at each loading screen (5908's count) each frame arena says how much its busiest frame used
        // since the last one, then starts counting again
        const unsigned long long loads = (unsigned long long)ps2xRoomLoadCount5908();
        // port 8705: also every 30 s (12-11: the outdoor stretch before quitting was never reported)
        const long long nowMs = (long long)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
        const bool load = loads != f.loads8704;
        if (load || nowMs - f.ms8705 >= 30000)
        {
            f.loads8704 = loads;
            f.ms8705 = nowMs;
            if (load)
                std::fprintf(stderr, "[mem] port 8704: loading screen %llu: %s's busiest frame used %.1f KB of 128 (%s)\n", loads, f.a.name, f.a.peak / 1024.0,
                             f.a.overflowBytes || f.a.warnedFull ? "it ran over: raise its size" : "no malloc");
            else
                std::fprintf(stderr, "[mem] port 8705: last 30 s: %s's busiest frame used %.1f KB of 128 (%s)\n", f.a.name, f.a.peak / 1024.0,
                             f.a.overflowBytes || f.a.warnedFull ? "it ran over: raise its size" : "no malloc");
            f.a.peak = sho_arena_in_use(&f.a);
        }
#endif
        return &f.a;
    }
    if (!frameOn8702())
        return nullptr;
    const int n = g_frameThreads8702.fetch_add(1, std::memory_order_relaxed) + 1;
    static const char *const kNames[] = {"frame 1", "frame 2", "frame 3", "frame 4", "frame 5", "frame 6", "frame 7", "frame 8"};
    // port 8706: 128 KB (12-11: the busiest frame seen was 63 KB in the burning house, under 1 KB outside; a
    // frame that needs more still works, with malloc for the rest and one "full" line)
    sho_arena_init(&f.a, kNames[(n - 1) & 7], SHO_ARENA_KIND_RUNTIME, 128u << 10);
    f.made = true;
#ifdef PS2X_ARENA_8700_COUNT
    f.loads8704 = (unsigned long long)ps2xRoomLoadCount5908();
    f.ms8705 = (long long)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); // (port 8705)
#endif
    std::fprintf(stderr, "[mem] port 8702: frame arena %d made (128 KB, port 8706; PS2X_8702_OFF=1: plain new/delete)\n", n);
    if (n == 1) // port 8704: the self-test's answer while the log is open (its at-exit line never came)
        std::fprintf(stderr, "%s\n", g_result8700);
    return &f.a;
}

// ---------------------------------------------------------------------------------------------------------------
// port 8703: THE ROOM ARENAS. Two arenas of 8 MB (taken the first time anything asks, so nothing is spent until a
// user comes), taking turns at each loading screen (5908's count): when room N+1 starts loading, room N's arena
// stays as it is (still shown, and the background load (6906) may still read it) and the other one, room N-1's, is
// emptied in one step and handed out for room N+1. PS2X_8703_OFF=1: every piece its own malloc, freed at the same
// loading screen. A lock: loading runs on more than one thread.
namespace
{
    std::mutex g_roomMutex8703;
    ShoArena g_room8703[2];
    bool g_roomMade8703 = false;
    unsigned long long g_roomLoad8703 = 0; // 5908's count the current arena began at
    int g_roomCur8703 = 0;
    bool g_roomOff8703 = false;

    unsigned long long roomLoads8703()
    {
#ifdef PS2X_ARENA_8700_COUNT
        return (unsigned long long)ps2xRoomLoadCount5908();
#else
        return 0ull;
#endif
    }

    // under the lock
    ShoArena &roomArena8703()
    {
        if (!g_roomMade8703)
        {
            const char *e = std::getenv("PS2X_8703_OFF");
            const bool off = (e && e[0] == '1') || sho_arena_off();
            g_roomOff8703 = off;
            sho_arena_init(&g_room8703[0], "room A", SHO_ARENA_KIND_CACHES, off ? 0u : (8u << 20));
            sho_arena_init(&g_room8703[1], "room B", SHO_ARENA_KIND_CACHES, 0u); // its block the first time it's used
            g_room8703[0].warnedFull = g_room8703[1].warnedFull = off ? 1 : 0; // (off: pieces are the plan, no warning)
            g_roomLoad8703 = roomLoads8703();
            g_roomMade8703 = true;
            std::fprintf(stderr, "[mem] port 8703: room arenas made (%s)\n", off ? "OFF: each piece its own malloc" : "2 x 8 MB, turns at loading screens; PS2X_8703_OFF=1: malloc");
        }
        const unsigned long long loads = roomLoads8703();
        if (loads != g_roomLoad8703)
        {
            ShoArena &old = g_room8703[g_roomCur8703];
            const int next = g_roomCur8703 ^ 1;
            ShoArena &n = g_room8703[next];
            std::fprintf(stderr, "[mem] port 8703: loading screen %llu: the room just left used %zu KB (kept until the next one); the room before it let go\n",
                         loads, sho_arena_in_use(&old) >> 10);
            sho_arena_reset(&n);
            if (!n.base && !g_roomOff8703) // its block the first time it's needed
            {
                sho_arena_init(&n, n.name, n.kind, 8u << 20);
                n.warnedFull = 0;
            }
            g_roomCur8703 = next;
            g_roomLoad8703 = loads;
        }
        return g_room8703[g_roomCur8703];
    }
} // namespace

void *ps2xRoomAlloc8703(std::size_t bytes)
{
    std::lock_guard<std::mutex> lock(g_roomMutex8703);
    ShoArena &a = roomArena8703();
    void *p = sho_arena_alloc(&a, bytes);
    sho_arena_report(&a);
    return p;
}

unsigned long long ps2xRoomArenaRoom8703()
{
    std::lock_guard<std::mutex> lock(g_roomMutex8703);
    roomArena8703();
    return g_roomLoad8703;
}

// For later ports and the debug DLL: the self-test's line.
extern "C" const char *ps2xArenaSelfTest8700() { return g_result8700; }
