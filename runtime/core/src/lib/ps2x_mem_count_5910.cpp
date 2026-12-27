// sho-decomp-clean port 5910: HOW MUCH OF THE PROGRAM'S RAM IS OUR OWN C++ MEMORY (12-03: "Any way to reduce the
// program's usage?"). The Ally X lobby run (12-03) had ~1.1 GB, ~1 GB of it "other": the C/C++ heap alone held 510 MB,
// and nothing said whether that was the game's own C++ code (the runtime, librw, raylib, SDL) or the GPU driver, which
// uses the same heap. This counts every C++ new / delete of the whole program and librw's own mallocs (its memory
// functions, ps2x_librw_bridge.cpp). The blocks stay plain malloc ones (nothing added in front, so a block may still be
// freed by code built elsewhere, a debug-tools DLL): the size comes from the C library (_msize / malloc_usable_size);
// each thread adds to its own number and puts it into the shared one every 256 KB, so no lock and almost no shared
// writes. The "[mem] where" line shows both; what's left of the heap is the GPU driver's and C libraries'.
// PS2X_5910_OFF=1: not counted (new / delete are then plain malloc / free; librw back to its own functions).
#include "ps2x_mem_5900.h"
#include "native/ps2x_allocs_12401.h" // port 12401: what is asked for per frame (log)

#include <atomic>
#include <cstdlib>
#include <new>
#include <cstdint>
#if defined(_WIN32)
#include <malloc.h> // _msize
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h> // port 5915: RtlCaptureStackBackTrace
#elif defined(__linux__)
#include <malloc.h> // malloc_usable_size
#endif

namespace
{
    thread_local int64_t t_delta5910 = 0;

    bool on5910()
    {
        static const int s_on = []
        {
            const char *e = std::getenv("PS2X_5910_OFF");
            return (e && e[0] == '1') ? 0 : 1;
        }();
        return s_on != 0;
    }

    inline size_t usable5910(void *p)
    {
#if defined(_WIN32)
        return p ? _msize(p) : 0u;
#elif defined(__linux__)
        return p ? malloc_usable_size(p) : 0u;
#else
        (void)p;
        return 0u;
#endif
    }

    inline void count5910(int64_t bytes)
    {
        int64_t d = t_delta5910 + bytes;
        if (d >= (256 << 10) || d <= -(256 << 10))
        {
            ps2xMemCppNow5910().fetch_add(d, std::memory_order_relaxed);
            d = 0;
        }
        t_delta5910 = d;
    }

    // port 5914: WHERE THE BIG C++ BLOCKS ARE MADE. The laptop's lobby run (12-03, 5910) had our own C++ memory climb
    // 52 -> 327-412 MB while the first room loaded, then fall back to ~110 MB: that climb is most of the program's
    // peak (911 MB). Each block of 1 MB or more is noted with the place in sho.exe that asked for it (the return
    // address of operator new); the where line lists the places holding the most, now and at their peak. Only big
    // blocks (rare) take the small lock; tables of fixed size, nothing allocated. PS2X_5914_OFF=1: not noted.
    // port 5915: blocks of 64 KB or more (was 1 MB: 5914's run showed the climb is mostly blocks under 1 MB), up to 32768
    // of them live, each place known by 3 steps of the call chain (who asked, who asked them, and one more: the code
    // behind a std::vector / std::string)
    constexpr size_t kBig5914 = 64u << 10;
    constexpr int kBlocks5914 = 32768, kSites5914 = 256;
    struct Block5914
    {
        void *p;
        int site;
        size_t bytes;
    };
    Block5914 g_blocks5914[kBlocks5914];
    Site5914 g_sites5914[kSites5914];
    std::atomic_flag g_lock5914 = ATOMIC_FLAG_INIT;
    struct Lock5914
    {
        Lock5914()
        {
            while (g_lock5914.test_and_set(std::memory_order_acquire))
            {
            }
        }
        ~Lock5914() { g_lock5914.clear(std::memory_order_release); }
    };
    bool on5914()
    {
        static const int s_on = []
        {
            const char *e = std::getenv("PS2X_5914_OFF");
            return (e && e[0] == '1') ? 0 : 1;
        }();
        return s_on != 0;
    }
    inline size_t slot5914(void *p) { return (reinterpret_cast<uintptr_t>(p) >> 16) * 0x9E3779B97F4A7C15ull >> 49; } // 15 bits
    void noteBig5914(void *p, size_t bytes, const uintptr_t *chain)
    {
        Lock5914 g;
        int site = -1;
        for (int i = 0; i < kSites5914; ++i)
            if ((g_sites5914[i].ret == chain[0] && g_sites5914[i].up1 == chain[1] && g_sites5914[i].up2 == chain[2]) ||
                g_sites5914[i].ret == 0u)
            {
                site = i;
                break;
            }
        if (site < 0)
            site = kSites5914 - 1; // (the last one takes the rest)
        Site5914 &st = g_sites5914[site];
        if (st.ret == 0u)
        {
            st.ret = chain[0];
            st.up1 = chain[1];
            st.up2 = chain[2];
        }
        st.live += static_cast<int64_t>(bytes);
        st.blocks += 1;
        if (st.live > st.peak)
            st.peak = st.live;
        for (size_t k = 0, i = slot5914(p); k < static_cast<size_t>(kBlocks5914); ++k, i = (i + 1) & (kBlocks5914 - 1))
            if (!g_blocks5914[i].p)
            {
                g_blocks5914[i] = Block5914{p, site, bytes};
                return;
            }
    }
    void forgetBig5914(void *p)
    {
        Lock5914 g;
        for (size_t k = 0, i = slot5914(p); k < static_cast<size_t>(kBlocks5914); ++k, i = (i + 1) & (kBlocks5914 - 1))
        {
            if (g_blocks5914[i].p == p)
            {
                Site5914 &st = g_sites5914[g_blocks5914[i].site];
                st.live -= static_cast<int64_t>(g_blocks5914[i].bytes);
                st.blocks -= 1;
                // (taken out by moving the later ones of the same run back: the table keeps no holes)
                size_t hole = i;
                for (size_t j = (i + 1) & (kBlocks5914 - 1); g_blocks5914[j].p; j = (j + 1) & (kBlocks5914 - 1))
                {
                    const size_t home = slot5914(g_blocks5914[j].p);
                    const bool between = hole <= j ? (home > hole && home <= j) : (home > hole || home <= j);
                    if (!between)
                    {
                        g_blocks5914[hole] = g_blocks5914[j];
                        hole = j;
                    }
                }
                g_blocks5914[hole] = Block5914{nullptr, 0, 0};
                return;
            }
            if (!g_blocks5914[i].p)
                return;
        }
    }

    void *alloc5910(size_t n, bool nothrow, const uintptr_t *chain = nullptr)
    {
        if (n == 0)
            n = 1;
        for (;;)
        {
            if (void *p = std::malloc(n))
            {
                if (on5910())
                {
                    const size_t got = usable5910(p);
                    count5910(static_cast<int64_t>(got));
                    if (got >= kBig5914 && chain && chain[0] && on5914()) // port 5914
                        noteBig5914(p, got, chain);
                }
                return p;
            }
            std::new_handler h = std::get_new_handler();
            if (!h)
            {
                if (nothrow)
                    return nullptr;
                throw std::bad_alloc();
            }
            h();
        }
    }

    void free5910(void *p)
    {
        if (!p)
            return;
        if (on5910())
        {
            const size_t got = usable5910(p);
            count5910(-static_cast<int64_t>(got));
            if (got >= kBig5914 && on5914()) // port 5914
                forgetBig5914(p);
        }
        std::free(p);
    }
}

// port 5915: the call chain of a big block (3 return addresses: operator new's caller first), asked only for big ones
#define PS2X_CHAIN5915(n, chain)                                                                                       \
    uintptr_t chain[3] = {reinterpret_cast<uintptr_t>(__builtin_return_address(0)), 0u, 0u};                           \
    if ((n) >= kBig5914 && on5914())                                                                                   \
        chain5915(chain);
namespace
{
    __attribute__((noinline)) void chain5915(uintptr_t *chain)
    {
#if defined(_WIN32)
        void *fr[3] = {};
        // skip this function and operator new: fr[0] is operator new's caller
        if (RtlCaptureStackBackTrace(2, 3, fr, nullptr) >= 1u)
            for (int i = 0; i < 3; ++i)
                chain[i] = reinterpret_cast<uintptr_t>(fr[i]);
#else
        (void)chain; // (only the caller, from __builtin_return_address)
#endif
    }
}
__attribute__((noinline)) void *operator new(size_t n)
{
    PS2X_CHAIN5915(n, chain)
    ps2xAlloc12401Host(n, chain[0]); // port 12401
    return alloc5910(n, false, chain);
}
__attribute__((noinline)) void *operator new[](size_t n)
{
    PS2X_CHAIN5915(n, chain)
    ps2xAlloc12401Host(n, chain[0]); // port 12401
    return alloc5910(n, false, chain);
}
void *operator new(size_t n, const std::nothrow_t &) noexcept
{
    try
    {
        return alloc5910(n, true);
    }
    catch (...)
    {
        return nullptr;
    }
}
void *operator new[](size_t n, const std::nothrow_t &) noexcept
{
    try
    {
        return alloc5910(n, true);
    }
    catch (...)
    {
        return nullptr;
    }
}
void operator delete(void *p) noexcept { free5910(p); }
void operator delete[](void *p) noexcept { free5910(p); }
void operator delete(void *p, size_t) noexcept { free5910(p); }
void operator delete[](void *p, size_t) noexcept { free5910(p); }
void operator delete(void *p, const std::nothrow_t &) noexcept { free5910(p); }
void operator delete[](void *p, const std::nothrow_t &) noexcept { free5910(p); }
// (the over-aligned forms, new(size_t, align_val_t) and their deletes, are left as they are: they pair only with each
// other, and are not counted)

// librw's memory functions (ps2x_librw_bridge.cpp passes these to Engine::init), counted on their own, the same way
// (plain malloc blocks: librw itself frees one with plain free(), gl3raster.cpp's GLES backing store).
void *ps2xRwMalloc5910(size_t n, uint32_t)
{
    void *p = std::malloc(n);
    ps2xMemRwNow5910().fetch_add(static_cast<int64_t>(usable5910(p)), std::memory_order_relaxed);
    return p;
}
void ps2xRwFree5910(void *p)
{
    ps2xMemRwNow5910().fetch_sub(static_cast<int64_t>(usable5910(p)), std::memory_order_relaxed);
    std::free(p);
}
void *ps2xRwRealloc5910(void *p, size_t n, uint32_t)
{
    const size_t old = usable5910(p);
    void *q = std::realloc(p, n);
    if (!q && n != 0u)
        return nullptr; // (p is still there, still counted)
    ps2xMemRwNow5910().fetch_add(static_cast<int64_t>(usable5910(q)) - static_cast<int64_t>(old), std::memory_order_relaxed);
    return q;
}

// port 5914: the places holding the most big C++ blocks (copied out under the lock), for the where line
int ps2xMemBigSites5914(Site5914 *out, int max)
{
    if (!on5914())
        return 0;
    Lock5914 g;
    int n = 0;
    for (int i = 0; i < kSites5914 && n < max; ++i)
        if (g_sites5914[i].ret)
            out[n++] = g_sites5914[i];
    return n;
}
