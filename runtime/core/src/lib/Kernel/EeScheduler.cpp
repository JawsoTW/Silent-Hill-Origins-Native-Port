#include "ps2x_profile.h" // port 6629
#include <string>
#include "ps2x_debug_tools.h" // port 6404: debug / test switches need debug\sho_debug.dll
#include <cstdlib>
#include <vector>
#include <sstream>
#include <iostream>
#include <atomic>
#include "../native/ps2x_dbg_12800.h" // port 12800: the in-game debugger holds, steps and slows the vsyncs
#include <thread>
#include "runtime/ee_scheduler.h"
#include "../native/ps2x_clock.h" // sho patch 4840
#include "../native/ps2x_cpu_9980.h" // port 9980: CPU time by part (pacing waits, game frames)
#include "../native/ps2x_prof_12900.h" // port 12900: sampling profiler (top functions in the log)
#include "../native/ps2x_memmap_12903.h" // port 12903: RAM by owner on Linux (log)

#include "ps2_log.h"
#include "ps2_runtime_macros.h"

#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <exception> // port 5511
#include <memory>    // port 5511
#include <map>       // port 5533


extern std::atomic<bool> g_ps2xFastForward;   // ps2_runtime.cpp: ` held (or PS2X_FAST_FORWARD)
void ps2xCaptureOnVSync(uint64_t tick); // frame capture (ps2_vif1_interpreter.cpp)
extern std::atomic<uint64_t> g_ps2xStatIdleNs; // [perf] (ps2_vif1_interpreter.cpp)
extern std::atomic<uint64_t> g_ps2xGfxWaitChargeNs; // sho patch 0180 (ps2_vif1_interpreter.cpp)
extern std::atomic<int> g_ps2xTurnThread8106;          // port 8106 (ps2_runtime.cpp): thread in its frame turn, else 0
extern std::atomic<uint64_t> g_ps2xTurnSkipped8106;    // port 8106: EE cycles skipped there (log)
bool ps2xOn8106();
extern std::atomic<int> g_ps2xGsKick8117; // port 8117 (ps2_runtime.cpp)
bool ps2xOn8117();
thread_local bool t_ps2xSkipGsRunner9610 = false; // port 9610 (set by PS2Runtime::drainCompletedDmacHandlers)
extern std::atomic<int> g_ps2xActivity;
extern std::atomic<const uint32_t *> g_ps2xSamplePc;


// sho patch 0124: the librw bridge (ps2x_librw_bridge.cpp)
extern std::atomic<uint32_t> g_ps2xLibrwWaitRet;
void ps2xLibrwResumedAt(uint8_t *rdram, uint32_t pc, uint32_t sp, uint32_t v0);

// sho-decomp-clean port 5511: with hand-written game code on (ps2x_decomp.cpp sets g_ps2xFibers5511), each
// scheduler step runs on a host stack of its own (EeFiber5511.cpp). A hand-written function that has to wait
// (base patch 0003, waitInPlace) then leaves its frames on that stack and the scheduler goes on on its own stack,
// so any thread can run next; when the waiting thread runs again at the same depth its stack is switched back to.
// Before (and still with no hand-written code, or PS2X_5511_OFF=1) the scheduler ran nested on top of the waiting
// frames, so a thread waiting further out could not go on until every one waiting above it had: two of the game's
// thread loops waiting for each other never woke (5509 kept those recompiled) and the others ran late.
namespace ps2x_ee5511
{
    struct EeFiber;
    EeFiber *eeFiberCreate(void (*entry)(void *), void *arg, size_t stackBytes);
    void eeFiberSwitchTo(EeFiber *fiber);
    void eeFiberSwitchBack(EeFiber *fiber);
}
std::atomic<bool> g_ps2xFibers5511{false};
namespace
{
    struct Step5511
    {
        ps2x_ee5511::EeFiber *fiber = nullptr;
        PS2Runtime::GameFunction fn = nullptr;
        uint8_t *rdram = nullptr;
        R5900Context *ctx = nullptr;
        PS2Runtime *rt = nullptr;
        bool done = true;     // the step ended (false: running, or waiting in place)
        bool transfer = false; // it ended by a switch away (EeDispatcherTransfer)
        bool kill = false;     // resumed only to unwind (its thread ended)
        std::exception_ptr error;
        int threadId = 0;
        size_t depth = 0;
        uint32_t parkPc = 0; // port 5533: the guest pc / ra when it last waited in place
        uint32_t parkRa = 0;
        uint64_t parkedAt = 0; // port 5533: s_parks5533 when it last waited in place
    };
    uint64_t s_parks5533 = 0;
    std::vector<std::unique_ptr<Step5511>> s_steps5511; // every step stack made (kept and reused)
    std::vector<Step5511 *> s_free5511;
    std::vector<Step5511 *> s_parked5511; // waiting in place
    thread_local Step5511 *t_step5511 = nullptr; // the step running now (nullptr: on the scheduler's own stack)
    constexpr size_t kStepStack5511 = 16u * 1024u * 1024u; // reserved; committed as it grows

    void stepMain5511(void *p)
    {
        Step5511 *s = static_cast<Step5511 *>(p);
        for (;;)
        {
            s->transfer = false;
            s->error = nullptr;
            try
            {
                s->fn(s->rdram, s->ctx, s->rt);
            }
            catch (const EeDispatcherTransfer &)
            {
                s->transfer = true;
            }
            catch (...)
            {
                s->error = std::current_exception();
            }
            s->done = true;
            ps2x_ee5511::eeFiberSwitchBack(s->fiber);
        }
    }
    void enter5511(Step5511 *s) // runs or resumes the step until it ends or waits in place
    {
        Step5511 *outer = t_step5511;
        t_step5511 = s;
        ps2x_ee5511::eeFiberSwitchTo(s->fiber);
        t_step5511 = outer;
    }
    Step5511 *newStep5511()
    {
        if (!s_free5511.empty())
        {
            Step5511 *s = s_free5511.back();
            s_free5511.pop_back();
            return s;
        }
        auto made = std::make_unique<Step5511>();
        made->fiber = ps2x_ee5511::eeFiberCreate(stepMain5511, made.get(), kStepStack5511);
        if (!made->fiber)
        {
            static bool s_said = false;
            if (!s_said)
                std::fprintf(stderr, "[EE] port 5511: no host stack could be made; steps run on the scheduler's\n");
            s_said = true;
            return nullptr;
        }
        s_steps5511.push_back(std::move(made));
        const size_t n = s_steps5511.size();
        if ((n & (n - 1)) == 0) // port 5533: every doubling (before: 1/4/16/64/256 only)
            std::fprintf(ps2xDiagLog(), "[EE] port 5511: %zu host stacks for scheduler steps (%zu waiting in place)\n", n,
                         s_parked5511.size());
        return s_steps5511.back().get();
    }
    // after a step left its stack: as the scheduler's own catch blocks expect it
    void finish5511(Step5511 *s)
    {
        if (!s->done)
            throw EeDispatcherTransfer{}; // waiting in place: listed by waitInPlace, the thread switched away
        s_free5511.push_back(s);
        if (s->error)
        {
            std::exception_ptr e = s->error;
            s->error = nullptr;
            std::rethrow_exception(e);
        }
        if (s->transfer)
            throw EeDispatcherTransfer{};
    }
}

namespace
{
    // port 4842: the kernel's "now" (vsync pacing, alarms, idle waits) is the platform's time (ps2x_clock::hostNs:
    // SDL3's when the platform layer runs, else the C++ steady clock), not the PC's clock read here. It is handed
    // to the standard library's waits as a steady_clock time, lined up once (both run at the same rate).
    std::chrono::steady_clock::time_point kernelNow()
    {
        static const int64_t s_toSteady = [] {
            const int64_t steadyNs = std::chrono::duration_cast<std::chrono::nanoseconds>(
                                         std::chrono::steady_clock::now().time_since_epoch())
                                         .count();
            return steadyNs - static_cast<int64_t>(ps2x::clock::hostNs());
        }();
        return std::chrono::steady_clock::time_point(std::chrono::duration_cast<std::chrono::steady_clock::duration>(
            std::chrono::nanoseconds(static_cast<int64_t>(ps2x::clock::hostNs()) + s_toSteady)));
    }

    // port 8153: a kernel time handed to a standard wait. The kernel's time is ps2x_clock's host time, which stops
    // while the window is stuck drawing (ps2x_stall_8153) and then runs on behind the PC's clock by the time taken
    // out; a wait is for the same distance ahead in real time, so the waits keep sleeping (no spinning) and the
    // game waits out a stuck window with its vsyncs.
    std::chrono::steady_clock::time_point steadyFor8153(std::chrono::steady_clock::time_point kernelAt)
    {
        if (kernelAt == std::chrono::steady_clock::time_point::max())
            return kernelAt;
        const auto now = kernelNow();
        const auto real = std::chrono::steady_clock::now();
        if (kernelAt <= now)
            return real;
        const auto ahead = kernelAt - now;
        if (ahead > std::chrono::hours(1))
            return std::chrono::steady_clock::time_point::max(); // (no deadline)
        return real + ahead;
    }

    constexpr int KE_OK = 0;
    constexpr int KE_ERROR = -1;
    constexpr int KE_ILLEGAL_PRIORITY = -403;
    constexpr int KE_ILLEGAL_THID = -406;
    constexpr int KE_UNKNOWN_THID = -407;
    constexpr int KE_UNKNOWN_SEMID = -408;
    constexpr int KE_UNKNOWN_EVFID = -409;
    constexpr int KE_DORMANT = -413;
    constexpr int KE_NOT_DORMANT = -414;
    constexpr int KE_NOT_SUSPEND = -415;
    constexpr int KE_NOT_WAIT = -416;
    constexpr int KE_RELEASE_WAIT = -418;
    constexpr int KE_SEMA_ZERO = -419;
    constexpr int KE_SEMA_OVF = -420;
    constexpr int KE_EVF_COND = -421;
    constexpr int KE_WAIT_DELETE = -425;

    constexpr uint32_t WEF_OR = 0x01u;
    constexpr uint32_t WEF_CLEAR = 0x10u;
    constexpr uint32_t WEF_CLEAR_ALL = 0x20u;
    constexpr auto kVBlankPeriod = std::chrono::microseconds(16667);
    constexpr auto kVBlankDuration = std::chrono::microseconds(500);
    constexpr uint64_t kAlarmTickMicroseconds = 64u;
    constexpr uint32_t kDebugPublishDispatchInterval = 4096u;

    constexpr uint64_t microsecondsToEeCycles(uint64_t microseconds)
    {
        return (microseconds * EeScheduler::kEeClockHz + 999999ull) / 1000000ull;
    }

    std::chrono::nanoseconds eeCyclesToHostDuration(uint64_t cycles)
    {
        constexpr uint64_t kNanosecondsPerSecond = 1000000000ull;
        const uint64_t wholeSeconds = cycles / EeScheduler::kEeClockHz;
        const uint64_t remainingCycles = cycles % EeScheduler::kEeClockHz;
        const uint64_t remainingNanoseconds = (remainingCycles * kNanosecondsPerSecond + EeScheduler::kEeClockHz - 1u) / EeScheduler::kEeClockHz;
        return std::chrono::seconds(wholeSeconds) + std::chrono::nanoseconds(remainingNanoseconds);
    }

    constexpr uint64_t kVBlankPeriodCycles = microsecondsToEeCycles(16667u);
    constexpr uint64_t kVBlankDurationCycles = microsecondsToEeCycles(500u);
    constexpr uint64_t kAlarmTickCycles = microsecondsToEeCycles(kAlarmTickMicroseconds);

    template <typename Map>
    int allocatePositiveId(int &nextId, const Map &objects)
    {
        const int first = std::max(1, nextId);
        int candidate = first;
        do
        {
            if (!objects.contains(candidate))
            {
                nextId = (candidate == std::numeric_limits<int>::max()) ? 1 : candidate + 1;
                return candidate;
            }
            candidate = (candidate == std::numeric_limits<int>::max()) ? 1 : candidate + 1;
        } while (candidate != first);
        return 0;
    }
}

EeScheduler::EeScheduler(PS2Runtime &runtime)
    : m_runtime(runtime)
{
}

EeScheduler::~EeScheduler()
{
    requestStop();
}

void EeScheduler::reset(uint8_t *rdram, const R5900Context &mainContext)
{
    m_executorThread = std::this_thread::get_id();
    m_rdram = rdram;
    m_readyQueues = {};
    m_threads.clear();
    m_semaphores.clear();
    m_eventFlags.clear();
    m_alarms.clear();
    m_intcHandlers.clear();
    m_dmacHandlers.clear();
    m_nextThreadId = kFirstThreadId;
    m_nextInvocationThreadId = -1;
    m_nextSemaphoreId = 1;
    m_nextEventFlagId = 1;
    m_nextAlarmId = 1;
    m_nextIntcHandlerId = 1;
    m_nextDmacHandlerId = 1;
    m_intcHeadOrder = 0;
    m_intcTailOrder = 1000;
    m_dmacHeadOrder = 0;
    m_dmacTailOrder = 1000;
    m_enabledIntcMask = 0xFFFFFFFFu;
    m_enabledDmacMask = 0xFFFFFFFFu;
    m_currentThreadId = 0;
    m_rescheduleRequested = false;
    m_timeSliceExpired = false;
    m_insideInterrupt = false;
    m_pendingEeTimerInterrupts = 0u;
    m_eeCycle = 0u;
    m_sliceEndCycle = kDefaultTimeSliceCycles;
    m_stopRequested.store(false, std::memory_order_release);
    m_checkpointPending.store(false, std::memory_order_release);
    m_debugPublishCountdown = 0u;
    {
        std::lock_guard lock(m_eventMutex);
        m_events.clear();
        m_deadlines.clear();
        m_pendingInvocations.clear();
    }
    m_eventSequence = 0;
    m_invocationSequence = 0;
    m_vsyncTick = 0;
    m_vsyncFlagAddress = 0;
    m_vsyncTickAddress = 0;
    m_gsVSyncCallback = 0;
    m_gsVSyncCallbackGp = 0;
    m_gsVSyncCallbackSp = 0;
    m_runtime.memory().gs().vsyncTick.store(0u, std::memory_order_release);
    m_runtime.memory().resetEeTimers();

    GuestThread main{};
    main.id = kMainThreadId;
    main.context = mainContext;
    main.entry = mainContext.pc;
    // $sp is live execution state, not the stable initial stack descriptor
    // returned by ReferThreadStatus. SetupThread records that metadata.
    main.stack = 0u;
    main.gp = getRegU32(&mainContext, 28);
    main.initialPriority = 0;
    main.currentPriority = 0;
    main.status = EeThreadStatus::Ready;
    m_threads.emplace(main.id, std::move(main));
    m_readyQueues[0].push_back(kMainThreadId);
    scheduleEvent(m_eeCycle + kVBlankPeriodCycles,
                  kernelNow() + kVBlankPeriod,
                  EeEvent{EeEventType::VBlankStart, 0, 0});
    publishSnapshot();
}

namespace
{
    constexpr uint32_t kStatusEie = 0x00010000u;   // COP0 Status: interrupts enabled (EI/DI)
    constexpr uint64_t kDmacCompletionLatencyCycles = 2048u;   // ~64 loop iterations of guest code
    // port 8117 (12-10, native piece 1: GS transfer done flags). Sho patch 0040 held each DMA-end handler back
    // 2048 EE cycles, a stand-in for "the transfer takes a while", so it couldn't run inside RenderWare's kick
    // (RunGsCommandList 0x22D460 starts VIF1 / GIF, THEN counts the transfer in flight; our transfers finish inside the
    // CHCR write). EE cycles only count while guest code runs, so how soon the game saw "done" depended on how much
    // code happened to run (7643, 8106 worked around that). Now the GS driver's own handler (0x22D460 for channels 1 /
    // 2) is held by exactly what 0040 protects: while any call of RunGsCommandList from the game's code is running.
    // The moment it returns, the handler is due at the next stop (in the same order as before). Other DMA handlers
    // keep 0040's wait. PS2X_8117_OFF=1: 2048 cycles as before.
    constexpr uint64_t kGsDone8117 = ~0ull - 1u; // (notBeforeCycle of a GS driver DMA-end handler under 8117)
    bool dueAt8117(uint64_t eeCycle, uint64_t notBefore)
    {
        if (notBefore == kGsDone8117)
            return g_ps2xGsKick8117.load(std::memory_order_acquire) == 0;
        return eeCycle >= notBefore;
    }

    // port 8119 (12-10, native piece 6: the vblank as a plain PC timer). The PS2's vblank comes every 1/59.94 s
    // whatever the CPU does. Here it needed BOTH its real time (16.7 ms after the last) AND an EE cycle count that only
    // grows while guest code runs (or is charged by 0180 / skipped by 8106 / passed in an idle wait). Real time the
    // game spends that isn't counted as cycles (PC-side work the PS2 never had) pushed the vblank late. Now a vblank
    // (start and end) is due when its real time comes, even if the cycle count is behind; the EE count is then brought
    // up to it, so cycle-timed things stay in step. When the count gets there first, the wait for the real time stays
    // as before (no spinning ahead). 0107's "more than 3 behind starts over" stays. PS2X_8119_OFF=1: as before.
    bool on8119()
    {
        static const bool s_on = []
        {
            const char *e = std::getenv("PS2X_8119_OFF");
            return !(e && e[0] && e[0] != '0');
        }();
        return s_on;
    }
    bool isVblank8119(EeEventType t)
    {
        return t == EeEventType::VBlankStart || t == EeEventType::VBlankEnd;
    }
    // port 8127 (12-10: 8119 brought new blinks outdoors; play_8119_off.bat got rid of them). 8119 let a vblank
    // in by the PC clock as soon as its time came, in the middle of the game's frame work (35 such vblanks in the 30 s
    // with the 148 s stuck picture, 0-2 in clean stretches): the game then flipped frames without their 3D. Now the PC
    // clock only lets a vblank in once it is a whole frame (16.7 ms) late -- the game really held up -- and otherwise
    // the vblank waits for the game's count as before 8119. PS2X_8127_OFF=1: at its time, as 8119.
    std::chrono::nanoseconds late8127()
    {
        static const bool s_on = []
        {
            const char *e = std::getenv("PS2X_8127_OFF");
            return !(e && e[0] && e[0] != '0');
        }();
        return s_on ? std::chrono::nanoseconds(16'666'667) : std::chrono::nanoseconds(0);
    }
    // nearest vblank's real time (steady_clock ticks) and EE cycle; set where the deadline list changes (under the
    // event lock); the time is read at safe points without it
    std::atomic<int64_t> g_vbHost8119{std::numeric_limits<int64_t>::max()};
    uint64_t g_vbCycle8119 = 0u;
    uint64_t g_vbByTime8119 = 0u, g_vbByCount8119 = 0u, g_vbCaught8119 = 0u;

    // port 7643 (12-09, the 67 ms frames outdoors): sho patch 0040 holds each DMA-end handler back until
    // kDmacCompletionLatencyCycles more EE cycles have been counted. Those only count while guest code runs, and the
    // game is native code now that mostly WAITS: when every thread was waiting in place (the frame turn 0x22E120 in
    // its WaitSema / poll), no cycles passed and the DMA-end handler sat queued until the next vblank's work moved the
    // clock -- 16.7 ms late. The list then reached its next flip pause after the swap had reset the vblank count, so
    // the frame waited two more vblanks (7638/7642 run: "R- ... inFlight 1" at the swap vblank, nothing until the
    // next vblank, S- waited 57 ms; normal frames get the handler at once while 0x22E120 spins). Now a thread waiting
    // in place (port 2405 / 5511 stops) with interrupts on and nothing running under it takes the queued interrupt at
    // once, due or not: it is at a wait, not inside the DI window between a DMA kick and its in-flight count that
    // 0040 protects (that runs under DI, which interruptsEnabled still honours). Order is unchanged (front of the
    // queue first), the handler still runs before the waiting code looks again, vblanks are untouched.
    // "[ee] port 7643:" every 30 s: how many handlers it took early and by how many cycles at most.
    // PS2X_7643_OFF=1: as before.
    bool on7643()
    {
        static const bool v = []
        {
            const char *e = std::getenv("PS2X_7643_OFF");
            return !(e && e[0] && e[0] != '0');
        }();
        return v;
    }
    // true when the front invocation may run for a thread waiting in place (due, or 7643 takes it early)
    bool dueForWaiter7643(uint64_t eeCycle, uint64_t notBefore)
    {
        if (notBefore == kGsDone8117) // port 8117: due once the kick has finished, not early
            return dueAt8117(eeCycle, notBefore);
        if (eeCycle >= notBefore)
            return true;
        if (!on7643())
            return false;
        static uint64_t s_count = 0, s_most = 0;
        static auto s_from = std::chrono::steady_clock::now();
        ++s_count;
        s_most = std::max<uint64_t>(s_most, notBefore - eeCycle);
        const auto now = std::chrono::steady_clock::now();
        if (now - s_from >= std::chrono::seconds(30))
        {
            std::fprintf(stderr, "[ee] port 7643: last 30 s, %llu DMA-end/interrupt handlers taken at once by a waiting thread "
                                 "(were held up to %llu EE cycles more)\n",
                         static_cast<unsigned long long>(s_count), static_cast<unsigned long long>(s_most));
            s_count = 0, s_most = 0, s_from = now;
        }
        return true;
    }

    // PS2X_EE_HONOR_DI=0 turns patch 0040 off (interrupts then run whatever the thread's Status says)
    bool interruptsEnabled(const R5900Context &context)
    {
        static const bool honor = []
        {
            const char *env = std::getenv("PS2X_EE_HONOR_DI");
            return !(env && env[0] == '0');
        }();
        return !honor || (context.cop0_status & kStatusEie) != 0u;
    }
}

// sho patch 0065: context-integrity checks. A thread's registers must be what it left them at when it next runs
// (bar the return values a syscall/wake-up sets), and an interrupt/SIF/HLE invocation run on top of a thread must
// leave the thread's own registers alone. Two crashes (a saved return address zeroed; a function returning with
// its stack pointer 0x90 too low) came right after the SIF command handler 0x2E91A0 woke the sound thread. On a
// mismatch: one log line per register with the dispatch trace (first 20). PS2X_EE_CHECK=0 turns it off.
namespace
{
    struct SavedRegs
    {
        uint32_t r[32];
        uint32_t pc;
        size_t depth;
    };
    std::unordered_map<int, SavedRegs> s_savedAtSwitch;  // thread -> registers when it stopped running
    std::unordered_map<int, SavedRegs> s_savedAtInvoke;  // thread -> its own registers when an invocation began
    int s_lastRunId = 0;
    int s_checkReports = 0;
    bool eeCheckOn()
    {
        static const bool on = []
        {
            const char *e = ps2xDebugEnv("PS2X_EE_CHECK");
            return !(e && e[0] == '0');
        }();
        return on;
    }
    SavedRegs saveRegs(const R5900Context &c, size_t depth)
    {
        SavedRegs r{};
        for (int i = 0; i < 32; ++i)
            r.r[i] = getRegU32(&c, i);
        r.pc = c.pc;
        r.depth = depth;
        return r;
    }
    // registers that legitimately change while a thread is switched out: v0/v1 (results), k0/k1
    // port 12410: the dispatch trace is only made when a change is reported (it was made as a string on every thread
    // switch, one of the steadiest memory askers in 12405's count)
    static bool on12414()
    {
        // port 12414: PS2X_12410_OFF=1 puts back what port 12410 changed (for checking)
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_12410_OFF");
            return !(e && e[0] == '1');
        }();
        return on;
    }
    bool compareRegs(const char *what, int id, const SavedRegs &before, const R5900Context &now, const PS2Runtime &traceFrom)
    {
        const bool on12410 = on12414();
        const std::string oldTrace = on12410 ? std::string() : traceFrom.recentDispatchTrace(); // port 12414: 12410 off = made every time
        static const char *const kNames[] = {"zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2",
                                             "t3", "t4", "t5", "t6", "t7", "s0", "s1", "s2", "s3", "s4", "s5",
                                             "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"};
        bool bad = false;
        if (on12410) // port 12410: a quick look first; the text below only when something changed (port 12414: switch)
        {
            bool changed = now.pc != before.pc;
            for (int i = 1; i < 32 && !changed; ++i)
                changed = i != 2 && i != 3 && i != 26 && i != 27 && getRegU32(&now, i) != before.r[i];
            if (!changed)
                return false;
        }
        std::ostringstream o;
        for (int i = 1; i < 32; ++i)
        {
            if (i == 2 || i == 3 || i == 26 || i == 27)
                continue;
            const uint32_t v = getRegU32(&now, i);
            if (v != before.r[i])
            {
                bad = true;
                o << ' ' << kNames[i] << " 0x" << std::hex << before.r[i] << "->0x" << v << std::dec;
            }
        }
        if (now.pc != before.pc)
        {
            bad = true;
            o << " pc 0x" << std::hex << before.pc << "->0x" << now.pc << std::dec;
        }
        if (bad && s_checkReports < 20)
        {
            ++s_checkReports;
            std::cerr << "[EE check] thread " << id << ": registers changed " << what << ":" << o.str()
                      << "\n[EE check]   trace=" << (on12410 ? traceFrom.recentDispatchTrace() : oldTrace) << std::endl;
        }
        return bad;
    }
}

void EeScheduler::run()
{
    assertExecutor();
    m_running.store(true, std::memory_order_release);
    runLoop(nullptr);

    m_guestExecuting.store(false, std::memory_order_release);
    m_running.store(false, std::memory_order_release);
    copyMainContextToRuntime();
    publishSnapshot();
    dumpState();
}

// sho-decomp-clean base patch 0003: the scheduler loop, from run() (park == nullptr) or from waitInPlace() (park =
// the thread waiting in place: the loop returns when that thread runs again at its depth).
void EeScheduler::runLoop(const ParkedWait *park)
{
    while (!m_stopRequested.load(std::memory_order_acquire))
    {
        processPendingEvents();
        if (m_stopRequested.load(std::memory_order_acquire))
        {
            break;
        }
        // port 5511: a step waiting in place whose thread ended (exited, was terminated or deleted) unwinds
        for (size_t i = 0; i < s_parked5511.size();)
        {
            Step5511 *s = s_parked5511[i];
            const GuestThread *t = thread(s->threadId);
            if (t && t->status != EeThreadStatus::Dormant)
            {
                ++i;
                continue;
            }
            s_parked5511.erase(s_parked5511.begin() + static_cast<std::ptrdiff_t>(i));
            s->kill = true;
            enter5511(s);
            s->kill = false;
            m_guestExecuting.store(false, std::memory_order_release);
            m_insideInterrupt = false;
            if (s->done)
            {
                s->error = nullptr;
                s_free5511.push_back(s);
            }
        }
        if (park)
        {
            const GuestThread *parked = thread(park->threadId);
            if (!parked || parked->status == EeThreadStatus::Dormant)
            {
                // the thread ended (exited, was terminated or deleted): its hand-written frame goes too
                throw EeDispatcherTransfer{};
            }
        }

        if (m_currentThreadId == 0)
        {
            GuestThread *next = selectReady();
            if (!next && m_pendingInvocations.empty())
            {
                copyMainContextToRuntime();
                publishIdleDebugContext();
                publishSnapshot();
                waitForEvent();
                continue;
            }
            if (next)
            {
                makeRunning(*next);
            }
            else
            {
                GuestThread *owner = &acquireInvocationThread();
                GuestInvocation invocation = std::move(m_pendingInvocations.front());
                m_pendingInvocations.pop_front();
                owner->status = EeThreadStatus::Running;
                m_currentThreadId = owner->id;
                renewTimeSlice();
                if (getRegU32(&invocation.context, 29) == 0u)
                {
                    SET_GPR_U32(&invocation.context, 29, invocationStackTop());
                }
                owner->invocations.push_back(std::move(invocation));
            }
        }

        GuestThread *running = currentThread();
        assert(running != nullptr);
        if (running->resumeCompletion)
        {
            auto completion = std::move(running->resumeCompletion);
            running->resumeCompletion = {};
            try
            {
                completion(running->activeContext());
            }
            catch (const EeDispatcherTransfer &)
            {
            }
            if (m_currentThreadId == 0)
            {
                continue;
            }
        }
        if (!s_parked5511.empty())
        {
            // port 5511: a step of this thread waiting in place at this depth goes on (an interrupt due first, as
            // port 2405 does below)
            size_t at = 0;
            while (at < s_parked5511.size() &&
                   (s_parked5511[at]->threadId != running->id || s_parked5511[at]->depth != running->invocations.size()))
                ++at;
            if (at < s_parked5511.size())
            {
                if (!m_pendingInvocations.empty() && running->invocations.empty() && interruptsEnabled(running->context) &&
                    dueForWaiter7643(m_eeCycle, m_pendingInvocations.front().notBeforeCycle)) // port 7643
                {
                    GuestInvocation invocation = std::move(m_pendingInvocations.front());
                    m_pendingInvocations.pop_front();
                    if (getRegU32(&invocation.context, 29) == 0u)
                    {
                        SET_GPR_U32(&invocation.context, 29, invocationStackTop());
                    }
                    running->invocations.push_back(std::move(invocation));
                    continue;
                }
                Step5511 *resume = s_parked5511[at];
                s_parked5511.erase(s_parked5511.begin() + static_cast<std::ptrdiff_t>(at));
                g_ps2MainStackGuard.writer = running->id;
                g_ps2MainStackGuard.invocation = running->invocations.empty() ? 0 : 1;
                g_ps2MainStackGuard.foreign = running->id != kMainThreadId || !running->invocations.empty();
                m_guestExecuting.store(true, std::memory_order_release);
                try
                {
                    enter5511(resume);
                    finish5511(resume);
                }
                catch (const EeDispatcherTransfer &)
                {
                }
                catch (...)
                {
                    m_guestExecuting.store(false, std::memory_order_release);
                    m_running.store(false, std::memory_order_release);
                    publishSnapshot();
                    throw;
                }
                m_guestExecuting.store(false, std::memory_order_release);
                g_ps2MainStackGuard.foreign = false;
                m_insideInterrupt = false;
                processPendingEvents();
                if (m_rescheduleRequested && m_currentThreadId != 0)
                {
                    GuestThread *preempted = currentThread();
                    assert(preempted != nullptr);
                    enqueueReady(*preempted, !m_timeSliceExpired);
                    m_currentThreadId = 0;
                    m_rescheduleRequested = false;
                    m_timeSliceExpired = false;
                }
                continue;
            }
        }
        if (park && running->id == park->threadId && running->invocations.size() == park->depth)
        {
            // sho-decomp-clean port 2405: an interrupt due for this thread is taken first, as at any other stop
            // (sho patch 0040's rule, below). A hand-written function whose callee polls for one (the frame turn
            // 0x22E120 waiting for the DMA-end handler) waits in place at each stop; returning before the handler
            // ran left it polling forever.
            if (!m_pendingInvocations.empty() && running->invocations.empty() && interruptsEnabled(running->context) &&
                dueForWaiter7643(m_eeCycle, m_pendingInvocations.front().notBeforeCycle)) // port 7643
            {
                GuestInvocation invocation = std::move(m_pendingInvocations.front());
                m_pendingInvocations.pop_front();
                if (getRegU32(&invocation.context, 29) == 0u)
                {
                    SET_GPR_U32(&invocation.context, 29, invocationStackTop());
                }
                running->invocations.push_back(std::move(invocation));
                continue;
            }
            return; // 0003: back to the hand-written function that waited in place
        }
        R5900Context &context = running->activeContext();
        if (eeCheckOn() && running->id != s_lastRunId)
        {
            const auto it = s_savedAtSwitch.find(running->id);
            if (it != s_savedAtSwitch.end() && it->second.depth == running->invocations.size())
                compareRegs("while switched out", running->id, it->second, context, m_runtime); // port 12410
            s_savedAtSwitch.erase(running->id);
            s_lastRunId = running->id;
        }
        g_ps2xSamplePc.store(&context.pc, std::memory_order_relaxed);
        if (m_debugPublishCountdown == 0u)
        {
            copyMainContextToRuntime();
            publishSnapshot();
            m_debugPublishCountdown = kDebugPublishDispatchInterval - 1u;
        }
        else
        {
            --m_debugPublishCountdown;
        }

        publishDebugContext(context);

        if (context.pc == 0u)
        {
            if (!running->invocations.empty())
            {
                GuestInvocation completed = std::move(running->invocations.back());
                running->invocations.pop_back();
                if (eeCheckOn() && running->invocations.empty())
                {
                    const auto it = s_savedAtInvoke.find(running->id);
                    if (it != s_savedAtInvoke.end() && completed.kind != GuestInvocationKind::HleCall &&
                        completed.kind != GuestInvocationKind::SyscallOverride)
                        compareRegs("under an invocation", running->id, it->second, running->context,
                                    m_runtime); // port 12410
                    s_savedAtInvoke.erase(running->id);
                }
                if (completed.onComplete)
                {
                    try
                    {
                        completed.onComplete(completed.context, running->activeContext());
                    }
                    catch (const EeDispatcherTransfer &)
                    {
                    }
                }
                continue;
            }
            {
                // sho patch 0037: a thread returning from its entry function ends; say which (a corrupted return
                // address of 0 ends a thread silently otherwise)
                static int s_exitLogs = 0;
                if (running->id > 0 && s_exitLogs < 32)
                {
                    ++s_exitLogs;
                    std::cerr << "[EE thread] thread " << running->id << " (entry 0x" << std::hex << running->entry
                              << ") returned to pc 0: sp=0x" << getRegU32(&context, 29)
                              << " s0=0x" << getRegU32(&context, 16) << " s1=0x" << getRegU32(&context, 17)
                              << " v0=0x" << getRegU32(&context, 2) << " ra=0x" << getRegU32(&context, 31)
                              << " trace=" << m_runtime.recentDispatchTrace() << "\n[EE thread]   stack below sp:";
                    const uint32_t sp = getRegU32(&context, 29);
                    for (uint32_t i = 0; i < 64u && m_rdram; ++i)
                    {
                        const uint32_t physical = (sp - 0x100u + i * 4u) & 0x1FFFFFFFu;
                        if (physical + 4u > g_ps2xRamBytes9711)
                            break;
                        uint32_t w = 0;
                        std::memcpy(&w, m_rdram + physical, 4u);
                        if (i % 16u == 0u)
                            std::cerr << "\n  " << std::hex << (sp - 0x100u + i * 4u) << ':';
                        std::cerr << ' ' << std::hex << w;
                    }
                    std::cerr << std::dec << std::endl;
                    ps2DumpStoreWatch("an EE thread returned to 0"); // sho patch 0060
                }
            }
            makeDormant(*running);
            m_currentThreadId = 0;
            copyMainContextToRuntime();
            publishIdleDebugContext();
            publishSnapshot();
            continue;
        }

        // sho patch 0040: interrupt handlers, alarms and SIF commands only interrupt a thread that has interrupts
        // enabled (Status.EIE, cleared by DI). RenderWare's DMA kick (0x22D460) starts a channel, polls the GIF,
        // then counts the channel as in flight; a completion handler run inside that window (it runs under DI on
        // the PS2) found nothing in flight, so the count never came back to 0 and the frame flip waited forever.
        if (!m_pendingInvocations.empty() && running->invocations.empty() &&
            interruptsEnabled(running->context) && dueAt8117(m_eeCycle, m_pendingInvocations.front().notBeforeCycle)) // (port 8117)
        {
            GuestInvocation invocation = std::move(m_pendingInvocations.front());
            m_pendingInvocations.pop_front();
            if (getRegU32(&invocation.context, 29) == 0u)
            {
                SET_GPR_U32(&invocation.context, 29, invocationStackTop());
            }
            if (eeCheckOn() && running->invocations.empty())
                s_savedAtInvoke[running->id] = saveRegs(running->context, 0u);
            running->invocations.push_back(std::move(invocation));
            continue;
        }

        if (!m_runtime.hasFunction(context.pc))
        {
            if (!running->invocations.empty())
            {
                context.pc = 0u;
            }
            else
            {
                m_runtime.reportMissingFunction(m_rdram,
                                                &context,
                                                context.pc,
                                                context.pc,
                                                PS2Runtime::GuestBranchKind::DirectJump,
                                                "EE scheduler");
                makeDormant(*running);
                m_currentThreadId = 0;
            }
            continue;
        }
        // sho patch 0124: a RwStreamRead the librw bridge follows waited for the disc and is back at its caller: the
        // bridge takes its bytes before the caller runs on (and can reuse the buffer)
        if (const uint32_t waitRet = g_ps2xLibrwWaitRet.load(std::memory_order_relaxed); waitRet != 0u && waitRet == context.pc)
            ps2xLibrwResumedAt(m_rdram, context.pc, getRegU32(&context, 29), getRegU32(&context, 2));
        PS2Runtime::GameFunction function = m_runtime.lookupFunction(context.pc);
        const int ranId = running->id; // sho patch 0065

        if (checkpointDue(kGuestDispatchCycles))
        {
            continue;
        }

        try
        {
            m_insideInterrupt = !running->invocations.empty() && running->invocations.back().kind == GuestInvocationKind::Interrupt;
            // sho patch 0100: the hospital crash -- func_001D6C08's loop (0x1D7190..0x1D725C) entered by the scheduler
            // (a resume) with its registers wrong: say what the previous scheduler step ran and where it stopped
            {
                static uint32_t s_prevStart = 0, s_prevStop = 0, s_prevSp = 0;
                static int s_prevThread = 0, s_reports = 0;
                const uint32_t pc = context.pc;
                if (pc >= 0x1D7190u && pc < 0x1D7260u && getRegU32(&context, 21) != 0x700000u && s_reports < 6)
                {
                    ++s_reports;
                    std::cerr << "[loop-guard] func_001D6C08 resumed by the scheduler at 0x" << std::hex << pc
                              << " with s5=0x" << getRegU32(&context, 21) << " sp=0x" << getRegU32(&context, 29)
                              << "; the step before ran 0x" << s_prevStart << " (thread " << std::dec << s_prevThread
                              << std::hex << ", sp 0x" << s_prevSp << ") and stopped at 0x" << s_prevStop
                              << " trace=" << m_runtime.recentDispatchTrace() << std::dec << std::endl;
                }
                s_prevStart = pc;
                s_prevThread = running->id;
                s_prevSp = getRegU32(&context, 29);
                struct StopNote
                {
                    R5900Context &c;
                    ~StopNote() { s_prevStop = c.pc; }
                } stopNote{context};
            // sho patch 0099: anything but the main thread's own code writing the main thread's stack is reported
            g_ps2MainStackGuard.writer = running->id;
            g_ps2MainStackGuard.invocation = running->invocations.empty() ? 0 : 1;
            g_ps2MainStackGuard.foreign = running->id != kMainThreadId || !running->invocations.empty();
            m_guestExecuting.store(true, std::memory_order_release);
            Step5511 *step = g_ps2xFibers5511.load(std::memory_order_relaxed) ? newStep5511() : nullptr; // port 5511
            if (step)
            {
                step->fn = function;
                step->rdram = m_rdram;
                step->ctx = &context;
                step->rt = &m_runtime;
                step->done = false;
                step->kill = false;
                enter5511(step);
                finish5511(step);
            }
            else
                function(m_rdram, &context, &m_runtime);
            m_guestExecuting.store(false, std::memory_order_release);
            g_ps2MainStackGuard.foreign = false;
            m_insideInterrupt = false;
            }
        }
        catch (const EeDispatcherTransfer &)
        {
            m_guestExecuting.store(false, std::memory_order_release);
            g_ps2MainStackGuard.foreign = false;
            m_insideInterrupt = false;
        }
        catch (...)
        {
            m_guestExecuting.store(false, std::memory_order_release);
            m_running.store(false, std::memory_order_release);
            publishSnapshot();
            throw;
        }

        processPendingEvents();
        if (m_rescheduleRequested && m_currentThreadId != 0)
        {
            GuestThread *preempted = currentThread();
            assert(preempted != nullptr);
            enqueueReady(*preempted, !m_timeSliceExpired);
            m_currentThreadId = 0;
            m_rescheduleRequested = false;
            m_timeSliceExpired = false;
        }
        if (eeCheckOn() && m_currentThreadId != ranId)
        {
            // (looked up again: the thread may have deleted itself)
            if (GuestThread *ran = thread(ranId); ran && ran->status != EeThreadStatus::Dormant)
                s_savedAtSwitch[ranId] = saveRegs(ran->activeContext(), ran->invocations.size());
            s_lastRunId = 0;
        }
    }

    if (park)
    {
        throw EeDispatcherTransfer{}; // stopping: unwind the hand-written frames too
    }
}

void EeScheduler::dumpState() const
{
    static const char *const kStatus[] = {"running", "ready", "waiting", "waiting+suspended", "suspended", "dormant"};
    static const char *const kReason[] = {"-", "sleep", "semaphore", "eventflag", "vsync", "external", "mpeg"};
    static const char *const kRegNames[] = {"zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2",
                                            "t3", "t4", "t5", "t6", "t7", "s0", "s1", "s2", "s3", "s4", "s5",
                                            "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"};
    static const char *const kKind[] = {"interrupt", "alarm", "gs-callback", "rpc-callback", "syscall-override",
                                        "exit-handler", "hle-call", "sif-command"};
    std::vector<int> ids;
    for (const auto &[id, t] : m_threads)
        ids.push_back(id);
    std::sort(ids.begin(), ids.end());
    std::ostringstream o;
    auto word = [this](uint32_t address, uint32_t &value)
    {
        const uint32_t physical = address & 0x1FFFFFFFu;
        if (!m_rdram || physical + 4u > g_ps2xRamBytes9711)
            return false;
        std::memcpy(&value, m_rdram + physical, 4u);
        return true;
    };
    for (int id : ids)
    {
        const GuestThread &t = m_threads.at(id);
        if (t.status == EeThreadStatus::Dormant && t.invocations.empty())
            continue;
        const R5900Context &c = t.activeContext();
        o << "[EE state] thread " << id << " entry=0x" << std::hex << t.entry << std::dec
          << " prio=" << t.currentPriority << ' ' << kStatus[static_cast<int>(t.status)];
        if (t.wait.reason != EeWaitReason::None)
        {
            o << " on " << kReason[static_cast<int>(t.wait.reason)];
            if (const auto *w = std::get_if<EeSemaphoreWait>(&t.wait.payload))
                o << ' ' << w->id;
            else if (const auto *w = std::get_if<EeEventFlagWait>(&t.wait.payload))
                o << ' ' << w->id << " bits=0x" << std::hex << w->bits << " mode=" << w->mode << std::dec;
            else if (const auto *w = std::get_if<EeExternalWait>(&t.wait.payload))
                o << " type=" << w->type << " token=" << w->token;
        }
        if (!t.invocations.empty())
        {
            o << " invocations:";
            for (const GuestInvocation &inv : t.invocations)
                o << ' ' << kKind[static_cast<int>(inv.kind)] << "@0x" << std::hex << inv.context.pc << std::dec;
        }
        o << "\n[EE state]   pc=0x" << std::hex << c.pc;
        for (int r : {2, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23, 29, 30, 31})
            o << ' ' << kRegNames[r]
              << '=' << getRegU32(&c, r);
        o << "\n[EE state]   stack:";
        const uint32_t sp = getRegU32(&c, 29);
        for (uint32_t i = 0; i < 48u; ++i)
        {
            uint32_t v = 0;
            if (!word(sp + i * 4u, v))
                break;
            o << ' ' << v;
        }
        o << "\n[EE state]   [s0]:";
        for (uint32_t i = 0; i < 24u; ++i)
        {
            uint32_t v = 0;
            if (!word(getRegU32(&c, 16) + i * 4u, v))
                break;
            o << ' ' << v;
        }
        o << std::dec << '\n';
    }
    // sho patch 0039: PS2X_DUMP_MEM=<hex addr>:<hex length>,... memory to print at the end
    if (const char *env = ps2xDebugEnv("PS2X_DUMP_MEM"))
    {
        std::string list(env);
        size_t pos = 0;
        while (pos < list.size())
        {
            size_t end = list.find(',', pos);
            if (end == std::string::npos)
                end = list.size();
            const std::string item = list.substr(pos, end - pos);
            pos = end + 1;
            const size_t colon = item.find(':');
            const uint32_t address = static_cast<uint32_t>(std::strtoul(item.c_str(), nullptr, 16)) & ~3u;
            const uint32_t length = colon == std::string::npos ? 0x40u
                                                               : static_cast<uint32_t>(std::strtoul(item.c_str() + colon + 1, nullptr, 16));
            for (uint32_t off = 0; off < length && off < 0x10000u; off += 4u)
            {
                uint32_t v = 0;
                if (!word(address + off, v))
                    break;
                if (off % 32u == 0u)
                    o << (off ? "\n" : "") << "[EE mem] " << std::hex << address + off << ':';
                o << ' ' << std::hex << v;
            }
            o << std::dec << '\n';
        }
    }
    std::vector<int> semaIds;
    for (const auto &[id, s] : m_semaphores)
        semaIds.push_back(id);
    std::sort(semaIds.begin(), semaIds.end());
    for (int id : semaIds)
    {
        const EeSemaphore &sem = m_semaphores.at(id);
        o << "[EE state] semaphore " << id << " count=" << sem.count << " max=" << sem.maxCount;
        if (!sem.waiters.empty())
        {
            o << " waiters:";
            for (int w : sem.waiters)
                o << ' ' << w;
        }
        o << '\n';
    }
    for (const auto &[id, f] : m_eventFlags)
        o << "[EE state] eventflag " << id << " bits=0x" << std::hex << f.bits << std::dec
          << " waiters=" << f.waiters.size() << '\n';
    // sho patch 0042: which interrupt causes are enabled and who handles them
    o << "[EE state] INTC enabled=0x" << std::hex << m_enabledIntcMask << " DMAC enabled=0x" << m_enabledDmacMask << std::dec << '\n';
    for (int pass = 0; pass < 2; ++pass)
    {
        const auto &handlers = pass ? m_dmacHandlers : m_intcHandlers;
        for (const auto &[id, h] : handlers)
            o << "[EE state] " << (pass ? "DMAC" : "INTC") << " handler " << id << " cause " << h.cause << " func 0x"
              << std::hex << h.handler << std::dec << (h.enabled ? "" : " (disabled)") << '\n';
    }
    o << "[EE state] pending invocations=" << m_pendingInvocations.size() << " current thread=" << m_currentThreadId
      << " vsync tick=" << currentVSyncTick() << '\n';
    std::cerr << o.str() << std::flush;
}

void EeScheduler::requestStop()
{
    m_stopRequested.store(true, std::memory_order_release);
    m_checkpointPending.store(true, std::memory_order_release);
    m_eventCv.notify_all();
}

void EeScheduler::postEvent(EeEvent event)
{
    if (event.type == EeEventType::Stop)
    {
        requestStop();
        return;
    }

    {
        std::lock_guard lock(m_eventMutex);
        m_events.push_back(event);
        m_checkpointPending.store(true, std::memory_order_release);
    }
    m_eventCv.notify_one();
}

// sho-decomp-clean base patch 0002: while > 0 on this thread (the decomp checker running the recompiled and the
// hand-written function on the same state, or a hand-written function calling a recompiled one) the guest code is
// never stopped at a checkpoint, so it finishes in one go; the cycles still count.
thread_local int g_ps2xNoYield = 0;

// sho-decomp-clean base patch 0003: see ee_scheduler.h. The thread's host stack holds the hand-written function's
// frame, so until it is back the scheduler runs here, nested; checkpoints work again meanwhile (g_ps2xNoYield 0),
// and other threads waiting in place further out are not picked (their frames are under this one).
// sho-decomp-clean port 5533: the 34 GB run (12-03, PS2X_DECOMP=all, lobby): 5511 made ~20,600 host stacks, i.e.
// steps kept waiting in place and never resumed (one resumes only when its thread runs again at the same depth).
// At 64, 128, 256... waiting steps this lists them by thread and depth, oldest first, with the guest pc/ra where
// each waited and each thread's status and depth now, so the wait that never comes back shows in the log.
void EeScheduler::report5533(int threadId, size_t depth)
{
    if (!ps2xDebugTools()) // port 6405: the waiting-steps report is a debug tool (debug\sho_debug.dll)
        return;
    const size_t n = s_parked5511.size();
    static size_t s_next = 64;
    if (n < s_next)
        return;
    s_next *= 2;
    std::fprintf(stderr, "[EE] port 5533: %zu steps waiting in place, %zu host stacks; newest: thread %d depth %zu\n", n,
                 s_steps5511.size(), threadId, depth);
    std::map<std::pair<int, size_t>, std::vector<const Step5511 *>> by;
    for (const Step5511 *s : s_parked5511)
        by[{s->threadId, s->depth}].push_back(s);
    for (const auto &kv : by)
    {
        const GuestThread *t = thread(kv.first.first);
        const Step5511 *o = kv.second.front(), *y = kv.second.back();
        std::fprintf(stderr,
                     "[EE] port 5533:   thread %d depth %zu: %zu waiting (thread now: %s, status %d, depth %zu, pc %x); "
                     "oldest #%llu pc %x ra %x; newest #%llu pc %x ra %x\n",
                     kv.first.first, kv.first.second, kv.second.size(), t ? "alive" : "gone", t ? static_cast<int>(t->status) : -1,
                     t ? t->invocations.size() : 0u, t ? t->context.pc : 0u, static_cast<unsigned long long>(o->parkedAt),
                     o->parkPc, o->parkRa, static_cast<unsigned long long>(y->parkedAt), y->parkPc, y->parkRa);
    }
    std::fflush(stderr);
}

// port 8128: every wait in place that came back to its thread (read by ps2_runtime.cpp's 0100 entry-stop check)
uint64_t g_ps2xInPlace8128 = 0;

void EeScheduler::waitInPlace(int threadId, size_t depth)
{
    assertExecutor();
    if (Step5511 *s = t_step5511)
    {
        // port 5511: this step's frames stay on its own stack; the scheduler goes on on its own and switches back
        // here when the thread runs again at this depth (or to unwind, when the thread ended or the run stops)
        const GuestThread *t = thread(threadId);
        if (!t || t->status == EeThreadStatus::Dormant || s->kill || m_stopRequested.load(std::memory_order_acquire))
            throw EeDispatcherTransfer{};
        const int noYield = g_ps2xNoYield;
        const bool insideInterrupt = m_insideInterrupt;
        g_ps2xNoYield = 0;
        s->threadId = threadId;
        s->depth = depth;
        s->parkPc = s->ctx ? s->ctx->pc : 0u; // port 5533
        s->parkRa = s->ctx ? getRegU32(s->ctx, 31) : 0u;
        s->parkedAt = ++s_parks5533;
        s_parked5511.push_back(s);
        report5533(threadId, depth);
        ps2x_ee5511::eeFiberSwitchBack(s->fiber);
        g_ps2xNoYield = noYield;
        m_insideInterrupt = insideInterrupt;
        m_guestExecuting.store(true, std::memory_order_release);
        if (s->kill || m_stopRequested.load(std::memory_order_acquire))
            throw EeDispatcherTransfer{};
        ++g_ps2xInPlace8128; // port 8128
        return;
    }
    struct Restore
    {
        EeScheduler &self;
        int noYield;
        bool guestExecuting;
        bool insideInterrupt;
        ~Restore()
        {
            self.m_parked.pop_back();
            g_ps2xNoYield = noYield;
            self.m_guestExecuting.store(guestExecuting, std::memory_order_release);
            self.m_insideInterrupt = insideInterrupt;
        }
    } restore{*this, g_ps2xNoYield, m_guestExecuting.load(std::memory_order_acquire), m_insideInterrupt};
    m_parked.push_back(ParkedWait{threadId, depth});
    g_ps2xNoYield = 0;
    const ParkedWait park = m_parked.back();
    runLoop(&park);
    ++g_ps2xInPlace8128; // port 8128
}

bool EeScheduler::isOuterParked(int id) const
{
    for (size_t i = 0; i + 1 < m_parked.size(); ++i)
    {
        if (m_parked[i].threadId == id)
        {
            return true;
        }
    }
    return false;
}

bool EeScheduler::checkpointDue(uint32_t cycles) noexcept
{
    // sho patch 0180: time the game thread spent waiting for the graphics side (outside a vsync) passes as EE
    // cycles, so vsyncs keep real time in heavy rooms (one wait counts 2 vsyncs at most)
    if (g_ps2xGfxWaitChargeNs.load(std::memory_order_relaxed) != 0u)
    {
        const uint64_t ns = g_ps2xGfxWaitChargeNs.exchange(0u, std::memory_order_relaxed);
        const uint64_t waited = ns / 1000u * (kEeClockHz / 1000u) / 1000u;
        accountCycles(static_cast<uint32_t>(std::min<uint64_t>(waited, kVBlankPeriodCycles * 2u)));
    }
    // port 8106 (12-10: frame drop when monsters appear): the game thread spends most of every frame in the
    // frame turn's wait (SwapPacketBuffers22E120: "until the GS reached the list end"), which only ends when a
    // vblank lets the list's pause go. Each turn of that loop counted 8 EE cycles, so a vsync came only after
    // ~600,000 turns of spinning: the host time of the spin set the game's speed, and a bit more real work (two
    // monsters) pushed it past 16.7 ms (97-99% speed, sound behind). A real PS2 spends nothing extra there, so
    // while the game thread waits in its frame turn (not in an interrupt) and the GS is still busy, the EE clock
    // goes straight to the next event (the vblank); the scheduler then waits for it in real time, as idle.
    // PS2X_8106_OFF=1: spun as before.
    // port 8108 (8106 froze the boot screen: pending invocations 7721 at vsync tick 7730): the vblank handler
    // (0x22DA28) runs as an invocation ON the waiting game thread, so 8106 also skipped inside the handler; every safe
    // point there jumped to the next vblank and stopped, the handler never finished and the vsyncs piled up. Now only
    // when the thread runs its own code (no invocation running or waiting on it). PS2X_8108_OFF=1: as 8106.
    static const bool s_on8108 = []
    {
        const char *e = std::getenv("PS2X_8108_OFF");
        return !(e && e[0] && e[0] != '0');
    }();
    const GuestThread *self8108 = s_on8108 ? currentThread() : nullptr;
    if (!m_insideInterrupt && m_rdram && m_currentThreadId != 0 &&
        g_ps2xTurnThread8106.load(std::memory_order_relaxed) == m_currentThreadId && ps2xOn8106() &&
        (!s_on8108 || (self8108 && self8108->invocations.empty() && !m_checkpointPending.load(std::memory_order_acquire))) &&
        !(!m_pendingInvocations.empty() && m_pendingInvocations.front().notBeforeCycle == kGsDone8117)) // (port 8117: run it first)
    {
        uint32_t given = 0u, reached = 0u;
        std::memcpy(&given, m_rdram + 0x6B3F00u, 4u);
        std::memcpy(&reached, m_rdram + 0x6B3F04u, 4u);
        const uint64_t next = m_nextDeadlineCycle.load(std::memory_order_acquire);
        if ((given != reached || m_rdram[0x6B3EF8u] != 0u) && next > m_eeCycle + cycles)
        {
            const uint64_t skip = std::min<uint64_t>(next - m_eeCycle - cycles, kVBlankPeriodCycles);
            accountCycles(static_cast<uint32_t>(skip));
            g_ps2xTurnSkipped8106.fetch_add(skip, std::memory_order_relaxed);
        }
    }
    accountCycles(cycles);
    if (g_ps2xNoYield > 0)
    {
        return false;
    }

    if (m_checkpointPending.load(std::memory_order_acquire) ||
        m_stopRequested.load(std::memory_order_acquire))
    {
        return true;
    }

    const uint64_t nextEventCycle = m_nextDeadlineCycle.load(std::memory_order_acquire);
    if (nextEventCycle != 0u && m_eeCycle >= nextEventCycle)
    {
        m_checkpointPending.store(true, std::memory_order_release);
        return true;
    }
    // port 8119: the vblank's real time came before its EE count (every 64th safe point reads the clock)
    if (on8119())
    {
        static uint32_t s_tick8119 = 0u;
        if ((++s_tick8119 & 63u) == 0u &&
            g_vbHost8119.load(std::memory_order_acquire) != std::numeric_limits<int64_t>::max() &&
            (kernelNow() - std::chrono::duration_cast<std::chrono::steady_clock::duration>(late8127())).time_since_epoch().count() >=
                g_vbHost8119.load(std::memory_order_acquire)) // (port 8127: a frame late)
        {
            m_checkpointPending.store(true, std::memory_order_release);
            return true;
        }
    }

    // sho patch 0040: an interrupt held back while the running thread had interrupts disabled is taken as soon as
    // it enables them again (EI), at the next safe point
    if (!m_pendingInvocations.empty() && m_currentThreadId != 0)
    {
        const GuestThread *self = currentThread();
        if (self != nullptr && self->invocations.empty() && interruptsEnabled(self->context) &&
            dueAt8117(m_eeCycle, m_pendingInvocations.front().notBeforeCycle)) // (port 8117)
        {
            return true;
        }
    }

    if (m_eeCycle < m_sliceEndCycle)
    {
        return false;
    }

    const GuestThread *running = currentThread();
    // port 5540 (12-03, requested: the real PS2 wins over PS2Recomp): PS2RECOMP-QUIRK: at the end of a time slice PS2Recomp
    // switched to any ready thread of the SAME priority (round robin). The PS2's EE kernel has no time slices: a
    // running thread keeps the CPU until it waits, sleeps, rotates the ready queue itself (RotateThreadReadyQueue) or
    // a thread of HIGHER priority (lower number) becomes ready. Now only a higher one takes over here (the same rule
    // as a wake-up preempting). PS2X_5540_OFF=1: round robin as before.
    static const bool s_off5540 = []
    {
        const char *e = std::getenv("PS2X_5540_OFF");
        return e && e[0] == '1';
    }();
    if (running != nullptr &&
        (s_off5540 ? hasReadyAtOrAbovePriority(running->currentPriority)
                   : (running->currentPriority > 0 && hasReadyAtOrAbovePriority(running->currentPriority - 1))))
    {
        m_rescheduleRequested = true;
        m_timeSliceExpired = true;
        return true;
    }

    renewTimeSlice();
    return false;
}

void EeScheduler::accountCycles(uint32_t cycles) noexcept
{
    const uint64_t elapsed = std::max<uint64_t>(1u, cycles);
    m_eeCycle += elapsed;
    // port 4840: the EE timers count the game's own clock (ps2x_clock: its vsyncs, the host's time between them),
    // not the emulated CPU cycles; PS2X_4840_OFF=1: as before
    uint64_t timerCycles = elapsed;
    if (ps2x::clock::drivesTimers())
    {
        static uint64_t s_last = ps2x::clock::gameEeCycles();
        const uint64_t now = ps2x::clock::gameEeCycles();
        timerCycles = now > s_last ? now - s_last : 0u;
        s_last = now > s_last ? now : s_last;
    }
    m_pendingEeTimerInterrupts |= m_runtime.memory().advanceEeTimers(timerCycles);
    // port 4888: the IOP (the game's sound engine rwa and the other hand-written modules, their threads, timers and
    // the sound chip they drive) runs on the same game clock as the EE timers (4840), not on counted EE CPU cycles,
    // which mean nothing now the game is native C++. PS2X_4888_OFF=1 (or PS2X_4840_OFF=1): EE cycles as before
    static const bool s_iop4888 = []
    {
        const char *e = std::getenv("PS2X_4888_OFF");
        return !(e && e[0] == '1');
    }();
    m_runtime.advanceIopEeCycles(s_iop4888 && ps2x::clock::drivesTimers() ? timerCycles : elapsed);
    if (m_pendingEeTimerInterrupts != 0u)
    {
        m_checkpointPending.store(true, std::memory_order_release);
    }
}

bool EeScheduler::isExecutingGuest() const noexcept
{
    return m_guestExecuting.load(std::memory_order_acquire);
}

void EeScheduler::setupCurrentThread(uint32_t stack, uint32_t stackSize, uint32_t gp)
{
    assertExecutor();
    GuestThread *target = currentThread();
    if (!target)
    {
        return;
    }

    target->stack = stack;
    target->stackSize = stackSize;
    target->gp = gp;
    publishSnapshot();
}

int EeScheduler::createThread(const EeThreadCreateParams &params)
{
    assertExecutor();
    if (params.priority < 1 || params.priority >= kPriorityCount)
    {
        return KE_ILLEGAL_PRIORITY;
    }

    const int id = allocateThreadId();
    if (id == 0)
    {
        return KE_ERROR;
    }

    GuestThread thread{};
    thread.id = id;
    thread.entry = params.entry;
    thread.stack = params.stack;
    thread.stackSize = params.stackSize;
    thread.gp = params.gp;
    thread.attr = params.attr;
    thread.option = params.option;
    thread.initialPriority = params.priority;
    thread.currentPriority = params.priority;
    thread.status = EeThreadStatus::Dormant;
    m_threads.emplace(id, std::move(thread));
    publishSnapshot();
    return id;
}

int EeScheduler::deleteThread(int id, uint32_t &ownedStack)
{
    assertExecutor();
    ownedStack = 0;
    if (id <= kMainThreadId)
    {
        return KE_ILLEGAL_THID;
    }
    auto it = m_threads.find(id);
    if (it == m_threads.end())
    {
        return KE_UNKNOWN_THID;
    }
    if (it->second.status != EeThreadStatus::Dormant)
    {
        return KE_NOT_DORMANT;
    }
    if (it->second.ownsStack)
    {
        ownedStack = it->second.stack;
    }
    m_threads.erase(it);
    publishSnapshot();
    return KE_OK;
}

int EeScheduler::startThread(int id, uint32_t arg, const R5900Context &caller, bool interruptSafe)
{
    assertExecutor();
    GuestThread *target = thread(id);
    if (!target)
    {
        return KE_UNKNOWN_THID;
    }
    if (target->status != EeThreadStatus::Dormant)
    {
        return KE_NOT_DORMANT;
    }

    target->context = R5900Context{};
    target->context.pc = target->entry;
    target->arg = arg;
    target->suspendCount = 0;
    target->wakeupCount = 0;
    target->wait = {};
    SET_GPR_U32(&target->context, 4, arg);
    SET_GPR_U32(&target->context, 28, target->gp != 0u ? target->gp : getRegU32(&caller, 28));
    const uint32_t stackTop = target->stack != 0u
                                  ? (target->stack + target->stackSize) & ~0xFu
                                  : getRegU32(&caller, 29);
    SET_GPR_U32(&target->context, 29, stackTop);
    SET_GPR_U32(&target->context, 31, 0u);
    enqueueReady(*target);
    requestPreemptionIfHigher(*target, interruptSafe);
    publishSnapshot();
    return KE_OK;
}

[[noreturn]] void EeScheduler::exitCurrent(bool deleteThreadRecord)
{
    assertExecutor();
    GuestThread *exiting = currentThread();
    assert(exiting != nullptr);
    const int id = exiting->id;
    const uint32_t ownedStack = deleteThreadRecord && exiting->ownsStack ? exiting->stack : 0u;
    makeDormant(*exiting);
    m_currentThreadId = 0;
    if (deleteThreadRecord && id != kMainThreadId)
    {
        m_threads.erase(id);
    }
    if (ownedStack != 0u)
    {
        m_runtime.guestFree(ownedStack);
    }
    publishSnapshot();
    throw EeDispatcherTransfer{};
}

int EeScheduler::terminateThread(int id, uint32_t &ownedStack, bool interruptSafe)
{
    assertExecutor();
    ownedStack = 0;
    if (id == 0 || id == m_currentThreadId)
    {
        return KE_ILLEGAL_THID;
    }
    GuestThread *target = thread(id);
    if (!target)
    {
        return KE_UNKNOWN_THID;
    }
    if (target->status == EeThreadStatus::Dormant)
    {
        return KE_DORMANT;
    }
    if (target->ownsStack)
    {
        ownedStack = target->stack;
        target->ownsStack = false;
    }
    makeDormant(*target);
    (void)interruptSafe;
    publishSnapshot();
    return KE_OK;
}

int EeScheduler::suspendThread(int id, bool interruptSafe)
{
    assertExecutor();
    if (id == 0)
    {
        id = m_currentThreadId;
    }
    GuestThread *target = thread(id);
    if (!target)
    {
        return KE_UNKNOWN_THID;
    }
    if (target->status == EeThreadStatus::Dormant)
    {
        return KE_DORMANT;
    }

    ++target->suspendCount;
    switch (target->status)
    {
    case EeThreadStatus::Running:
        target->status = EeThreadStatus::Suspended;
        m_currentThreadId = 0;
        m_rescheduleRequested = true;
        break;
    case EeThreadStatus::Ready:
        removeReady(*target);
        target->status = EeThreadStatus::Suspended;
        break;
    case EeThreadStatus::Waiting:
        target->status = EeThreadStatus::WaitingSuspended;
        break;
    case EeThreadStatus::WaitingSuspended:
    case EeThreadStatus::Suspended:
        break;
    case EeThreadStatus::Dormant:
        break;
    }
    if (interruptSafe && m_insideInterrupt)
    {
        m_rescheduleRequested = true;
    }
    publishSnapshot();
    return KE_OK;
}

int EeScheduler::resumeThread(int id, bool interruptSafe)
{
    assertExecutor();
    if (id == 0)
    {
        return KE_ILLEGAL_THID;
    }
    GuestThread *target = thread(id);
    if (!target)
    {
        return KE_UNKNOWN_THID;
    }
    if (target->suspendCount == 0)
    {
        return KE_NOT_SUSPEND;
    }
    --target->suspendCount;
    if (target->suspendCount != 0)
    {
        return KE_OK;
    }
    if (target->status == EeThreadStatus::WaitingSuspended)
    {
        target->status = EeThreadStatus::Waiting;
    }
    else if (target->status == EeThreadStatus::Suspended)
    {
        enqueueReady(*target);
        requestPreemptionIfHigher(*target, interruptSafe);
    }
    publishSnapshot();
    return KE_OK;
}

void EeScheduler::sleepCurrent()
{
    assertExecutor();
    GuestThread *self = currentThread();
    assert(self != nullptr);
    if (self->wakeupCount != 0u)
    {
        --self->wakeupCount;
        setReturnS32(&self->activeContext(), KE_OK);
        return;
    }
    blockCurrent(EeWaitState{EeWaitReason::Sleep, std::monostate{}});
}

int EeScheduler::wakeupThread(int id, bool interruptSafe)
{
    assertExecutor();
    if (id == 0 || id == m_currentThreadId)
    {
        return KE_ILLEGAL_THID;
    }
    GuestThread *target = thread(id);
    if (!target)
    {
        return KE_UNKNOWN_THID;
    }
    if (target->status == EeThreadStatus::Dormant)
    {
        return KE_DORMANT;
    }
    if ((target->status == EeThreadStatus::Waiting || target->status == EeThreadStatus::WaitingSuspended) &&
        target->wait.reason == EeWaitReason::Sleep)
    {
        makeReady(*target, KE_OK, interruptSafe);
    }
    else
    {
        ++target->wakeupCount;
    }
    publishSnapshot();
    return KE_OK;
}

int EeScheduler::cancelWakeup(int id)
{
    assertExecutor();
    if (id == 0)
    {
        id = m_currentThreadId;
    }
    GuestThread *target = thread(id);
    if (!target)
    {
        return KE_UNKNOWN_THID;
    }
    const int old = static_cast<int>(target->wakeupCount);
    target->wakeupCount = 0;
    publishSnapshot();
    return old;
}

int EeScheduler::changePriority(int id, int priority, bool interruptSafe, int &oldPriority)
{
    assertExecutor();
    if (priority < 1 || priority >= kPriorityCount)
    {
        return KE_ILLEGAL_PRIORITY;
    }
    if (id == 0)
    {
        id = m_currentThreadId;
    }
    GuestThread *target = thread(id);
    if (!target)
    {
        return KE_UNKNOWN_THID;
    }
    oldPriority = target->currentPriority;
    if (target->status == EeThreadStatus::Ready)
    {
        removeReady(*target);
        target->currentPriority = priority;
        enqueueReady(*target);
        requestPreemptionIfHigher(*target, interruptSafe);
    }
    else
    {
        target->currentPriority = priority;
        if (target->status == EeThreadStatus::Running)
        {
            for (int p = 0; p < target->currentPriority; ++p)
            {
                if (!m_readyQueues[p].empty())
                {
                    m_rescheduleRequested = true;
                    break;
                }
            }
        }
    }
    publishSnapshot();
    return KE_OK;
}

int EeScheduler::rotateReadyQueue(int priority, bool interruptSafe)
{
    assertExecutor();
    if (priority == 0)
    {
        const GuestThread *self = currentThread();
        priority = self ? self->currentPriority : 0;
    }
    if (priority < 0 || priority >= kPriorityCount)
    {
        return KE_ILLEGAL_PRIORITY;
    }

    GuestThread *self = currentThread();
    if (self && self->currentPriority == priority)
    {
        enqueueReady(*self);
        m_currentThreadId = 0;
        m_rescheduleRequested = true;
    }
    else
    {
        auto &queue = m_readyQueues[priority];
        if (queue.size() > 1u)
        {
            const int head = queue.front();
            queue.pop_front();
            queue.push_back(head);
        }
    }
    (void)interruptSafe;
    publishSnapshot();
    return KE_OK;
}

int EeScheduler::releaseWait(int id, bool interruptSafe)
{
    assertExecutor();
    if (id == 0)
    {
        return KE_ILLEGAL_THID;
    }
    GuestThread *target = thread(id);
    if (!target)
    {
        return KE_UNKNOWN_THID;
    }
    if (target->status != EeThreadStatus::Waiting && target->status != EeThreadStatus::WaitingSuspended)
    {
        return KE_NOT_WAIT;
    }
    removeFromWaitObject(*target);
    makeReady(*target, KE_RELEASE_WAIT, interruptSafe);
    publishSnapshot();
    return KE_OK;
}

void EeScheduler::transferIfRequested(bool interruptSafe)
{
    assertExecutor();
    if (interruptSafe || m_insideInterrupt || !m_rescheduleRequested)
    {
        return;
    }
    if (m_currentThreadId != 0)
    {
        GuestThread *self = currentThread();
        assert(self != nullptr);
        enqueueReady(*self, true);
        m_currentThreadId = 0;
    }
    m_rescheduleRequested = false;
    m_timeSliceExpired = false;
    publishSnapshot();
    throw EeDispatcherTransfer{};
}

int EeScheduler::createSemaphore(int initCount, int maxCount, uint32_t attr, uint32_t option)
{
    assertExecutor();
    if (maxCount <= 0 || initCount < 0 || initCount > maxCount)
    {
        return KE_ERROR;
    }
    const int id = allocatePositiveId(m_nextSemaphoreId, m_semaphores);
    if (id == 0)
    {
        return KE_ERROR;
    }
    EeSemaphore semaphore{};
    semaphore.id = id;
    semaphore.count = initCount;
    semaphore.maxCount = maxCount;
    semaphore.initCount = initCount;
    semaphore.attr = attr;
    semaphore.option = option;
    m_semaphores.emplace(id, std::move(semaphore));
    publishSnapshot();
    return id;
}

int EeScheduler::deleteSemaphore(int id, bool interruptSafe)
{
    assertExecutor();
    auto it = m_semaphores.find(id);
    if (it == m_semaphores.end())
    {
        return KE_UNKNOWN_SEMID;
    }
    std::deque<int> waiters = std::move(it->second.waiters);
    m_semaphores.erase(it);
    for (const int threadId : waiters)
    {
        if (GuestThread *waiter = thread(threadId))
        {
            makeReady(*waiter, KE_WAIT_DELETE, interruptSafe);
        }
    }
    publishSnapshot();
    return id;
}

int EeScheduler::signalSemaphore(int id, bool interruptSafe)
{
    assertExecutor();
    EeSemaphore *object = semaphore(id);
    if (!object)
    {
        return KE_UNKNOWN_SEMID;
    }
    if (!object->waiters.empty())
    {
        const int waiterId = object->waiters.front();
        object->waiters.pop_front();
        GuestThread *waiter = thread(waiterId);
        assert(waiter != nullptr);
        makeReady(*waiter, id, interruptSafe);
        publishSnapshot();
        return id;
    }
    if (object->count == object->maxCount)
    {
        return KE_SEMA_OVF;
    }
    ++object->count;
    publishSnapshot();
    return id;
}

int EeScheduler::pollSemaphore(int id)
{
    assertExecutor();
    EeSemaphore *object = semaphore(id);
    if (!object)
    {
        return KE_UNKNOWN_SEMID;
    }
    if (object->count == 0)
    {
        return KE_SEMA_ZERO;
    }
    --object->count;
    publishSnapshot();
    return id;
}

void EeScheduler::waitSemaphore(int id)
{
    assertExecutor();
    EeSemaphore *object = semaphore(id);
    if (!object)
    {
        GuestThread *self = currentThread();
        assert(self != nullptr);
        setReturnS32(&self->activeContext(), KE_UNKNOWN_SEMID);
        return;
    }
    if (object->count != 0)
    {
        --object->count;
        GuestThread *self = currentThread();
        assert(self != nullptr);
        setReturnS32(&self->activeContext(), id);
        publishSnapshot();
        return;
    }
    GuestThread *self = currentThread();
    assert(self != nullptr);
    object->waiters.push_back(self->id);
    blockCurrent(EeWaitState{EeWaitReason::Semaphore, EeSemaphoreWait{id}});
}

int EeScheduler::createEventFlag(uint32_t initialBits, uint32_t attr, uint32_t option)
{
    assertExecutor();
    const int id = allocatePositiveId(m_nextEventFlagId, m_eventFlags);
    if (id == 0)
    {
        return KE_ERROR;
    }
    EeEventFlag flag{};
    flag.id = id;
    flag.attr = attr;
    flag.option = option;
    flag.initBits = initialBits;
    flag.bits = initialBits;
    m_eventFlags.emplace(id, std::move(flag));
    publishSnapshot();
    return id;
}

int EeScheduler::deleteEventFlag(int id, bool interruptSafe)
{
    assertExecutor();
    auto it = m_eventFlags.find(id);
    if (it == m_eventFlags.end())
    {
        return KE_UNKNOWN_EVFID;
    }
    std::deque<int> waiters = std::move(it->second.waiters);
    m_eventFlags.erase(it);
    for (const int threadId : waiters)
    {
        if (GuestThread *waiter = thread(threadId))
        {
            makeReady(*waiter, KE_WAIT_DELETE, interruptSafe);
        }
    }
    publishSnapshot();
    return KE_OK;
}

int EeScheduler::setEventFlag(int id, uint32_t bits, bool interruptSafe)
{
    assertExecutor();
    EeEventFlag *flag = eventFlag(id);
    if (!flag)
    {
        return KE_UNKNOWN_EVFID;
    }
    flag->bits |= bits;
    finishEventWaiters(*flag, interruptSafe);
    publishSnapshot();
    return KE_OK;
}

int EeScheduler::clearEventFlag(int id, uint32_t mask)
{
    assertExecutor();
    EeEventFlag *flag = eventFlag(id);
    if (!flag)
    {
        return KE_UNKNOWN_EVFID;
    }
    flag->bits &= mask;
    publishSnapshot();
    return KE_OK;
}

int EeScheduler::pollEventFlag(int id, uint32_t bits, uint32_t mode, uint32_t &observedBits)
{
    assertExecutor();
    EeEventFlag *flag = eventFlag(id);
    if (!flag)
    {
        return KE_UNKNOWN_EVFID;
    }
    if (!eventCondition(flag->bits, bits, mode))
    {
        return KE_EVF_COND;
    }
    observedBits = flag->bits;
    if ((mode & WEF_CLEAR_ALL) != 0u)
    {
        flag->bits = 0;
    }
    else if ((mode & WEF_CLEAR) != 0u)
    {
        flag->bits &= ~bits;
    }
    publishSnapshot();
    return KE_OK;
}

void EeScheduler::waitEventFlag(int id, uint32_t bits, uint32_t mode, uint32_t resultAddress)
{
    assertExecutor();
    EeEventFlag *flag = eventFlag(id);
    GuestThread *self = currentThread();
    assert(self != nullptr);
    if (!flag)
    {
        setReturnS32(&self->activeContext(), KE_UNKNOWN_EVFID);
        return;
    }
    if (eventCondition(flag->bits, bits, mode))
    {
        const uint32_t observed = flag->bits;
        writeGuestU32(resultAddress, observed);
        if ((mode & WEF_CLEAR_ALL) != 0u)
        {
            flag->bits = 0;
        }
        else if ((mode & WEF_CLEAR) != 0u)
        {
            flag->bits &= ~bits;
        }
        setReturnS32(&self->activeContext(), KE_OK);
        publishSnapshot();
        return;
    }
    flag->waiters.push_back(self->id);
    blockCurrent(EeWaitState{EeWaitReason::EventFlag,
                             EeEventFlagWait{id, bits, mode, resultAddress}});
}

int EeScheduler::setAlarm(uint16_t ticks,
                          uint32_t handler,
                          uint32_t argument,
                          uint32_t gp,
                          uint32_t sp)
{
    assertExecutor();
    if (handler == 0u || !m_runtime.hasFunction(handler))
    {
        return KE_ERROR;
    }
    const int id = allocatePositiveId(m_nextAlarmId, m_alarms);
    if (id == 0)
    {
        return KE_ERROR;
    }
    m_alarms.emplace(id, EeAlarm{id, ticks, handler, argument, gp, sp});
    const uint64_t tickCount = ticks == 0u ? 1u : static_cast<uint64_t>(ticks);
    scheduleEvent(m_eeCycle + tickCount * kAlarmTickCycles,
                  kernelNow() + std::chrono::microseconds(tickCount * kAlarmTickMicroseconds),
                  EeEvent{EeEventType::Alarm, static_cast<uint32_t>(id), 0});
    return id;
}

int EeScheduler::cancelAlarm(int id)
{
    assertExecutor();
    if (m_alarms.erase(id) == 0u)
    {
        return KE_ERROR;
    }
    {
        std::lock_guard lock(m_eventMutex);
        std::erase_if(m_deadlines, [id](const ScheduledEvent &scheduled)
                      { return scheduled.event.type == EeEventType::Alarm &&
                               scheduled.event.id == static_cast<uint32_t>(id); });
        updateNextDeadline();
    }
    return KE_OK;
}

void EeScheduler::queueInvocation(GuestInvocation invocation)
{
    assertExecutor();
    invocation.sequence = ++m_invocationSequence;
    m_pendingInvocations.push_back(std::move(invocation));
    m_checkpointPending.store(true, std::memory_order_release);
}

[[noreturn]] void EeScheduler::invokeCurrent(GuestInvocation invocation)
{
    assertExecutor();
    GuestThread *owner = currentThread();
    assert(owner != nullptr);
    if (getRegU32(&invocation.context, 29) == 0u)
    {
        SET_GPR_U32(&invocation.context, 29, invocationStackTop());
    }
    invocation.sequence = ++m_invocationSequence;
    owner->invocations.push_back(std::move(invocation));
    publishSnapshot();
    throw EeDispatcherTransfer{};
}

[[noreturn]] void EeScheduler::invokeCurrentSequence(std::vector<GuestInvocation> invocations)
{
    assertExecutor();
    GuestThread *owner = currentThread();
    assert(owner != nullptr);
    assert(!invocations.empty());
    for (auto it = invocations.rbegin(); it != invocations.rend(); ++it)
    {
        if (getRegU32(&it->context, 29) == 0u)
        {
            SET_GPR_U32(&it->context, 29, invocationStackTop());
        }
        it->sequence = ++m_invocationSequence;
        owner->invocations.push_back(std::move(*it));
    }
    publishSnapshot();
    throw EeDispatcherTransfer{};
}

bool EeScheduler::hasInvocation(GuestInvocationKind kind, uint64_t tag) const
{
    const GuestThread *owner = currentThread();
    if (!owner)
    {
        return false;
    }
    return std::any_of(owner->invocations.begin(), owner->invocations.end(),
                       [kind, tag](const GuestInvocation &invocation)
                       {
                           return invocation.kind == kind && invocation.tag == tag;
                       });
}

uint32_t EeScheduler::invocationStackTop()
{
    assertExecutor();
    const GuestThread *owner = currentThread();
    if (!owner)
    {
        throw std::logic_error("EE invocation stack requested without a current guest context");
    }
    const size_t depth = owner ? owner->invocations.size() : 0u;
    const uint64_t key = (static_cast<uint64_t>(static_cast<uint32_t>(owner->id)) << 32u) |
                         static_cast<uint32_t>(depth);
    const auto existing = m_invocationStackTops.find(key);
    if (existing != m_invocationStackTops.end())
    {
        return existing->second;
    }
    constexpr uint32_t kInvocationStackSize = 0x4000u;
    const uint32_t top = m_runtime.reserveAsyncCallbackStack(kInvocationStackSize, 16u);
    if (top == 0u)
    {
        throw std::runtime_error("EE invocation stack space exhausted");
    }
    m_invocationStackTops.emplace(key, top);
    return top;
}

int EeScheduler::addIrqHandler(bool dmac,
                               uint32_t cause,
                               uint32_t handler,
                               bool append,
                               uint32_t argument,
                               uint32_t gp,
                               uint32_t sp)
{
    assertExecutor();
    auto &handlers = dmac ? m_dmacHandlers : m_intcHandlers;
    int &nextId = dmac ? m_nextDmacHandlerId : m_nextIntcHandlerId;
    const int id = allocatePositiveId(nextId, handlers);
    if (id == 0)
    {
        return KE_ERROR;
    }
    int &head = dmac ? m_dmacHeadOrder : m_intcHeadOrder;
    int &tail = dmac ? m_dmacTailOrder : m_intcTailOrder;
    handlers.emplace(id,
                     EeIrqHandler{id,
                                  cause,
                                  handler,
                                  argument,
                                  gp,
                                  sp,
                                  true,
                                  append ? ++tail : --head});
    return id;
}

int EeScheduler::removeIrqHandler(bool dmac, uint32_t cause, int id)
{
    assertExecutor();
    auto &handlers = dmac ? m_dmacHandlers : m_intcHandlers;
    auto it = handlers.find(id);
    if (it != handlers.end() && it->second.cause == cause)
    {
        handlers.erase(it);
    }
    return KE_OK;
}

int EeScheduler::setIrqHandlerEnabled(bool dmac, int id, bool enabled)
{
    assertExecutor();
    auto &handlers = dmac ? m_dmacHandlers : m_intcHandlers;
    auto it = handlers.find(id);
    if (it != handlers.end())
    {
        it->second.enabled = enabled;
    }
    return KE_OK;
}

int EeScheduler::setIrqCauseEnabled(bool dmac, uint32_t cause, bool enabled)
{
    assertExecutor();
    if (cause < 32u)
    {
        uint32_t &mask = dmac ? m_enabledDmacMask : m_enabledIntcMask;
        if (enabled)
        {
            mask |= 1u << cause;
        }
        else
        {
            mask &= ~(1u << cause);
        }
    }
    return KE_OK;
}

void EeScheduler::dispatchIrq(bool dmac, uint32_t cause)
{
    assertExecutor();
    const uint32_t mask = dmac ? m_enabledDmacMask : m_enabledIntcMask;
    if (cause < 32u && (mask & (1u << cause)) == 0u)
    {
        return;
    }
    const auto &handlers = dmac ? m_dmacHandlers : m_intcHandlers;
    // port 12426: the handlers for this interrupt are gathered in a small array on the stack (a list on the PC heap
    // only past 8 of them), not a new list for every interrupt (run 124 call chains: dispatchIrq among the top PC
    // memory askers). Same handlers, same sort, same order. PS2X_12426_OFF=1: a new list each time, as before.
    static const bool s_on12426 = [] {
        const char *e = std::getenv("PS2X_12426_OFF");
        return !(e && e[0] == '1');
    }();
    EeIrqHandler few12426[8];
    size_t count12426 = 0;
    std::vector<EeIrqHandler> matching;
    for (const auto &[id, handler] : handlers)
    {
        (void)id;
        if (handler.enabled && handler.cause == cause && handler.handler != 0u &&
            m_runtime.hasFunction(handler.handler))
        {
            if (s_on12426 && matching.empty() && count12426 < 8u)
                few12426[count12426++] = handler;
            else
            {
                if (matching.empty() && count12426 != 0u) // a 9th: all of them go to the list, in the same order
                    matching.assign(few12426, few12426 + count12426);
                matching.push_back(handler);
            }
        }
    }
    EeIrqHandler *first12426 = matching.empty() ? few12426 : matching.data();
    EeIrqHandler *last12426 = matching.empty() ? few12426 + count12426 : matching.data() + matching.size();
    std::sort(first12426, last12426, [](const EeIrqHandler &left, const EeIrqHandler &right)
              { return left.order < right.order; });
    for (const EeIrqHandler *it12426 = first12426; it12426 != last12426; ++it12426)
    {
        const EeIrqHandler &handler = *it12426;
        if (dmac && t_ps2xSkipGsRunner9610 && handler.handler == 0x22D460u) // port 9610: ended in the runner's own turn
            continue;
        GuestInvocation invocation{};
        invocation.kind = GuestInvocationKind::Interrupt;
        invocation.context.pc = handler.handler;
        SET_GPR_U32(&invocation.context, 4, cause);
        SET_GPR_U32(&invocation.context, 5, handler.argument);
        SET_GPR_U32(&invocation.context, 28, handler.gp);
        SET_GPR_U32(&invocation.context, 29, 0u);
        SET_GPR_U32(&invocation.context, 31, 0u);
        // sho patch 0040: a DMA here completes the moment it starts; on the PS2 the transfer takes a while, so
        // its completion interrupt can't land inside the code that just started it (RenderWare kicks a channel,
        // then counts it as in flight; handling the completion in between loses the count and hangs the flip)
        if (dmac)
            invocation.notBeforeCycle = m_eeCycle + kDmacCompletionLatencyCycles;
        if (dmac && handler.handler == 0x22D460u && (cause == 1u || cause == 2u) && ps2xOn8117()) // port 8117
        {
            invocation.notBeforeCycle = kGsDone8117;
            static uint64_t s_n8117 = 0;
            static auto s_from8117 = std::chrono::steady_clock::now();
            ++s_n8117;
            const auto now8117 = std::chrono::steady_clock::now();
            if (now8117 - s_from8117 >= std::chrono::seconds(30))
            {
                std::fprintf(stderr, "[ee] port 8117: last 30 s: %llu GS transfer-done handlers due as soon as their kick finished\n",
                             static_cast<unsigned long long>(s_n8117));
                s_n8117 = 0;
                s_from8117 = now8117;
            }
        }
        queueInvocation(std::move(invocation));
    }
}

void EeScheduler::setVSyncFlag(uint32_t flagAddress, uint32_t tickAddress)
{
    assertExecutor();
    m_vsyncFlagAddress = flagAddress;
    m_vsyncTickAddress = tickAddress;
    writeGuestU32(flagAddress, 0u);
    if (tickAddress != 0u)
    {
        const uint32_t physical = tickAddress & 0x1FFFFFFFu;
        if (m_rdram && physical <= g_ps2xRamBytes9711 - sizeof(uint64_t))
        {
            const uint64_t zero = 0u;
            std::memcpy(m_rdram + physical, &zero, sizeof(zero));
        }
    }
}

uint64_t EeScheduler::currentVSyncTick() const noexcept
{
    return m_vsyncTick;
}

uint32_t EeScheduler::setGsVSyncCallback(uint32_t callback, uint32_t gp, uint32_t sp)
{
    assertExecutor();
    (void)sp;
    const uint32_t previous = m_gsVSyncCallback;
    m_gsVSyncCallback = callback;
    m_gsVSyncCallbackGp = gp;
    m_gsVSyncCallbackSp = 0u;
    return previous;
}

[[noreturn]] void EeScheduler::waitVSync(uint64_t afterTick, int fixedResult, std::function<void(R5900Context &)> completion)
{
    blockCurrent(EeWaitState{
        EeWaitReason::VSync,
        EeVSyncWait{afterTick, fixedResult},
        std::move(completion)});
}

void EeScheduler::completeVSync(uint64_t tick)
{
    assertExecutor();
    ps2xCaptureOnVSync(tick);
    std::vector<int> completed;
    for (const auto &[id, candidate] : m_threads)
    {
        if ((candidate.status == EeThreadStatus::Waiting || candidate.status == EeThreadStatus::WaitingSuspended) &&
            candidate.wait.reason == EeWaitReason::VSync &&
            std::get<EeVSyncWait>(candidate.wait.payload).afterTick < tick)
        {
            completed.push_back(id);
        }
    }
    std::sort(completed.begin(), completed.end());
    for (const int id : completed)
    {
        GuestThread *waiter = thread(id);
        assert(waiter != nullptr);
        const EeVSyncWait wait = std::get<EeVSyncWait>(waiter->wait.payload);
        const int result = wait.fixedResult >= 0
                               ? wait.fixedResult
                               : static_cast<int>((tick - 1u) & 1u);
        makeReady(*waiter, result, false);
    }
    publishSnapshot();
}

void EeScheduler::completeExternalWait(uint32_t type, uint64_t token, int result)
{
    assertExecutor();
    std::vector<int> completed;
    for (const auto &[id, candidate] : m_threads)
    {
        if ((candidate.status != EeThreadStatus::Waiting && candidate.status != EeThreadStatus::WaitingSuspended) ||
            (candidate.wait.reason != EeWaitReason::External &&
             candidate.wait.reason != EeWaitReason::Mpeg))
        {
            continue;
        }
        const auto &external = std::get<EeExternalWait>(candidate.wait.payload);
        if (external.type == type && external.token == token)
        {
            completed.push_back(id);
        }
    }
    std::sort(completed.begin(), completed.end());
    for (const int id : completed)
    {
        GuestThread *waiter = thread(id);
        assert(waiter != nullptr);
        makeReady(*waiter, result, false);
    }
    publishSnapshot();
}

[[noreturn]] void EeScheduler::waitExternal(EeWaitReason reason,
                                            uint32_t type,
                                            uint64_t token,
                                            std::function<void(R5900Context &)> completion)
{
    EeWaitState wait{reason, EeExternalWait{type, token}, std::move(completion)};
    blockCurrent(std::move(wait));
}

GuestThread *EeScheduler::thread(int id)
{
    auto it = m_threads.find(id);
    return it == m_threads.end() ? nullptr : &it->second;
}

const GuestThread *EeScheduler::thread(int id) const
{
    auto it = m_threads.find(id);
    return it == m_threads.end() ? nullptr : &it->second;
}

EeSemaphore *EeScheduler::semaphore(int id)
{
    auto it = m_semaphores.find(id);
    return it == m_semaphores.end() ? nullptr : &it->second;
}

const EeSemaphore *EeScheduler::semaphore(int id) const
{
    auto it = m_semaphores.find(id);
    return it == m_semaphores.end() ? nullptr : &it->second;
}

EeEventFlag *EeScheduler::eventFlag(int id)
{
    auto it = m_eventFlags.find(id);
    return it == m_eventFlags.end() ? nullptr : &it->second;
}

const EeEventFlag *EeScheduler::eventFlag(int id) const
{
    auto it = m_eventFlags.find(id);
    return it == m_eventFlags.end() ? nullptr : &it->second;
}

GuestThread *EeScheduler::currentThread()
{
    return thread(m_currentThreadId);
}

const GuestThread *EeScheduler::currentThread() const
{
    return thread(m_currentThreadId);
}

int EeScheduler::currentThreadId() const noexcept
{
    return m_currentThreadId;
}

R5900Context *EeScheduler::currentContext()
{
    GuestThread *self = currentThread();
    return self ? &self->activeContext() : nullptr;
}

uint8_t *EeScheduler::rdram() const noexcept
{
    return m_rdram;
}

void EeScheduler::bindMainContextForSyscall(R5900Context &ctx, uint8_t *rdram)
{
    if (m_executorThread == std::thread::id{})
    {
        reset(rdram, ctx);
        GuestThread *main = selectReady();
        assert(main != nullptr);
        makeRunning(*main);
        return;
    }
    assertExecutor();
    m_rdram = rdram;
    if (m_currentThreadId == 0)
    {
        GuestThread *main = thread(kMainThreadId);
        assert(main != nullptr);
        assert(main->status == EeThreadStatus::Ready);
        removeReady(*main);
        makeRunning(*main);
    }
}

EeKernelSnapshot EeScheduler::snapshot() const
{
    std::lock_guard lock(m_snapshotMutex);
    return m_snapshot;
}

// port 12403 (arenas, from 12400's count: this function was among the steady per-frame callers of new): the lists of
// the snapshot it replaces are kept and filled again next time (clear() keeps their room), so a snapshot costs no new
// once the lists are big enough. The same values as before end up in m_snapshot. PS2X_12403_OFF=1: fresh lists each time
static bool on12403()
{
    static const bool on = []
    {
        const char *e = std::getenv("PS2X_12403_OFF");
        return !(e && e[0] == '1');
    }();
    return on;
}

void EeScheduler::publishSnapshot()
{
    EeKernelSnapshot next{};
    if (on12403())
    {
        next.threads.swap(m_snapshotSpare12403.threads);
        next.semaphores.swap(m_snapshotSpare12403.semaphores);
        next.eventFlags.swap(m_snapshotSpare12403.eventFlags);
        next.threads.clear();
        next.semaphores.clear();
        next.eventFlags.clear();
    }
    next.sequence = ++m_snapshotSequence;
    next.eeCycle = m_eeCycle;
    next.sliceEndCycle = m_sliceEndCycle;
    next.nextEventCycle = m_nextDeadlineCycle.load(std::memory_order_acquire);
    next.runningThreadId = m_currentThreadId;
    next.threads.reserve(m_threads.size());
    for (const auto &[id, item] : m_threads)
    {
        if (id < 0)
        {
            continue;
        }
        EeThreadSnapshot snapshot{};
        snapshot.id = id;
        const R5900Context &context = item.activeContext();
        snapshot.pc = context.pc;
        snapshot.ra = getRegU32(&context, 31);
        snapshot.sp = getRegU32(&context, 29);
        snapshot.contextGp = getRegU32(&context, 28);
        snapshot.entry = item.entry;
        snapshot.stack = item.stack;
        snapshot.stackSize = item.stackSize;
        snapshot.gp = item.gp;
        snapshot.initialPriority = item.initialPriority;
        snapshot.currentPriority = item.currentPriority;
        snapshot.status = item.status;
        snapshot.waitReason = item.wait.reason;
        snapshot.waitId = waitObjectId(item.wait);
        snapshot.suspendCount = item.suspendCount;
        snapshot.wakeupCount = item.wakeupCount;
        snapshot.invocationDepth = static_cast<uint32_t>(item.invocations.size());
        next.threads.push_back(snapshot);
    }
    std::sort(next.threads.begin(), next.threads.end(), [](const auto &left, const auto &right)
              { return left.id < right.id; });
    next.semaphores.reserve(m_semaphores.size());
    for (const auto &[id, item] : m_semaphores)
    {
        next.semaphores.push_back(EeSemaphoreSnapshot{id,
                                                      item.count,
                                                      item.maxCount,
                                                      static_cast<uint32_t>(item.waiters.size())});
    }
    std::sort(next.semaphores.begin(), next.semaphores.end(), [](const auto &left, const auto &right)
              { return left.id < right.id; });
    next.eventFlags.reserve(m_eventFlags.size());
    for (const auto &[id, item] : m_eventFlags)
    {
        next.eventFlags.push_back(EeEventFlagSnapshot{id,
                                                      item.bits,
                                                      item.initBits,
                                                      item.attr,
                                                      static_cast<uint32_t>(item.waiters.size())});
    }
    std::sort(next.eventFlags.begin(), next.eventFlags.end(), [](const auto &left, const auto &right)
              { return left.id < right.id; });
    {
        std::lock_guard lock(m_snapshotMutex);
        if (on12403())
            std::swap(m_snapshot, next); // (port 12403: next now holds the old lists)
        else
            m_snapshot = std::move(next);
    }
    if (on12403())
    {
        m_snapshotSpare12403.threads.swap(next.threads);
        m_snapshotSpare12403.semaphores.swap(next.semaphores);
        m_snapshotSpare12403.eventFlags.swap(next.eventFlags);
    }
}

void EeScheduler::assertExecutor() const
{
    assert(m_executorThread == std::this_thread::get_id());
}

int EeScheduler::allocateThreadId()
{
    for (int attempts = 0; attempts <= kLastThreadId - kFirstThreadId; ++attempts)
    {
        const int candidate = m_nextThreadId;
        m_nextThreadId = candidate == kLastThreadId ? kFirstThreadId : candidate + 1;
        if (!m_threads.contains(candidate))
        {
            return candidate;
        }
    }
    return 0;
}

GuestThread &EeScheduler::acquireInvocationThread()
{
    for (auto &[id, candidate] : m_threads)
    {
        if (id < 0 && candidate.status == EeThreadStatus::Dormant && candidate.invocations.empty())
        {
            return candidate;
        }
    }

    GuestThread dispatcher{};
    dispatcher.id = m_nextInvocationThreadId--;
    dispatcher.initialPriority = 0;
    dispatcher.currentPriority = 0;
    dispatcher.status = EeThreadStatus::Dormant;
    return m_threads.emplace(dispatcher.id, std::move(dispatcher)).first->second;
}

void EeScheduler::enqueueReady(GuestThread &item, bool front)
{
    assert(item.currentPriority >= 0 && item.currentPriority < kPriorityCount);
    item.status = EeThreadStatus::Ready;
    auto &queue = m_readyQueues[item.currentPriority];
    if (front)
    {
        queue.push_front(item.id);
    }
    else
    {
        queue.push_back(item.id);
    }
}

void EeScheduler::removeReady(GuestThread &item)
{
    if (item.status != EeThreadStatus::Ready)
    {
        return;
    }
    auto &queue = m_readyQueues[item.currentPriority];
    auto it = std::find(queue.begin(), queue.end(), item.id);
    assert(it != queue.end());
    queue.erase(it);
}

GuestThread *EeScheduler::selectReady()
{
    for (auto &queue : m_readyQueues)
    {
        if (queue.empty())
        {
            continue;
        }
        for (auto it = queue.begin(); it != queue.end(); ++it)
        {
            const int id = *it;
            if (isOuterParked(id))
            {
                // 0003: its hand-written frame is further down this host stack, so it can only go on once the
                // thread waiting in place above it is back
                if (!m_parkedSkipWarned)
                {
                    m_parkedSkipWarned = true;
                    std::fprintf(stderr, "[decomp] thread %d is ready but waits behind a hand-written function of"
                                         " thread %d waiting in place (if the game stops here, this is why)\n",
                                 id, m_parked.back().threadId);
                }
                continue;
            }
            queue.erase(it);
            GuestThread *selected = thread(id);
            assert(selected != nullptr);
            assert(selected->status == EeThreadStatus::Ready);
            return selected;
        }
    }
    return nullptr;
}

void EeScheduler::makeRunning(GuestThread &item)
{
    assert(m_currentThreadId == 0);
    assert(item.status == EeThreadStatus::Ready);
    item.status = EeThreadStatus::Running;
    m_currentThreadId = item.id;
    renewTimeSlice();
}

void EeScheduler::makeDormant(GuestThread &item)
{
    removeReady(item);
    removeFromWaitObject(item);
    item.status = EeThreadStatus::Dormant;
    item.wait = {};
    item.resumeCompletion = {};
    item.suspendCount = 0;
    item.wakeupCount = 0;
    item.invocations.clear();
}

void EeScheduler::removeFromWaitObject(GuestThread &item)
{
    const int id = item.id;
    if (item.wait.reason == EeWaitReason::Semaphore)
    {
        const int objectId = std::get<EeSemaphoreWait>(item.wait.payload).id;
        if (EeSemaphore *object = semaphore(objectId))
        {
            auto it = std::find(object->waiters.begin(), object->waiters.end(), id);
            if (it != object->waiters.end())
            {
                object->waiters.erase(it);
            }
        }
    }
    else if (item.wait.reason == EeWaitReason::EventFlag)
    {
        const int objectId = std::get<EeEventFlagWait>(item.wait.payload).id;
        if (EeEventFlag *object = eventFlag(objectId))
        {
            auto it = std::find(object->waiters.begin(), object->waiters.end(), id);
            if (it != object->waiters.end())
            {
                object->waiters.erase(it);
            }
        }
    }
    item.wait = {};
}

void EeScheduler::blockCurrent(EeWaitState wait)
{
    GuestThread *self = currentThread();
    assert(self != nullptr);
    self->wait = std::move(wait);
    self->status = self->suspendCount == 0 ? EeThreadStatus::Waiting : EeThreadStatus::WaitingSuspended;
    m_currentThreadId = 0;
    publishSnapshot();
    throw EeDispatcherTransfer{};
}

void EeScheduler::makeReady(GuestThread &item, int result, bool interruptSafe)
{
    auto completion = std::move(item.wait.completion);
    item.wait = {};
    setReturnS32(&item.activeContext(), result);
    item.resumeCompletion = std::move(completion);
    if (item.suspendCount != 0)
    {
        item.status = EeThreadStatus::Suspended;
        return;
    }
    enqueueReady(item);
    requestPreemptionIfHigher(item, interruptSafe);
}

void EeScheduler::requestPreemptionIfHigher(const GuestThread &readyThread, bool interruptSafe)
{
    const GuestThread *running = currentThread();
    if (!running || readyThread.currentPriority >= running->currentPriority)
    {
        return;
    }
    m_rescheduleRequested = true;
    if (interruptSafe || m_insideInterrupt)
    {
        m_checkpointPending.store(true, std::memory_order_release);
    }
}

void EeScheduler::applyPendingPreemption()
{
    if (!m_rescheduleRequested)
    {
        return;
    }
    if (m_currentThreadId == 0)
    {
        m_rescheduleRequested = false;
        m_timeSliceExpired = false;
        return;
    }
    GuestThread *self = currentThread();
    assert(self != nullptr);
    enqueueReady(*self, !m_timeSliceExpired);
    m_currentThreadId = 0;
    m_rescheduleRequested = false;
    m_timeSliceExpired = false;
}

void ps2xIopEeWork8121(); // port 8121 (ps2_runtime.cpp): what the IOP's own thread sent the game meanwhile
void EeScheduler::processPendingEvents()
{
    assertExecutor();
    ps2xIopEeWork8121();
    processDueDeadlines();
    const uint32_t timerInterrupts = m_pendingEeTimerInterrupts;
    m_pendingEeTimerInterrupts = 0u;
    for (uint32_t timer = 0u; timer < 4u; ++timer)
    {
        if ((timerInterrupts & (1u << timer)) != 0u)
        {
            dispatchIrq(false, 9u + timer);
        }
    }
    std::deque<EeEvent> pending;
    {
        std::lock_guard lock(m_eventMutex);
        pending.swap(m_events);
    }
    for (const EeEvent &event : pending)
    {
        processEvent(event);
    }

    {
        std::lock_guard lock(m_eventMutex);
        const uint64_t nextEventCycle = m_nextDeadlineCycle.load(std::memory_order_acquire);
        const bool cycleEventDue = nextEventCycle != 0u && m_eeCycle >= nextEventCycle;
        const bool pendingWork = !m_events.empty() || cycleEventDue || m_stopRequested.load(std::memory_order_acquire);
        m_checkpointPending.store(pendingWork, std::memory_order_release);
    }
    applyPendingPreemption();
}

void EeScheduler::processDueDeadlines()
{
    for (;;)
    {
        std::vector<ScheduledEvent> due;
        std::chrono::steady_clock::time_point pacingDeadline{};
        {
            std::unique_lock lock(m_eventMutex);
            const auto now = kernelNow();
            for (const ScheduledEvent &item : m_deadlines)
            {
                if ((item.deadlineCycle <= m_eeCycle ||
                     (on8119() && isVblank8119(item.event.type) && item.hostDeadline + late8127() <= now)) && // port 8119 (8127: a frame late)
                    (pacingDeadline == std::chrono::steady_clock::time_point{} ||
                     item.hostDeadline < pacingDeadline))
                {
                    pacingDeadline = item.hostDeadline;
                }
            }

            if (pacingDeadline == std::chrono::steady_clock::time_point{})
            {
                updateNextDeadline();
                return;
            }

            const bool fastForward = g_ps2xFastForward.load(std::memory_order_relaxed);
            if (!fastForward && now < pacingDeadline)
            {
                const auto idleStart = kernelNow();
    const int idlePrevious = g_ps2xActivity.exchange(6, std::memory_order_relaxed);
                Ps2xCpuScope9980 cpu9980(PS2X_9980_G_PACING); // port 9980
                m_eventCv.wait_until(lock, steadyFor8153(pacingDeadline), [this]() // (port 8153)
                                     { return !m_events.empty() ||
                                              m_stopRequested.load(std::memory_order_acquire); });
                g_ps2xStatIdleNs.fetch_add(static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(kernelNow() - idleStart).count()), std::memory_order_relaxed);
                g_ps2xActivity.store(idlePrevious, std::memory_order_relaxed);
                if (!m_events.empty() || m_stopRequested.load(std::memory_order_acquire))
                {
                    updateNextDeadline();
                    return;
                }
            }

            const auto pacedNow = kernelNow();
            auto firstFuture = std::partition(m_deadlines.begin(), m_deadlines.end(),
                                              [this, pacedNow, fastForward](const ScheduledEvent &item)
                                              { return (item.deadlineCycle <= m_eeCycle ||
                                                        (on8119() && isVblank8119(item.event.type) && item.hostDeadline + late8127() <= pacedNow)) && // port 8119 (8127)
                                                       (fastForward || item.hostDeadline <= pacedNow); });
            due.insert(due.end(),
                       std::make_move_iterator(m_deadlines.begin()),
                       std::make_move_iterator(firstFuture));
            m_deadlines.erase(m_deadlines.begin(), firstFuture);
            updateNextDeadline();
        }

        // port 8119: a vblank that came by real time before the EE count got there brings the count up to it
        // (2 periods at most, like 0180), so everything timed in EE cycles sees the same time passed
        if (on8119())
        {
            uint64_t upTo = 0u;
            for (const ScheduledEvent &item : due)
            {
                if (item.event.type == EeEventType::VBlankStart)
                {
                    if (item.deadlineCycle > m_eeCycle)
                    {
                        ++g_vbByTime8119;
                        upTo = std::max(upTo, item.deadlineCycle);
                    }
                    else
                        ++g_vbByCount8119;
                }
            }
            if (upTo > m_eeCycle)
            {
                const uint64_t gap = std::min<uint64_t>(upTo - m_eeCycle, kVBlankPeriodCycles * 2u);
                g_vbCaught8119 += gap;
                accountCycles(static_cast<uint32_t>(gap));
            }
            static auto s_from8119 = std::chrono::steady_clock::now();
            const auto now8119 = std::chrono::steady_clock::now();
            if (now8119 - s_from8119 >= std::chrono::seconds(30))
            {
                std::fprintf(stderr, "[ee] port 8119: last 30 s: %llu vsyncs on time by the PC clock (EE count behind, "
                                     "%llu ms of cycles caught up), %llu when the EE count got there first\n",
                             static_cast<unsigned long long>(g_vbByTime8119),
                             static_cast<unsigned long long>(g_vbCaught8119 / (kEeClockHz / 1000u)),
                             static_cast<unsigned long long>(g_vbByCount8119));
                g_vbByTime8119 = g_vbByCount8119 = g_vbCaught8119 = 0u;
                s_from8119 = now8119;
            }
        }

        std::sort(due.begin(), due.end(), [](const ScheduledEvent &left, const ScheduledEvent &right)
                  {
                      if (left.deadlineCycle != right.deadlineCycle)
                      {
                          return left.deadlineCycle < right.deadlineCycle;
                      }
                      if (left.event.type != right.event.type)
                      {
                          return left.event.type < right.event.type;
                      }
                      if (left.event.id != right.event.id)
                      {
                          return left.event.id < right.event.id;
                      }
                      return left.sequence < right.sequence; });

        if (due.empty())
        {
            return;
        }

        for (ScheduledEvent &scheduled : due)
        {
            if (scheduled.event.type == EeEventType::VBlankStart)
            {
                // port 12800: THE IN-GAME DEBUGGER's pause (debug\sho_debug.dll, F1): while it holds the game, this vsync
                // waits here (the game thread, between two of its frames: every game thread stops, the window goes
                // on showing the last picture); a step lets one vsync through. The hang watchdog sees the game as
                // idle meanwhile; after the wait the next vsync is timed from now (0107 below), so nothing races
                if (ps2xDebugTools() && ps2xDbgVblankWait12800())
                {
                    const int idle12800 = g_ps2xActivity.exchange(6, std::memory_order_relaxed);
                    while (ps2xDbgVblankWait12800() && !m_stopRequested.load(std::memory_order_acquire))
                        std::this_thread::sleep_for(std::chrono::milliseconds(2));
                    g_ps2xActivity.store(idle12800, std::memory_order_relaxed);
                }
                // fast-forwarding: the next vsync is a period from now, not from the last one's (real-time)
                // deadline, so letting go doesn't stall until the host clock catches up
                auto hostBase = g_ps2xFastForward.load(std::memory_order_relaxed)
                                    ? kernelNow()
                                    : scheduled.hostDeadline;
                // sho patch 0107: frame pacing. When the game falls behind (a heavy scene, the enhanced flashlight)
                // the next vsyncs' real-time deadlines were already past, so they all came at once to catch up:
                // after every slow stretch the game ran at up to 3x speed (`[perf] 200 vsyncs/s (330% speed)`) until
                // the lost time was made up -- "everything speeds up when the flashlight is turned off". More than
                // 3 vsyncs behind, the clock starts over from now instead: a slow stretch is just slow.
                {
                    const auto nowPaced = kernelNow();
                    if (nowPaced - hostBase > kVBlankPeriod * 3)
                        hostBase = nowPaced;
                }
                // port 12800: the debugger's game speed (1 = as always): the next vsyncs' real-time deadlines a period
                // x (1 / speed) apart
                const double scale12800 = ps2xDebugTools() ? ps2xDbgPeriodScale12800() : 1.0;
                using HostDur12800 = std::chrono::steady_clock::duration;
                const HostDur12800 period12800 = std::chrono::duration_cast<HostDur12800>(kVBlankPeriod * scale12800);
                const HostDur12800 vbDur12800 = std::chrono::duration_cast<HostDur12800>(kVBlankDuration * scale12800);
                scheduleEvent(scheduled.deadlineCycle + kVBlankDurationCycles,
                              hostBase + vbDur12800,
                              EeEvent{EeEventType::VBlankEnd, 0, m_vsyncTick + 1u});
                scheduleEvent(scheduled.deadlineCycle + kVBlankPeriodCycles,
                              hostBase + period12800,
                              EeEvent{EeEventType::VBlankStart, 0, 0});
            }
            processEvent(scheduled.event);
        }
    }
}

// sho patch 0095: RenderWare's DMA queue stuck. RW (0x22D460, the DMAC handler for VIF1 / GIF, also called
// directly to start) counts the channels in flight in D_006B3EF8 (a byte); each completion interrupt takes one off,
// and at 0 the next packet in the queue (D_006B3F00 head .. D_006B3F04 tail) is started. RW's wait loop
// (0x22E258) spins until the queue is empty and nothing is in flight. If a completion is lost, the count never gets
// back to 0: the game thread spins there forever (the screen stops, sound goes on; seen with the CPU renderer).
// Here: when the count / queue haven't moved for 2 seconds with no interrupt waiting to run, the state is logged and
// the queue restarted -- the count set to 1 and one VIF1 completion sent, so the handler takes it to 0 and starts the
// next packet as usual. PS2X_RW_DMA_WATCHDOG=0 turns it off.
void EeScheduler::rwDmaWatchdog()
{
    static const bool s_on = []
    {
        const char *e = std::getenv("PS2X_RW_DMA_WATCHDOG");
        return !(e && e[0] == '0');
    }();
    if (!s_on || !m_rdram)
        return;
    auto rd = [&](uint32_t a)
    {
        uint32_t v = 0;
        std::memcpy(&v, m_rdram + (ps2xRamOff9711(a)), 4);
        return v;
    };
    const uint32_t count = m_rdram[0x6B3EF8u], head = rd(0x6B3F00u), tail = rd(0x6B3F04u), started = m_rdram[0x6B415Cu];
    static uint32_t s_last[3] = {0, 0, 0};
    static uint64_t s_since = 0;
    static int s_reports = 0;
    const bool busy = count != 0u || head != tail;
    if (!busy || count != s_last[0] || head != s_last[1] || tail != s_last[2] || !m_pendingInvocations.empty())
    {
        s_last[0] = count;
        s_last[1] = head;
        s_last[2] = tail;
        s_since = m_vsyncTick;
        return;
    }
    if (m_vsyncTick - s_since < 120u || (count == 0u && !started))
        return;
    s_since = m_vsyncTick;
    if (s_reports < 8)
    {
        ++s_reports;
        std::ostringstream o;
        o << "[rw-dma] RenderWare's DMA queue hasn't moved for 2 s: in flight " << count << ", queue 0x" << std::hex
          << head << "..0x" << tail << ", started " << started << ", D_006B3470 0x" << rd(0x6B3470u)
          << "; entry:";
        for (uint32_t i = 0; i < 4u; ++i)
            o << ' ' << rd(head + i * 4u);
        o << "; restarting it (a lost DMA completion)" << std::dec;
        std::cerr << o.str() << std::endl;
    }
    m_rdram[0x6B3EF8u] = 1u;
    dispatchIrq(true, 1u);
}

void EeScheduler::processEvent(const EeEvent &event)
{
    switch (event.type)
    {
    case EeEventType::Stop:
        requestStop();
        break;
    case EeEventType::VBlankStart:
        ++m_vsyncTick;
        PS2X_FRAME_NAMED("PS2 vsync"); // port 6629: the game's own frames, beside the window's (Tracy)
        ps2xCpu9980GameFrame();          // port 9980: game frames counted, Tracy plots, the [cpu] line
        ps2xProf12900GameFrame();        // port 12900: starts the sampling profiler; marks frames for hitches
        ps2xMemMap12903GameFrame();      // port 12903: starts the RAM-by-owner line (Linux)
        // port 4888: one frame of game time as the real PS2 measured it (SH0TEST 11-27: 2,460,054 BUSCLK at 147.456 MHz
        // = 16,683,474 ns, 262/263 lines), not the PC's 16,667 us pacing; PS2X_4888_OFF=1: the pacing as before
        static const bool s_ps2Frame4888 = []
        {
            const char *e = std::getenv("PS2X_4888_OFF");
            return !(e && e[0] == '1');
        }();
        ps2x::clock::vsync(s_ps2Frame4888 ? 16683474ull
                                          : static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(kVBlankPeriod).count())); // port 4840
        m_runtime.memory().gs().vsyncTick.store(m_vsyncTick, std::memory_order_release);
        if ((m_vsyncTick & 1u) != 0u)
        {
            m_runtime.memory().gs().csr.fetch_or(0x2000ull, std::memory_order_acq_rel);
        }
        else
        {
            m_runtime.memory().gs().csr.fetch_and(~0x2000ull, std::memory_order_acq_rel);
        }
        writeGuestU32(m_vsyncFlagAddress, 1u);
        if (m_vsyncTickAddress != 0u)
        {
            const uint32_t physical = m_vsyncTickAddress & 0x1FFFFFFFu;
            if (m_rdram && physical <= g_ps2xRamBytes9711 - sizeof(uint64_t))
            {
                std::memcpy(m_rdram + physical, &m_vsyncTick, sizeof(m_vsyncTick));
            }
        }
        m_vsyncFlagAddress = 0u;
        m_vsyncTickAddress = 0u;
        completeVSync(m_vsyncTick);
        if (m_gsVSyncCallback != 0u && m_runtime.hasFunction(m_gsVSyncCallback))
        {
            GuestInvocation invocation{};
            invocation.kind = GuestInvocationKind::GsCallback;
            invocation.context.pc = m_gsVSyncCallback;
            SET_GPR_U32(&invocation.context, 4, static_cast<uint32_t>(m_vsyncTick));
            SET_GPR_U32(&invocation.context, 28, m_gsVSyncCallbackGp);
            SET_GPR_U32(&invocation.context, 29, m_gsVSyncCallbackSp);
            SET_GPR_U32(&invocation.context, 31, 0u);
            queueInvocation(std::move(invocation));
        }
        rwDmaWatchdog(); // sho patch 0095
        dispatchIrq(false, 2u);
        break;
    case EeEventType::ExternalWake:
        completeExternalWait(event.id, event.value, KE_OK);
        break;
    case EeEventType::VBlankEnd:
        dispatchIrq(false, 3u);
        break;
    case EeEventType::Dmac:
        break;
    case EeEventType::Alarm:
    {
        auto it = m_alarms.find(static_cast<int>(event.id));
        if (it == m_alarms.end())
        {
            break;
        }
        const EeAlarm alarm = it->second;
        m_alarms.erase(it);
        GuestInvocation invocation{};
        invocation.kind = GuestInvocationKind::Alarm;
        invocation.context.pc = alarm.handler;
        SET_GPR_U32(&invocation.context, 4, static_cast<uint32_t>(alarm.id));
        SET_GPR_U32(&invocation.context, 5, static_cast<uint32_t>(alarm.ticks));
        SET_GPR_U32(&invocation.context, 6, alarm.argument);
        SET_GPR_U32(&invocation.context, 28, alarm.gp);
        SET_GPR_U32(&invocation.context, 29, 0u);
        SET_GPR_U32(&invocation.context, 31, 0u);
        queueInvocation(std::move(invocation));
        break;
    }
    }
}

void EeScheduler::finishEventWaiters(EeEventFlag &flag, bool interruptSafe)
{
    for (auto it = flag.waiters.begin(); it != flag.waiters.end();)
    {
        GuestThread *waiter = thread(*it);
        assert(waiter != nullptr);
        const EeEventFlagWait wait = std::get<EeEventFlagWait>(waiter->wait.payload);
        if (!eventCondition(flag.bits, wait.bits, wait.mode))
        {
            ++it;
            continue;
        }
        const uint32_t observed = flag.bits;
        writeGuestU32(wait.resultAddress, observed);
        if ((wait.mode & WEF_CLEAR_ALL) != 0u)
        {
            flag.bits = 0;
        }
        else if ((wait.mode & WEF_CLEAR) != 0u)
        {
            flag.bits &= ~wait.bits;
        }
        it = flag.waiters.erase(it);
        makeReady(*waiter, KE_OK, interruptSafe);
    }
}

bool EeScheduler::eventCondition(uint32_t current, uint32_t requested, uint32_t mode)
{
    return (mode & WEF_OR) != 0u ? (current & requested) != 0u
                                 : (current & requested) == requested;
}

int EeScheduler::waitObjectId(const EeWaitState &wait)
{
    switch (wait.reason)
    {
    case EeWaitReason::Semaphore:
        return std::get<EeSemaphoreWait>(wait.payload).id;
    case EeWaitReason::EventFlag:
        return std::get<EeEventFlagWait>(wait.payload).id;
    default:
        return 0;
    }
}

void EeScheduler::writeGuestU32(uint32_t address, uint32_t value)
{
    if (address == 0u)
    {
        return;
    }
    const uint32_t physical = address & 0x1FFFFFFFu;
    if (!m_rdram || physical > g_ps2xRamBytes9711 - sizeof(value))
    {
        return;
    }
    std::memcpy(m_rdram + physical, &value, sizeof(value));
}

void EeScheduler::waitForEvent()
{
    std::unique_lock lock(m_eventMutex);
    if (!m_events.empty() || m_stopRequested.load(std::memory_order_acquire))
    {
        return;
    }
    const uint64_t timerCycles = m_runtime.memory().cyclesUntilNextEeTimerInterrupt();
    const bool hasTimerDeadline = timerCycles != std::numeric_limits<uint64_t>::max();
    if (m_deadlines.empty() && !hasTimerDeadline)
    {
        const int idlePrevious = g_ps2xActivity.exchange(6, std::memory_order_relaxed);
        {
            Ps2xCpuScope9980 cpu9980(PS2X_9980_G_PACING); // port 9980
            m_eventCv.wait(lock, [this]()
                           { return !m_events.empty() || m_stopRequested.load(std::memory_order_acquire); });
        }
        g_ps2xActivity.store(idlePrevious, std::memory_order_relaxed);
        return;
    }

    uint64_t deadlineCycle = 0u;
    auto hostDeadline = std::chrono::steady_clock::time_point::max();
    if (!m_deadlines.empty())
    {
        const auto next = std::min_element(m_deadlines.begin(), m_deadlines.end(),
                                           [](const ScheduledEvent &left, const ScheduledEvent &right)
                                           {
                                               if (left.deadlineCycle != right.deadlineCycle)
                                               {
                                                   return left.deadlineCycle < right.deadlineCycle;
                                               }
                                               return left.sequence < right.sequence;
                                           });
        deadlineCycle = next->deadlineCycle;
        hostDeadline = next->hostDeadline;
    }
    if (hasTimerDeadline)
    {
        auto timerHostDeadline = kernelNow() + eeCyclesToHostDuration(timerCycles);
        if (ps2x::clock::drivesTimers())
        {
            // port 4840: the timer gets there when the game's clock does: within this frame at the host time it
            // reaches it, else only after the next vsync (the vsync deadline wakes this up)
            const uint64_t cycles = std::min<uint64_t>(timerCycles, kEeClockHz * 60u);
            const uint64_t target = ps2x::clock::gameNs() + cycles / kEeClockHz * 1000000000ull +
                                    (cycles % kEeClockHz) * 1000000000ull / kEeClockHz;
            const uint64_t host = ps2x::clock::hostNsWhenGameReaches(target);
            if (host == std::numeric_limits<uint64_t>::max())
                timerHostDeadline = std::chrono::steady_clock::time_point::max();
            else
            {
                const uint64_t hostNow = ps2x::clock::hostNs();
                timerHostDeadline = kernelNow() +
                                    std::chrono::nanoseconds(host > hostNow ? host - hostNow : 0u);
            }
        }
        if (timerHostDeadline < hostDeadline)
        {
            deadlineCycle = m_eeCycle + timerCycles;
            hostDeadline = timerHostDeadline;
        }
    }

    // port 8119: idle until the nearest vblank's real time too, even when another event has a smaller EE count
    if (on8119())
    {
        const int64_t vb = g_vbHost8119.load(std::memory_order_acquire);
        if (vb != std::numeric_limits<int64_t>::max() && vb < hostDeadline.time_since_epoch().count())
        {
            hostDeadline = std::chrono::steady_clock::time_point(std::chrono::steady_clock::duration(vb));
            deadlineCycle = std::max(deadlineCycle, g_vbCycle8119);
        }
    }
    if (g_ps2xFastForward.load(std::memory_order_relaxed))
    {
        hostDeadline = kernelNow();   // fast-forward: idle time passes at once
    }
    const auto idleStart = kernelNow();
    const int idlePrevious = g_ps2xActivity.exchange(6, std::memory_order_relaxed);
    Ps2xSpan9980 cpu9980;                     // port 9980
    ps2xCpu9980Begin(&cpu9980, PS2X_9980_G_PACING);
    const bool signaled = m_eventCv.wait_until(lock, steadyFor8153(hostDeadline), [this]() // (port 8153)
                                               { return !m_events.empty() ||
                                                        m_stopRequested.load(std::memory_order_acquire); });
    ps2xCpu9980End(&cpu9980);
    g_ps2xStatIdleNs.fetch_add(static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(kernelNow() - idleStart).count()), std::memory_order_relaxed);
    g_ps2xActivity.store(idlePrevious, std::memory_order_relaxed);
    if (!signaled)
    {
        const uint64_t elapsed = deadlineCycle > m_eeCycle ? deadlineCycle - m_eeCycle : 0u;
        lock.unlock();
        uint64_t remaining = elapsed;
        while (remaining > 0u)
        {
            const uint32_t step = static_cast<uint32_t>(std::min<uint64_t>(remaining, std::numeric_limits<uint32_t>::max()));
            accountCycles(step);
            remaining -= step;
        }
        m_checkpointPending.store(true, std::memory_order_release);
    }
}

void EeScheduler::scheduleEvent(uint64_t deadlineCycle,
                                std::chrono::steady_clock::time_point hostDeadline,
                                EeEvent event)
{
    {
        std::lock_guard lock(m_eventMutex);
        m_deadlines.push_back(ScheduledEvent{deadlineCycle, hostDeadline, event, ++m_eventSequence});
        updateNextDeadline();
    }
    m_eventCv.notify_one();
}

void EeScheduler::updateNextDeadline()
{
    if (on8119()) // port 8119: nearest vblank's real time, for the safe-point check
    {
        int64_t host = std::numeric_limits<int64_t>::max();
        for (const ScheduledEvent &item : m_deadlines)
        {
            if (isVblank8119(item.event.type) && item.hostDeadline.time_since_epoch().count() < host)
            {
                host = item.hostDeadline.time_since_epoch().count();
                g_vbCycle8119 = item.deadlineCycle;
            }
        }
        g_vbHost8119.store(host, std::memory_order_release);
    }
    if (m_deadlines.empty())
    {
        m_nextDeadlineCycle.store(0u, std::memory_order_release);
        return;
    }
    const auto it = std::min_element(m_deadlines.begin(), m_deadlines.end(),
                                     [](const ScheduledEvent &left, const ScheduledEvent &right)
                                     {
                                         if (left.deadlineCycle != right.deadlineCycle)
                                         {
                                             return left.deadlineCycle < right.deadlineCycle;
                                         }
                                         return left.sequence < right.sequence;
                                     });
    m_nextDeadlineCycle.store(it->deadlineCycle, std::memory_order_release);
}

bool EeScheduler::hasReadyAtOrAbovePriority(int priority) const
{
    const int last = std::clamp(priority, 0, kPriorityCount - 1);
    for (int p = 0; p <= last; ++p)
    {
        for (const int id : m_readyQueues[static_cast<size_t>(p)])
        {
            if (!isOuterParked(id)) // 0003: a thread waiting in place further out can't be switched to
            {
                return true;
            }
        }
    }
    return false;
}

void EeScheduler::renewTimeSlice()
{
    m_sliceEndCycle = m_eeCycle + kDefaultTimeSliceCycles;
    m_timeSliceExpired = false;
}

void EeScheduler::copyMainContextToRuntime()
{
    const GuestThread *main = thread(kMainThreadId);
    if (main)
    {
        m_runtime.m_cpuContext = main->context;
    }
}

void EeScheduler::publishDebugContext(const R5900Context &context)
{
    m_runtime.m_debugPc.store(context.pc, std::memory_order_relaxed);
    m_runtime.m_debugRa.store(getRegU32(&context, 31), std::memory_order_relaxed);
    m_runtime.m_debugSp.store(getRegU32(&context, 29), std::memory_order_relaxed);
    m_runtime.m_debugGp.store(getRegU32(&context, 28), std::memory_order_relaxed);
}

void EeScheduler::publishIdleDebugContext()
{
    // Temporary IRQ/RPC/alarm invocations deliberately return to PC=0. Once
    // the scheduler is idle, show a real EE thread context instead of leaving
    // the debugger pinned to that completed dispatcher frame.
    const GuestThread *selected = thread(kMainThreadId);
    if (!selected)
    {
        for (const auto &[id, candidate] : m_threads)
        {
            if (id > 0 && candidate.status != EeThreadStatus::Dormant)
            {
                selected = &candidate;
                break;
            }
        }
    }

    if (selected)
    {
        publishDebugContext(selected->activeContext());
    }
}
