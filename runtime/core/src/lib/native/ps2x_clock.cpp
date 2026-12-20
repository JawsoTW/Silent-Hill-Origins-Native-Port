// ps2x_clock.cpp (sho patch 4840): the game's clock, see ps2x_clock.h.
#include "ps2x_clock.h"
#include "ps2x_stall_8153.h" // port 8153
#include <atomic>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <limits>

namespace ps2x::clock
{
    namespace
    {
        uint64_t stdHostNs()
        {
            return static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(
                                             std::chrono::steady_clock::now().time_since_epoch())
                                             .count());
        }
        std::atomic<HostNsFn> g_source{stdHostNs};
        // port 4842: added to the source so the host time runs on without a jump when the platform swaps it in
        std::atomic<int64_t> g_sourceOffset{0};
        constexpr uint64_t kDefaultPeriodNs = 16683350ull; // NTSC vsync until the first one says otherwise
        constexpr uint64_t kEeClockHz = 294912000ull;
        // the frame the game is in: its start in game time and host time, and its length
        std::atomic<uint64_t> g_frameGameNs{0};
        std::atomic<uint64_t> g_frameHostNs{0};
        std::atomic<uint64_t> g_periodNs{kDefaultPeriodNs};
        std::atomic<uint64_t> g_lastGameNs{0}; // what gameNs() gave last (never goes back)
        std::atomic<bool> g_started{false};

        void start()
        {
            bool expected = false;
            if (g_started.compare_exchange_strong(expected, true))
                g_frameHostNs.store(hostNs());
        }
    }

    void setHostSource(HostNsFn fn)
    {
        // port 4842: the new source carries on from the time the old one had reached
        const uint64_t was = rawHostNs(); // (port 8153: the raw time)
        HostNsFn next = fn ? fn : stdHostNs;
        g_sourceOffset.store(static_cast<int64_t>(was) - static_cast<int64_t>(next()));
        g_source.store(next);
    }

    uint64_t rawHostNs() // port 8153: (was hostNs())
    {
        return static_cast<uint64_t>(static_cast<int64_t>(g_source.load(std::memory_order_relaxed)()) +
                                     g_sourceOffset.load(std::memory_order_relaxed));
    }

    uint64_t hostNs()
    {
        return ps2x_stall8153_adjust(rawHostNs()); // port 8153: a stuck window's time taken out
    }

    bool drivesTimers()
    {
        static const bool s_on = [] {
            const char *e = std::getenv("PS2X_4840_OFF");
            const bool off = e && e[0] == '1';
            std::cerr << "[clock] port 4840: the game's timers run on the game's own clock (its vsyncs, with the host's "
                         "time between them)"
                      << (off ? " is OFF (PS2X_4840_OFF=1: they count emulated CPU cycles)" : "") << std::endl;
            return !off;
        }();
        return s_on;
    }

    void vsync(uint64_t periodNs)
    {
        start();
        // the frame that ends now is a whole period of game time, however long it really took
        const uint64_t period = g_periodNs.load(std::memory_order_relaxed);
        g_frameGameNs.store(g_frameGameNs.load(std::memory_order_relaxed) + period, std::memory_order_relaxed);
        g_frameHostNs.store(hostNs(), std::memory_order_relaxed);
        if (periodNs)
            g_periodNs.store(periodNs, std::memory_order_relaxed);
    }

    uint64_t gameNs()
    {
        start();
        const uint64_t period = g_periodNs.load(std::memory_order_relaxed);
        const uint64_t host = hostNs();
        const uint64_t base = g_frameHostNs.load(std::memory_order_relaxed);
        uint64_t into = host > base ? host - base : 0u;
        if (into >= period)
            into = period - 1u; // never past the frame: the next vsync moves it on
        uint64_t t = g_frameGameNs.load(std::memory_order_relaxed) + into;
        uint64_t last = g_lastGameNs.load(std::memory_order_relaxed);
        while (t > last && !g_lastGameNs.compare_exchange_weak(last, t, std::memory_order_relaxed))
        {
        }
        return t > last ? t : last;
    }

    uint64_t gameEeCycles()
    {
        const uint64_t ns = gameNs();
        return ns / 1000000000ull * kEeClockHz + (ns % 1000000000ull) * kEeClockHz / 1000000000ull;
    }

    uint64_t hostNsWhenGameReaches(uint64_t targetGameNs)
    {
        start();
        const uint64_t frameGame = g_frameGameNs.load(std::memory_order_relaxed);
        const uint64_t period = g_periodNs.load(std::memory_order_relaxed);
        if (targetGameNs >= frameGame + period)
            return std::numeric_limits<uint64_t>::max();
        const uint64_t into = targetGameNs > frameGame ? targetGameNs - frameGame : 0u;
        return g_frameHostNs.load(std::memory_order_relaxed) + into;
    }
}
