// sho-decomp-clean port 5900: a shared count of the PC's own memory, by kind, for the FPS counter (Insert) and the log.
// (12-02: "measure total RAM usage by category: textures, geometry, audio, IOP, caches, and runtime overhead".)
//
// How to count something (any thread, any file; this header needs nothing linked, so iop code can use it too):
//   ps2xMemAdd5900(PS2X_MEM_AUDIO, bytes);   when a buffer is made or grows
//   ps2xMemSub5900(PS2X_MEM_AUDIO, bytes);   when it is freed or shrinks
// or, for a cache that knows its own total, keep one Ps2xMemTracked5900 and call .set(total) whenever it changes
// (it adds or takes off only the difference, so it can be called as often as wanted).
// Count only memory in system RAM (not what lives on the GPU: the VRAM line of port 5302 shows that).
// The rest of the process's RAM (code, libraries, the GPU driver, anything not counted yet) shows as "other".
// Counting is a pair of relaxed atomic adds; nothing in the game reads it, and nothing changes when nobody counts.
#pragma once
#include <atomic>
#include <cstdint>

enum Ps2xMemCat5900
{
    PS2X_MEM_TEXTURES = 0, // pictures kept in RAM (librw images/rasters, 2D pictures, HD fonts and pictures)
    PS2X_MEM_GEOMETRY,     // models and level geometry copies kept in RAM
    PS2X_MEM_AUDIO,        // sound banks, streams, decoders, movie sound
    PS2X_MEM_DISC_IOP,     // disc reading (ISO, sector buffers) and the IOP's buffers
    PS2X_MEM_CACHES,       // other asset caches (files read once and kept, lookups)
    PS2X_MEM_PS2,          // the PS2's own memories: main RAM, scratchpad, IOP RAM, GS memory, VU memories
    PS2X_MEM_RUNTIME,      // the PC runtime's own buffers (frame lists, 2D call lists, logs, replays)
    PS2X_MEM_CATS
};

struct Ps2xMemSlot5900
{
    std::atomic<int64_t> now{0};
    std::atomic<int64_t> peak{0};
};

// (one set of counters for the whole program: an inline function's static is the same object in every file)
inline Ps2xMemSlot5900 *ps2xMemSlots5900()
{
    static Ps2xMemSlot5900 s_slots[PS2X_MEM_CATS];
    return s_slots;
}

inline void ps2xMemAdd5900(int cat, int64_t bytes)
{
    if (cat < 0 || cat >= PS2X_MEM_CATS || bytes == 0)
        return;
    Ps2xMemSlot5900 &s = ps2xMemSlots5900()[cat];
    const int64_t v = s.now.fetch_add(bytes, std::memory_order_relaxed) + bytes;
    int64_t p = s.peak.load(std::memory_order_relaxed);
    while (v > p && !s.peak.compare_exchange_weak(p, v, std::memory_order_relaxed))
    {
    }
}

inline void ps2xMemSub5900(int cat, int64_t bytes) { ps2xMemAdd5900(cat, -bytes); }

inline int64_t ps2xMemNow5900(int cat)
{
    return (cat >= 0 && cat < PS2X_MEM_CATS) ? ps2xMemSlots5900()[cat].now.load(std::memory_order_relaxed) : 0;
}

inline int64_t ps2xMemPeak5900(int cat)
{
    return (cat >= 0 && cat < PS2X_MEM_CATS) ? ps2xMemSlots5900()[cat].peak.load(std::memory_order_relaxed) : 0;
}

// One owner's share of a kind, for owners that know their own total (a cache, a pool): set(total) whenever it changes.
// Not thread-safe by itself: call it from the owner's thread, or under the owner's lock.
struct Ps2xMemTracked5900
{
    int cat;
    int64_t counted = 0;
    explicit Ps2xMemTracked5900(int c) : cat(c) {}
    void set(int64_t bytes)
    {
        if (bytes < 0)
            bytes = 0;
        ps2xMemAdd5900(cat, bytes - counted);
        counted = bytes;
    }
    void add(int64_t bytes) { set(counted + bytes); }
    ~Ps2xMemTracked5900() { set(0); }
    Ps2xMemTracked5900(const Ps2xMemTracked5900 &) = delete;
    Ps2xMemTracked5900 &operator=(const Ps2xMemTracked5900 &) = delete;
};

// port 5908: ROOM LOADS (12-02 4:21 PM CT: "free what's not used. There are per room loading screens"). The count
// of loading screens seen so far (a load going on with nothing 3D on screen and no movie: 0270's signs, on the game
// thread). A cache can keep the count it last saw and let go of what it holds when the count moves: nothing is being
// drawn then, so what's needed again is made again behind the loading screen, not mid-play.
inline std::atomic<uint64_t> &ps2xRoomLoads5908()
{
    static std::atomic<uint64_t> s_n{0};
    return s_n;
}
inline uint64_t ps2xRoomLoadCount5908() { return ps2xRoomLoads5908().load(std::memory_order_relaxed); }

// port 5909: NAMES FOR BIG BLOCKS, so the "[mem] where" line can say what each big piece of the program's memory is
// (12-03: "Any way to reduce the program's usage?": first see what it is). Any file can name a block it made:
//   ps2xMemName5909(ptr, bytes, "PS2 main RAM");   (a string that lives for the whole run)
//   ps2xMemUnname5909(ptr);                        when it is freed
// Up to 128 names. Nothing reads them but the where line.
struct Ps2xMemNameSlot5909
{
    std::atomic<uintptr_t> at{0};
    std::atomic<size_t> bytes{0};
    std::atomic<const char *> name{nullptr};
};
inline Ps2xMemNameSlot5909 *ps2xMemNameSlots5909()
{
    static Ps2xMemNameSlot5909 s_slots[128];
    return s_slots;
}
inline void ps2xMemName5909(const void *p, size_t bytes, const char *name)
{
    if (!p || !name)
        return;
    Ps2xMemNameSlot5909 *s = ps2xMemNameSlots5909();
    for (int i = 0; i < 128; ++i)
    {
        uintptr_t empty = 0;
        if (s[i].at.load(std::memory_order_relaxed) == 0u &&
            s[i].at.compare_exchange_strong(empty, reinterpret_cast<uintptr_t>(p), std::memory_order_relaxed))
        {
            s[i].bytes.store(bytes, std::memory_order_relaxed);
            s[i].name.store(name, std::memory_order_release);
            return;
        }
    }
}
inline void ps2xMemUnname5909(const void *p)
{
    if (!p)
        return;
    Ps2xMemNameSlot5909 *s = ps2xMemNameSlots5909();
    for (int i = 0; i < 128; ++i)
        if (s[i].at.load(std::memory_order_relaxed) == reinterpret_cast<uintptr_t>(p))
        {
            s[i].name.store(nullptr, std::memory_order_relaxed);
            s[i].at.store(0u, std::memory_order_release);
            return;
        }
}

// port 5910 (ps2x_mem_count_5910.cpp): the whole program's C++ new/delete bytes now, and librw's own mallocs now
inline std::atomic<int64_t> &ps2xMemCppNow5910()
{
    static std::atomic<int64_t> s_n{0};
    return s_n;
}
inline std::atomic<int64_t> &ps2xMemRwNow5910()
{
    static std::atomic<int64_t> s_n{0};
    return s_n;
}

// port 5914 (ps2x_mem_count_5910.cpp): a place in the program that made C++ blocks of 1 MB or more, and how much of
// them it holds now and held at most
struct Site5914
{
    uintptr_t ret = 0; // the return address of operator new (where the program asked)
    uintptr_t up1 = 0, up2 = 0; // port 5915: who called that, and who called them (0: not known)
    int64_t live = 0, peak = 0;
    int64_t blocks = 0;
};
int ps2xMemBigSites5914(Site5914 *out, int max);
