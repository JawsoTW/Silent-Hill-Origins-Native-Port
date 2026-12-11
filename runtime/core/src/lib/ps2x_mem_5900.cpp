// sho-decomp-clean port 5900: how much RAM the game uses, now and at its peak, split by kind (ps2x_mem_5900.h), for the
// FPS counter (Insert) and the log. The whole-program numbers come from the system:
//   Windows: GetProcessMemoryInfo (K32, in kernel32: nothing new to link): private bytes = this program's own memory
//            (Task Manager's "Commit size"), its peak; and the working set (what is in RAM right now), its peak.
//   Linux:   /proc/self/status: VmRSS / VmHWM (in RAM now / peak) and RssAnon (this program's own).
// Asked at most twice a second. The log gets one "[mem]" line every 30 seconds, one each time the peak has grown by
// 64 MB since the last such line (with what each kind held at that moment), and one at exit with every peak.
// PS2X_5900_OFF=1: nothing asked, nothing shown or logged (the counts themselves still add up; nothing reads them).
// Nothing in the game reads any of this.
#include "ps2x_mem_5900.h"
#include "ps2x_debug_tools.h" // port 6405: repeated diagnostic lines only with debug\sho_debug.dll

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <mutex>
#include <thread> // port 5907
#include <atomic>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <psapi.h>
#include <tlhelp32.h> // port 5905
#endif
#if defined(__linux__)
#include <malloc.h> // port 5905
#endif

struct Ps2xMemProcess5900 // (the same as in ps2_runtime.cpp)
{
    double privateMb = -1.0, privatePeakMb = -1.0, inRamMb = -1.0, inRamPeakMb = -1.0;
};
struct Ps2xVram5302 // port 5912: (the same as in ps2x_vram.cpp / ps2_runtime.cpp)
{
    double dedicatedMb = -1.0, sharedMb = -1.0, totalMb = -1.0, freeMb = -1.0;
    bool wholeGpu = false;
};
bool ps2xVramQuery5302(Ps2xVram5302 &out); // (ps2x_vram.cpp: the window's thread)

namespace
{
    constexpr double kMb = 1024.0 * 1024.0;
    const char *const kNames[PS2X_MEM_CATS] = {"textures", "geometry", "audio", "disc+IOP", "caches", "PS2 memory", "runtime"};

    bool off5900()
    {
        static const bool s_off = []
        {
            const char *e = std::getenv("PS2X_5900_OFF");
            return e && e[0] == '1';
        }();
        return s_off;
    }

    bool askSystem(Ps2xMemProcess5900 &out)
    {
#if defined(_WIN32)
        PROCESS_MEMORY_COUNTERS_EX pmc{};
        pmc.cb = sizeof pmc;
        if (!K32GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS *>(&pmc), sizeof pmc))
            return false;
        out.privateMb = static_cast<double>(pmc.PrivateUsage) / kMb;
        out.privatePeakMb = static_cast<double>(pmc.PeakPagefileUsage) / kMb; // (the peak of the private bytes)
        out.inRamMb = static_cast<double>(pmc.WorkingSetSize) / kMb;
        out.inRamPeakMb = static_cast<double>(pmc.PeakWorkingSetSize) / kMb;
        return true;
#elif defined(__linux__)
        std::FILE *f = std::fopen("/proc/self/status", "r");
        if (!f)
            return false;
        char line[256];
        double rss = -1.0, hwm = -1.0, anon = -1.0;
        while (std::fgets(line, sizeof line, f))
        {
            double kb = 0.0;
            if (std::sscanf(line, "VmRSS: %lf", &kb) == 1)
                rss = kb / 1024.0;
            else if (std::sscanf(line, "VmHWM: %lf", &kb) == 1)
                hwm = kb / 1024.0;
            else if (std::sscanf(line, "RssAnon: %lf", &kb) == 1)
                anon = kb / 1024.0;
        }
        std::fclose(f);
        out.inRamMb = rss;
        out.inRamPeakMb = hwm;
        out.privateMb = anon >= 0.0 ? anon : rss;
        static double s_peakAnon = 0.0; // (Linux keeps no peak of RssAnon: ours, from what we've seen)
        if (out.privateMb > s_peakAnon)
            s_peakAnon = out.privateMb;
        out.privatePeakMb = anon >= 0.0 ? s_peakAnon : hwm;
        return rss >= 0.0;
#else
        (void)out;
        return false;
#endif
    }

    std::mutex s_lock;
    Ps2xMemProcess5900 s_last;
    bool s_have = false;
    std::chrono::steady_clock::time_point s_asked, s_logged;
    bool s_started = false;
    double s_peakLogged = 0.0;

    double counted()
    {
        double sum = 0.0;
        for (int c = 0; c < PS2X_MEM_CATS; ++c)
            sum += static_cast<double>(ps2xMemNow5900(c));
        return sum / kMb;
    }

    // port 5905: where the RAM sits that no kind counts ("other"): the C/C++ heap (malloc / new: ours, raylib's, librw's,
    // the libraries'), the other heaps (the GPU driver's own and the system's), and private memory taken outside any heap
    // (VirtualAlloc: the GPU driver's buffers, big blocks), by size, with the largest ones, and the thread and handle
    // counts (a leaked thread or object shows there). Every [mem] line (every 30 s and each new peak), not each frame;
    // read without locking anything the game uses (VirtualQuery, HeapSummary; a few ms). PS2X_5905_OFF=1: not logged.
    uint64_t s_frames5905 = 0, s_framesAtLine5905 = 0; // port 5905: window frames (a leak per frame shows by them)
    std::chrono::steady_clock::time_point s_lineAt5905{};

    // port 5907: the where line took 79-119 ms on the window's thread (12-02 laptop run): a hitch every 30 s. Now it
    // runs on a helper thread of its own (one at a time; a line that comes while one is running is skipped), each part
    // is timed in the line, and the thread count (a snapshot of every thread on the PC) is left out (it stayed at ~47).
    // The heaps' sizes (HeapSummary walks a heap under its lock) are asked only every 2 minutes and at exit.
    // PS2X_5907_OFF=1: on the window's thread, every line, as 5905.
    bool on5907()
    {
        static const bool v = [] { const char *e = std::getenv("PS2X_5907_OFF"); return !(e && e[0] == '1'); }();
        return v;
    }
    std::atomic<bool> s_busy5907{false};
    std::chrono::steady_clock::time_point s_heapsAt5907{};

    void whereWork5905(unsigned long long frames, double secs, bool heapsToo, bool threadsToo)
    {
        const auto t0 = std::chrono::steady_clock::now();
        double msHeaps = 0.0, msWalk = 0.0;
#if defined(_WIN32)
        using Summary = BOOL(WINAPI *)(HANDLE, DWORD, void *);
        struct HeapSummary5905
        {
            DWORD cb;
            SIZE_T cbAllocated, cbCommitted, cbReserved, cbMaxReserve;
        };
        static const Summary s_summary = reinterpret_cast<Summary>(reinterpret_cast<void *>(
            GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "HeapSummary")));
        double crtAlloc = -1.0, crtCommit = -1.0, otherCommit = 0.0, heapCommit = 0.0;
        int others = 0;
        HANDLE heaps[64];
        const DWORD nh = std::min<DWORD>(GetProcessHeaps(64, heaps), 64u);
        const HANDLE ph = GetProcessHeap();
        for (DWORD i = 0; i < nh && s_summary && heapsToo; ++i)
        {
            HeapSummary5905 hs{};
            hs.cb = sizeof hs;
            if (!s_summary(heaps[i], 0, &hs))
                continue;
            heapCommit += static_cast<double>(hs.cbCommitted) / kMb;
            if (heaps[i] == ph)
            {
                crtAlloc = static_cast<double>(hs.cbAllocated) / kMb;
                crtCommit = static_cast<double>(hs.cbCommitted) / kMb;
            }
            else
            {
                otherCommit += static_cast<double>(hs.cbCommitted) / kMb;
                ++others;
            }
        }
        msHeaps = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
        const auto tWalk = std::chrono::steady_clock::now();
        // private committed memory, by allocation (VirtualQuery walks the address space in order: one allocation's
        // regions come together)
        struct Big
        {
            const void *base = nullptr;
            size_t committed = 0, reserved = 0;
        };
        constexpr int kTop = 10; // port 5909: 10 (was 6), each with its name when a file named a block in it
        Big top[kTop];
        size_t bucketN[3] = {}, bucketB[3] = {}, privTotal = 0;
        const void *curBase = nullptr;
        size_t curCommit = 0, curReserve = 0;
        size_t exeImage = 0, dllImage = 0, mapped = 0; // port 5909: not private (the files on disk back them), in RAM
        const uintptr_t exeBase = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
        auto close = [&]()
        {
            if (!curBase || curCommit == 0)
                return;
            const int b = curCommit < (1u << 20) ? 0 : curCommit < (16u << 20) ? 1 : 2;
            ++bucketN[b];
            bucketB[b] += curCommit;
            privTotal += curCommit;
            for (int i = 0; i < kTop; ++i)
                if (curCommit > top[i].committed)
                {
                    for (int j = kTop - 1; j > i; --j)
                        top[j] = top[j - 1];
                    top[i] = Big{curBase, curCommit, curReserve};
                    break;
                }
        };
        MEMORY_BASIC_INFORMATION mbi;
        const uint8_t *a = nullptr;
        while (VirtualQuery(a, &mbi, sizeof mbi) == sizeof mbi)
        {
            if (mbi.AllocationBase != curBase)
            {
                close();
                curBase = mbi.AllocationBase;
                curCommit = curReserve = 0;
            }
            if (mbi.State != MEM_FREE && mbi.Type == MEM_PRIVATE)
            {
                curReserve += mbi.RegionSize;
                if (mbi.State == MEM_COMMIT)
                    curCommit += mbi.RegionSize;
            }
            else if (mbi.State == MEM_COMMIT && mbi.Type == MEM_IMAGE) // port 5909
                (reinterpret_cast<uintptr_t>(mbi.AllocationBase) == exeBase ? exeImage : dllImage) += mbi.RegionSize;
            else if (mbi.State == MEM_COMMIT && mbi.Type == MEM_MAPPED)
                mapped += mbi.RegionSize;
            const uint8_t *next = static_cast<const uint8_t *>(mbi.BaseAddress) + mbi.RegionSize;
            if (next <= a)
                break;
            a = next;
        }
        close();
        msWalk = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - tWalk).count();
        int threads = -1;
        const HANDLE snap = threadsToo ? CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0) : INVALID_HANDLE_VALUE;
        if (snap != INVALID_HANDLE_VALUE)
        {
            THREADENTRY32 te{};
            te.dwSize = sizeof te;
            const DWORD me = GetCurrentProcessId();
            threads = 0;
            for (BOOL ok = Thread32First(snap, &te); ok; ok = Thread32Next(snap, &te))
                threads += te.th32OwnerProcessID == me;
            CloseHandle(snap);
        }
        DWORD handles = 0;
        GetProcessHandleCount(GetCurrentProcess(), &handles);
        char big[1200];
        int n = 0;
        for (int i = 0; i < kTop && top[i].base && n < static_cast<int>(sizeof big); ++i)
        {
            // port 5909: the name of a block a file named inside this allocation (the biggest one)
            const char *nm = nullptr;
            size_t nmBytes = 0;
            const uintptr_t lo = reinterpret_cast<uintptr_t>(top[i].base), hi = lo + top[i].reserved;
            const Ps2xMemNameSlot5909 *ns = ps2xMemNameSlots5909();
            for (int k = 0; k < 128; ++k)
            {
                const uintptr_t at = ns[k].at.load(std::memory_order_acquire);
                const char *kn = ns[k].name.load(std::memory_order_acquire);
                const size_t kb = ns[k].bytes.load(std::memory_order_relaxed);
                if (at >= lo && at < hi && kn && kb > nmBytes)
                {
                    nm = kn;
                    nmBytes = kb;
                }
            }
            for (DWORD h = 0; !nm && h < nh; ++h) // a heap's first block starts at its handle
                if (reinterpret_cast<uintptr_t>(heaps[h]) == lo)
                    nm = heaps[h] == ph ? "the C/C++ heap's first block" : "another heap's first block";
            n += std::snprintf(big + n, sizeof big - n, "%s%p %.1f/%.1f%s%s%s", i ? ", " : "", top[i].base,
                               static_cast<double>(top[i].committed) / kMb, static_cast<double>(top[i].reserved) / kMb,
                               nm ? " (" : "", nm ? nm : "", nm ? ")" : "");
        }
        if (n >= static_cast<int>(sizeof big))
            big[sizeof big - 1] = 0;
        // port 5909: every named block, wherever it is (inside a heap or on its own)
        char named[1200];
        int nn = 0;
        named[0] = 0;
        {
            const Ps2xMemNameSlot5909 *ns = ps2xMemNameSlots5909();
            for (int k = 0; k < 128 && nn < static_cast<int>(sizeof named); ++k)
            {
                const char *kn = ns[k].name.load(std::memory_order_acquire);
                if (!kn || ns[k].at.load(std::memory_order_relaxed) == 0u)
                    continue;
                nn += std::snprintf(named + nn, sizeof named - nn, "%s%s %.1f", nn ? ", " : "", kn,
                                    static_cast<double>(ns[k].bytes.load(std::memory_order_relaxed)) / kMb);
            }
            if (nn >= static_cast<int>(sizeof named))
                named[sizeof named - 1] = 0;
        }
        // port 5914: where the big C++ blocks (1 MB+) were made, by the most each place ever held (offsets in sho.exe:
        // llvm-symbolizer / the build's map name the function)
        char sites[1800] = "";
        {
            Site5914 st[256];
            const int ns = ps2xMemBigSites5914(st, 256);
            std::sort(st, st + ns, [](const Site5914 &a, const Site5914 &b) { return a.peak > b.peak; });
            int k = 0;
            for (int i = 0; i < ns && i < 16 && k < static_cast<int>(sizeof sites); ++i)
            {
                // port 5915: the chain, caller first ("<" = called from); 0 when not known
                auto off = [&](uintptr_t a) { return static_cast<unsigned long long>(a ? a - exeBase : 0u); };
                k += std::snprintf(sites + k, sizeof sites - k, "%s+0x%llx<+0x%llx<+0x%llx %.1f now/%.1f peak (%lld)", i ? ", " : "",
                                   off(st[i].ret), off(st[i].up1), off(st[i].up2), static_cast<double>(st[i].live) / kMb,
                                   static_cast<double>(st[i].peak) / kMb, static_cast<long long>(st[i].blocks));
            }
            if (k >= static_cast<int>(sizeof sites))
                sites[sizeof sites - 1] = 0;
            if (ns)
                std::fprintf(stderr, "[mem] where the big C++ blocks were made (sho.exe offset: MB now/at most (blocks now)): %s (port 5914)\n", sites);
        }
        std::fprintf(stderr, "[mem] where, not private (backed by files, in RAM when used): sho.exe's code and data %.0f MB, "
                             "libraries' (GPU driver, system) %.0f MB, mapped files %.0f MB. Named blocks, MB: %s. Our own: C++ new %.0f MB, "
                             "librw %.0f MB (port 5910; the rest of the C/C++ heap is the GPU driver's and C libraries') (port 5909)\n",
                     static_cast<double>(exeImage) / kMb, static_cast<double>(dllImage) / kMb, static_cast<double>(mapped) / kMb,
                     nn ? named : "none", static_cast<double>(ps2xMemCppNow5910().load(std::memory_order_relaxed)) / kMb,
                     static_cast<double>(ps2xMemRwNow5910().load(std::memory_order_relaxed)) / kMb);
        const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
        // port 5918: a line that skipped the heap walk or the thread count (5907) printed -1 there (Ally 12-03): it
        // shows the last values asked now, marked as such. PS2X_5918_OFF=1: -1 as before
        static const bool s_off5918 = [] { const char *e = std::getenv("PS2X_5918_OFF"); return e && e[0] == '1'; }();
        static bool s_haveHeaps5918 = false, s_haveThreads5918 = false;
        static double s_crtAlloc5918 = 0, s_crtCommit5918 = 0, s_otherCommit5918 = 0, s_outside5918 = 0;
        static int s_others5918 = 0, s_threads5918 = 0;
        double outside = heapsToo ? static_cast<double>(privTotal) / kMb - heapCommit : -1.0;
        const char *note5918 = !heapsToo ? "; heaps not asked this time (every 2 min, port 5907): -1" : "";
        if (!s_off5918)
        {
            if (heapsToo)
            {
                s_haveHeaps5918 = true;
                s_crtAlloc5918 = crtAlloc;
                s_crtCommit5918 = crtCommit;
                s_otherCommit5918 = otherCommit;
                s_others5918 = others;
                s_outside5918 = outside;
            }
            else if (s_haveHeaps5918)
            {
                crtAlloc = s_crtAlloc5918;
                crtCommit = s_crtCommit5918;
                otherCommit = s_otherCommit5918;
                others = s_others5918;
                outside = s_outside5918;
                note5918 = "; heap numbers from the last line that asked (every 2 min, port 5907/5918)";
            }
            else
                note5918 = "; heaps not asked yet (every 2 min, port 5907/5918)";
            if (threads >= 0)
            {
                s_haveThreads5918 = true;
                s_threads5918 = threads;
            }
            else if (s_haveThreads5918)
                threads = s_threads5918;
        }
        std::fprintf(stderr, "[mem] where: C/C++ heap %.0f MB in use, %.0f committed; %d other heaps (GPU driver, system) %.0f "
                             "committed; private memory outside the heaps %.0f MB; private allocations: %zu under 1 MB (%.0f MB), "
                             "%zu of 1-16 MB (%.0f MB), %zu of 16 MB+ (%.0f MB); largest (committed/reserved MB): %s; threads %d, "
                             "handles %lu; %llu frames in %.0f s since the last line (%.1f ms: heaps %.1f, walk %.1f%s) (port 5905)\n",
                     crtAlloc, crtCommit, others, otherCommit, outside, bucketN[0],
                     static_cast<double>(bucketB[0]) / kMb, bucketN[1], static_cast<double>(bucketB[1]) / kMb, bucketN[2],
                     static_cast<double>(bucketB[2]) / kMb, big, threads, static_cast<unsigned long>(handles), frames, secs, ms, msHeaps, msWalk,
                     note5918);
#elif defined(__linux__) && defined(__GLIBC__) && (__GLIBC__ > 2 || (__GLIBC__ == 2 && __GLIBC_MINOR__ >= 33))
        const struct mallinfo2 mi = mallinfo2();
        const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
        std::fprintf(stderr, "[mem] where: C/C++ heap %.0f MB in use (%.0f MB from the system, %.0f MB in big blocks); %llu frames in %.0f s since the last line (%.1f ms) (port 5905)\n",
                     static_cast<double>(mi.uordblks + mi.hblkhd) / kMb, static_cast<double>(mi.arena + mi.hblkhd) / kMb,
                     static_cast<double>(mi.hblkhd) / kMb, frames, secs, ms);
#else
        (void)t0;
        (void)frames;
        (void)secs;
#endif
        (void)heapsToo;
        (void)threadsToo;
        (void)msHeaps;
        (void)msWalk;
    }

    void whereLine5905(bool atExit = false)
    {
        static const bool s_off = [] { const char *e = std::getenv("PS2X_5905_OFF"); return e && e[0] == '1'; }();
        if (s_off)
            return;
        const auto t0 = std::chrono::steady_clock::now();
        const double secs = s_lineAt5905.time_since_epoch().count() ? std::chrono::duration<double>(t0 - s_lineAt5905).count() : 0.0;
        const unsigned long long frames = static_cast<unsigned long long>(s_frames5905 - s_framesAtLine5905);
        if (!on5907() || atExit)
        {
            s_lineAt5905 = t0;
            s_framesAtLine5905 = s_frames5905;
            whereWork5905(frames, secs, true, !on5907());
            return;
        }
        if (s_busy5907.exchange(true))
            return; // (the last one still running: this one skipped)
        s_lineAt5905 = t0;
        s_framesAtLine5905 = s_frames5905;
        const bool heaps = !s_heapsAt5907.time_since_epoch().count() ||
                           std::chrono::duration<double>(t0 - s_heapsAt5907).count() >= 120.0;
        if (heaps)
            s_heapsAt5907 = t0;
        try
        {
            std::thread([frames, secs, heaps]
                        {
                            whereWork5905(frames, secs, heaps, false);
                            s_busy5907.store(false);
                        })
                .detach();
        }
        catch (...)
        {
            s_busy5907.store(false);
        }
    }

    void logLine(const char *why, const Ps2xMemProcess5900 &p, bool peaks)
    {
        // port 6405: the [mem] RAM-by-kind lines every 30 s and the where line (5905 / 5907) are debug detail: only
        // with the debug tools (debug\sho_debug.dll); the FPS counter's own lines are not changed
        if (!ps2xDebugTools())
            return;
        char kinds[512];
        int n = 0;
        for (int c = 0; c < PS2X_MEM_CATS && n < static_cast<int>(sizeof kinds); ++c)
        {
            const double v = static_cast<double>(peaks ? ps2xMemPeak5900(c) : ps2xMemNow5900(c)) / kMb;
            n += std::snprintf(kinds + n, sizeof kinds - n, "%s%s %.1f", c ? ", " : "", kNames[c], v);
        }
        char other[96] = "";
        if (!peaks)
            std::snprintf(other, sizeof other, "; other %.0f (code, libraries, GPU driver, not counted yet)", p.privateMb - counted());
        // port 5912: the video memory beside it (the FPS counter's VRAM line: the driver's own count for this program;
        // on a GPU that shares the PC's RAM, as the Ally X's, the "shared" part is PC RAM too). Not at exit (no window).
        char vram[128] = "";
        static const bool s_off5912 = [] { const char *e = std::getenv("PS2X_5912_OFF"); return e && e[0] == '1'; }();
        Ps2xVram5302 v;
        if (!peaks && !s_off5912 && std::strncmp(why, "at exit", 7) != 0 && ps2xVramQuery5302(v) && !v.wholeGpu && v.dedicatedMb >= 0.0)
            std::snprintf(vram, sizeof vram, "; VRAM %.0f MB + %.0f MB of PC RAM for the GPU (port 5912)", v.dedicatedMb, v.sharedMb);
        std::fprintf(stderr, "[mem] %s: RAM %.0f MB (peak %.0f MB; in RAM now %.0f, peak %.0f). %s by kind, MB: %s%s%s (port 5900)\n",
                     why, p.privateMb, p.privatePeakMb, p.inRamMb, p.inRamPeakMb, peaks ? "Peaks" : "Now", kinds, other, vram);
        if (!peaks)
            whereLine5905(std::strncmp(why, "at exit", 7) == 0); // port 5905 (port 5907: at exit on this thread)
    }

    void atExit()
    {
        static std::atomic<bool> s_once{false}; // port 5913: from main() before its _Exit, or the C library's atexit
        if (s_once.exchange(true))
            return;
        Ps2xMemProcess5900 p;
        if (askSystem(p))
        {
            logLine("at exit, now", p, false);
            logLine("at exit, each kind's own peak", p, true);
        }
    }
}

// port 5913: THE AT-EXIT LINES WRITTEN: main() ends with std::_Exit, which skips the C library's atexit list, so the
// "[mem] at exit" lines (now and each kind's peak) never came (laptop 12-03, runs C/D). main() calls this just before
// its _Exit; once only. PS2X_5900_OFF=1, or nothing counted yet (no window loop ran): nothing.
void ps2xMemAtExit5900()
{
    if (off5900())
        return;
    {
        std::lock_guard<std::mutex> g(s_lock);
        if (!s_started)
            return;
    }
    atExit();
    std::fflush(stderr);
}

// Every frame from the window loop (cheap: the system is asked twice a second at most).
void ps2xMemTick5900()
{
    if (off5900())
        return;
    const auto now = std::chrono::steady_clock::now();
    std::lock_guard<std::mutex> g(s_lock);
    ++s_frames5905; // port 5905
    if (!s_started)
    {
        s_started = true;
        s_asked = s_logged = now;
        s_have = askSystem(s_last);
        std::fprintf(stderr, "[mem] port 5900: RAM by kind in the FPS counter (Insert) and here every 30 s%s\n",
                     s_have ? "" : " (the system's RAM figure can't be read here: kinds only)");
        if (s_have)
            logLine("start", s_last, false);
        std::atexit(atExit);
        return;
    }
    { // port 5908: at each loading screen the C/C++ heap's free memory goes back to the system (HeapCompact /
      // malloc_trim, on a helper thread: nothing is being drawn then), and a [mem] line says what's left
        static uint64_t s_loads5908 = 0;
        const uint64_t loads = ps2xRoomLoadCount5908();
        if (loads != s_loads5908)
        {
            s_loads5908 = loads;
            try
            {
                std::thread([loads]
                            {
#if defined(_WIN32)
                                const SIZE_T largest = HeapCompact(GetProcessHeap(), 0);
                                std::fprintf(ps2xDiagLog(), "[mem] port 5908: loading screen %llu: the C/C++ heap's free memory given back "
                                                     "(largest free block now %.1f MB)\n",
                                             static_cast<unsigned long long>(loads), static_cast<double>(largest) / kMb);
#elif defined(__linux__) && defined(__GLIBC__)
                                malloc_trim(0);
                                std::fprintf(ps2xDiagLog(), "[mem] port 5908: loading screen %llu: the C/C++ heap's free memory given back\n",
                                             static_cast<unsigned long long>(loads));
#else
                                (void)loads;
#endif
                            })
                    .detach();
            }
            catch (...)
            {
            }
            s_logged = now - std::chrono::seconds(28); // (the next [mem] line in ~2 s: what the load left)
        }
    }
    if (std::chrono::duration<double>(now - s_asked).count() < 0.5)
        return;
    s_asked = now;
    s_have = askSystem(s_last);
    if (!s_have)
        return;
    if (s_last.privateMb >= s_peakLogged + 64.0)
    {
        s_peakLogged = s_last.privateMb;
        logLine("new peak", s_last, false);
    }
    else if (std::chrono::duration<double>(now - s_logged).count() >= 30.0)
        logLine("every 30 s", s_last, false);
    else
        return;
    s_logged = now;
}

// For the FPS counter: false when off or the system can't say.
bool ps2xMemQuery5900(Ps2xMemProcess5900 &out)
{
    if (off5900())
        return false;
    std::lock_guard<std::mutex> g(s_lock);
    if (!s_have)
        return false;
    out = s_last;
    return true;
}

// For the FPS counter's kinds line: MB of each kind now, and what's left over ("other").
void ps2xMemKinds5900(double *mbOut, double *otherMbOut)
{
    for (int c = 0; c < PS2X_MEM_CATS; ++c)
        mbOut[c] = static_cast<double>(ps2xMemNow5900(c)) / kMb;
    std::lock_guard<std::mutex> g(s_lock);
    *otherMbOut = s_have ? s_last.privateMb - counted() : -1.0;
}
