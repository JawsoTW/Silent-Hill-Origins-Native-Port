// Based on Blackline Interactive implementation
#include "runtime/ps2_memory.h"
#include "runtime/gs/gs_frontend.h"
#include <memory>
#include <algorithm>
#include <cfenv>
#include "runtime/ps2x_rounding_4700.h" // port 4700
#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <thread>
#include <unordered_map>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <iostream>
#include <mutex>
#include <vector>
#include "ps2x/iop/iop_audio.h"
#include "ps2x_debug_tools.h" // port 6401: F9 captures need the debug tools
bool ps2xGsFrontOff5527(); // port 5527 (ps2_runtime.cpp)
extern std::atomic<uint64_t> g_ps2xAudioSlowed4805, g_ps2xAudioCut4805; // ps2_runtime.cpp (port 4805)

// ---- frame capture (sho patch 0015) ------------------------------------------------------------------------
// F9 in the game window (or PS2X_CAPTURE_AT=<vsync tick>) records the next few frames of graphics input to
// sho_capture_NN.bin in the working folder: VU0/VU1 memory and registers, the VIF1 and GS state at the start,
// then every VIF1 chunk, VU1 program start and GS packet in order, so a frame can be replayed and checked
// offline. Record = u32 type, u32 size, payload.
std::atomic<int> g_ps2xCaptureState{0}; // 0 idle, 1 requested, 2 recording
// sho patch 0187: the number the capture being started will get, for the window loop to save librw's picture, its
// state and the window beside it (sho_capture_NN_librw.png / _librw.txt / _window.png); 0 once they're taken
std::atomic<int> g_ps2xCaptureLibrwShot{0};
std::function<void()> g_ps2xCaptureSnapshot;
namespace
{
    std::mutex s_captureMutex;
    std::vector<uint8_t> s_captureBuffer;
    uint64_t s_captureEndTick = 0u;
    int s_captureCount = 0;
}

void ps2xCaptureRecord(uint32_t type, const void *a, uint32_t na, const void *b = nullptr, uint32_t nb = 0u)
{
    if (g_ps2xCaptureState.load(std::memory_order_relaxed) != 2)
        return;
    std::lock_guard<std::mutex> lock(s_captureMutex);
    const uint32_t header[2] = {type, na + nb};
    const uint8_t *h = reinterpret_cast<const uint8_t *>(header);
    s_captureBuffer.insert(s_captureBuffer.end(), h, h + sizeof(header));
    if (a && na)
        s_captureBuffer.insert(s_captureBuffer.end(), static_cast<const uint8_t *>(a), static_cast<const uint8_t *>(a) + na);
    if (b && nb)
        s_captureBuffer.insert(s_captureBuffer.end(), static_cast<const uint8_t *>(b), static_cast<const uint8_t *>(b) + nb);
}

// ---- where the time goes (sho patch 0021): printed every 120 vsyncs as [perf]
std::atomic<uint64_t> g_ps2xStatVu1Ns{0};   // VU1 programs (with the GS work their XGKICKs cause)
std::atomic<uint64_t> g_ps2xStatGsNs{0};    // GS packets from PATH2/PATH3 (decoding + queueing/drawing)
std::atomic<uint64_t> g_ps2xStatGsWaitNs{0}; // waiting for the GS drawing threads to finish
std::atomic<uint64_t> g_ps2xStatIdleNs{0};  // the EE waiting for the host clock (vsync pacing, idle)
thread_local bool t_ps2xInVu1 = false;
std::atomic<uint64_t> g_ps2xStatIopNs{0};   // the IOP (emulated: sound driver, disc, pads, memory card)
std::atomic<uint64_t> g_ps2xStatMpegNs{0};  // movie decoding

// ---- graphics thread (sho patch 0023) --------------------------------------------------------------------
// VIF1 (VU1 programs) and GIF (PATH3) DMA work, and writes to the GS registers, run on their own thread so the
// game's code and the graphics work overlap instead of taking turns. The game (EE) thread copies each
// transfer's data when the DMA is started and queues it; the graphics thread runs the queue in order. The EE
// only waits for the queue to empty (ps2xGfxSync) when it looks at something the graphics side owns: VU1
// memory, the GIF registers, VIF1 register writes, GS register reads, the sceGs* library functions, and once
// per vsync it waits for whatever was queued before the previous vsync (so the graphics side is never more
// than about a frame behind). PS2X_GFX_THREAD=0 (recomp.bat --nogfxthread) runs everything on the EE thread
// as before.
extern std::atomic<int> g_ps2xActivity;
void ps2xCdStreamPerfReport(); // Kernel/Stubs/CD.cpp
bool ps2xGfxThreadEnabled();
std::atomic<uint64_t> g_ps2xStatGfxBusyNs{0};  // graphics thread working
std::atomic<uint64_t> g_ps2xStatGfxWaitNs{0};  // EE thread waiting for the graphics thread
std::array<std::atomic<uint32_t>, 10> g_ps2xStatGfxWaits{}; // how many waits, by reason
std::atomic<bool> g_ps2xGfxBusy{false};
thread_local bool t_ps2xGfxThread = false; // the graphics thread or the GS thread
// GS thread (sho patch 0027): the GS's packet decoding and drawing, fed in order by the graphics thread
std::atomic<uint64_t> g_ps2xStatGsBusyNs{0};      // GS thread working
std::atomic<uint64_t> g_ps2xStatGsQueueWaitNs{0}; // graphics thread waiting for the GS thread (its queue full)
std::atomic<bool> g_ps2xGsBusy{false};
thread_local bool t_ps2xGsThread = false;
std::function<uint32_t()> g_ps2xEeFbrst; // the EE's VU0 FBRST (VU1 D/T bit enables), read when a job is queued
// sho patch 0110: where the game waits for the graphics side. g_ps2xEeWhere gives the EE's return address (the
// game function that made the access is its caller's); t_ps2xSyncAddr the register the access was to.
std::function<uint32_t()> g_ps2xEeWhere;
thread_local uint32_t t_ps2xSyncAddr = 0u;
// sho patch 0129: for the GS-trick inventory (gs_tricks.inc), the game's call chain at each graphics DMA kick
// (return addresses from the EE stack, g_ps2xEeStack: ps2_runtime.cpp) goes with the job to the graphics and GS
// threads, as t_ps2xGsIssuer while it runs. Only while the inventory is on.
extern std::atomic<bool> g_ps2xGsTricks;
extern thread_local std::array<uint32_t, 6> t_ps2xGsIssuer;
std::function<void(uint32_t *out, int n)> g_ps2xEeStack;
static std::array<uint32_t, 6> ps2xCurrentGsIssuer()
{
    if (t_ps2xGfxThread)
        return t_ps2xGsIssuer; // posted from the graphics thread to the GS thread: its own job's
    std::array<uint32_t, 6> who{};
    if (g_ps2xEeStack)
        g_ps2xEeStack(who.data(), static_cast<int>(who.size()));
    return who;
}
namespace
{
    struct WaitSpot
    {
        uint32_t reason = 0, addr = 0, ra = 0, count = 0;
        uint64_t ns = 0;
    };
    std::mutex s_waitSpotMutex;
    std::array<WaitSpot, 16> s_waitSpots{};
    void noteWaitSpot(int reason, uint64_t ns)
    {
        const uint32_t ra = g_ps2xEeWhere ? g_ps2xEeWhere() : 0u;
        const uint32_t addr = t_ps2xSyncAddr;
        std::lock_guard<std::mutex> lock(s_waitSpotMutex);
        WaitSpot *slot = nullptr;
        for (WaitSpot &w : s_waitSpots)
            if (w.count && w.reason == static_cast<uint32_t>(reason) && w.addr == addr && w.ra == ra)
            {
                slot = &w;
                break;
            }
        if (!slot)
            for (WaitSpot &w : s_waitSpots)
                if (!w.count)
                {
                    slot = &w;
                    slot->reason = static_cast<uint32_t>(reason);
                    slot->addr = addr;
                    slot->ra = ra;
                    break;
                }
        if (!slot)
            return;
        ++slot->count;
        slot->ns += ns;
    }
}
namespace
{
    thread_local uint32_t t_gfxJobFbrst = 0u;

    bool envOn(const char *name)
    {
        const char *env = std::getenv(name);
        return !(env && env[0] == '0');
    }

    void ps2xGfxLateWait(); // sho patch 0180 (below)

    class GfxThread
    {
    public:
        static GfxThread &get()
        {
            static GfxThread *s = new GfxThread(false); // never destroyed: the thread may still be waiting on it at exit
            return *s;
        }
        static GfxThread &gs()
        {
            static GfxThread *s = new GfxThread(true);
            return *s;
        }

        explicit GfxThread(bool isGs)
            : m_isGs(isGs),
              enabled(envOn("PS2X_GFX_THREAD") && (!isGs || envOn("PS2X_GS_THREAD")))
        {
        }
        const bool m_isGs;
        const bool enabled;

        void post(std::function<void()> job, size_t bytes)
        {
            if (!t_ps2xGfxThread)
                ps2xGfxLateWait(); // sho patch 0180: the vsync's wait, at the game's next graphics work
            const uint32_t fbrst = (!m_isGs && g_ps2xEeFbrst) ? g_ps2xEeFbrst() : 0u;
            const std::array<uint32_t, 6> who = g_ps2xGsTricks.load(std::memory_order_relaxed) ? ps2xCurrentGsIssuer() : std::array<uint32_t, 6>{};
            std::unique_lock<std::mutex> lock(m_mutex);
            if (!m_started)
            {
                m_started = true;
                std::thread([this]() { loop(); }).detach();
            }
            if (m_posted - m_done >= kMaxJobs || m_queuedBytes >= kMaxBytes)
            {
                lock.unlock();
                waitUntil(m_postedFast.load(std::memory_order_relaxed) - kMaxJobs / 2u, 8);
                lock.lock();
            }
            m_queue.push_back(Job{std::move(job), bytes, fbrst, who});
            m_queuedBytes += bytes;
            ++m_posted;
            m_postedFast.store(m_posted, std::memory_order_relaxed);
            const bool wake = m_workerSleeping;
            lock.unlock();
            if (wake)
                m_workCv.notify_one();
        }

        uint64_t posted() const { return m_postedFast.load(std::memory_order_relaxed); }

        void waitUntil(uint64_t target, int reason)
        {
            if (m_doneFast.load(std::memory_order_acquire) >= target)
                return;
            const bool fromEe = !t_ps2xGfxThread; // the graphics thread waits on the GS thread when its queue is full
            const int previous = fromEe ? g_ps2xActivity.exchange(7, std::memory_order_relaxed) : 0;
            const auto start = std::chrono::steady_clock::now();
            {
                std::unique_lock<std::mutex> lock(m_mutex);
                ++m_waiters;
                m_doneCv.wait(lock, [&]() { return m_done >= target; });
                --m_waiters;
            }
            const uint64_t ns = static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - start).count());
            if (fromEe)
            {
                g_ps2xStatGfxWaitNs.fetch_add(ns, std::memory_order_relaxed);
                g_ps2xStatGfxWaits[static_cast<size_t>(reason)].fetch_add(1u, std::memory_order_relaxed);
                if (ns >= 1000000u) // sho patch 0110
                    noteWaitSpot(reason, ns);
                g_ps2xActivity.store(previous, std::memory_order_relaxed);
            }
            else
                g_ps2xStatGsQueueWaitNs.fetch_add(ns, std::memory_order_relaxed);
        }

    private:
        static constexpr uint64_t kMaxJobs = 16384u;
        static constexpr size_t kMaxBytes = 192u << 20;
        struct Job
        {
            std::function<void()> fn;
            size_t bytes;
            uint32_t fbrst;
            std::array<uint32_t, 6> who; // sho patch 0129
        };

        void loop()
        {
            t_ps2xGfxThread = true;
            t_ps2xGsThread = m_isGs;
            std::atomic<bool> &busyFlag = m_isGs ? g_ps2xGsBusy : g_ps2xGfxBusy;
            std::atomic<uint64_t> &busyNs = m_isGs ? g_ps2xStatGsBusyNs : g_ps2xStatGfxBusyNs;
            for (;;)
            {
                Job job;
                {
                    std::unique_lock<std::mutex> lock(m_mutex);
                    if (m_queue.empty())
                    {
                        busyFlag.store(false, std::memory_order_relaxed);
                        m_workerSleeping = true;
                        m_workCv.wait(lock, [&]() { return !m_queue.empty(); });
                        m_workerSleeping = false;
                        busyFlag.store(true, std::memory_order_relaxed);
                    }
                    job = std::move(m_queue.front());
                    m_queue.pop_front();
                }
                const auto start = std::chrono::steady_clock::now();
                t_gfxJobFbrst = job.fbrst;
                t_ps2xGsIssuer = job.who; // sho patch 0129
                try
                {
                    job.fn();
                }
                catch (const std::exception &e)
                {
                    static int s_logged = 0;
                    if (s_logged++ < 16)
                        std::fprintf(stderr, "[%s] job failed: %s\n", m_isGs ? "gs-thread" : "gfx-thread", e.what());
                }
                job.fn = nullptr;
                busyNs.fetch_add(static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - start).count()), std::memory_order_relaxed);
                bool notify = false;
                {
                    std::lock_guard<std::mutex> lock(m_mutex);
                    ++m_done;
                    m_queuedBytes -= job.bytes;
                    m_doneFast.store(m_done, std::memory_order_release);
                    notify = m_waiters != 0;
                }
                if (notify)
                    m_doneCv.notify_all();
            }
        }

        std::mutex m_mutex;
        std::condition_variable m_workCv;
        std::condition_variable m_doneCv;
        std::deque<Job> m_queue;
        uint64_t m_posted = 0u;
        uint64_t m_done = 0u;
        size_t m_queuedBytes = 0u;
        int m_waiters = 0;
        bool m_started = false;
        bool m_workerSleeping = false;
        std::atomic<uint64_t> m_postedFast{0};
        std::atomic<uint64_t> m_doneFast{0};
    };
}

bool ps2xGfxThreadEnabled()
{
    return GfxThread::get().enabled;
}

bool ps2xOnGfxThread()
{
    return t_ps2xGfxThread;
}

uint32_t ps2xGfxJobFbrst()
{
    return t_gfxJobFbrst;
}

// Run job on the graphics thread after everything queued before it (or right here when the graphics thread
// is off, or when this already is the graphics thread).
void ps2xGfxPost(std::function<void()> job, size_t bytes)
{
    GfxThread &g = GfxThread::get();
    if (!g.enabled || t_ps2xGfxThread)
    {
        if (!t_ps2xGfxThread && g_ps2xGsTricks.load(std::memory_order_relaxed))
            t_ps2xGsIssuer = ps2xCurrentGsIssuer(); // sho patch 0129: drawn right here, on the EE thread
        job();
        return;
    }
    g.post(std::move(job), bytes);
}

// Wait until the graphics thread has finished everything queued so far. reason: 0 VU1 memory, 1 GIF
// registers, 2 VIF1 register write, 3 GS register read, 4 sceGs*/runtime GS access, 5 GIF chain fast path,
// 6 vsync (frame from two vsyncs ago), 7 frame capture, 8 queue full.
void ps2xGfxSync(int reason)
{
    GfxThread &g = GfxThread::get();
    if (!g.enabled || t_ps2xGfxThread)
        return;
    g.waitUntil(g.posted(), reason);
    // sho patch 0110: VU1 memory (0), the GIF registers (1) and VIF1 register writes (2) are the graphics
    // thread's: what it handed the GS thread (drawing) doesn't change them, so the game doesn't wait for that too
    if (reason == 0 || reason == 1 || reason == 2)
        return;
    GfxThread &s = GfxThread::gs(); // and what the graphics thread handed the GS thread
    if (s.enabled)
        s.waitUntil(s.posted(), reason);
}

// sho patch 0180: frame drops instead of slow motion. At each vsync the game used to wait here, inside the vsync,
// until the graphics side had finished the frame from two vsyncs ago. With VU1 over a vsync's worth (13-17 ms in
// heavy rooms) that held every vsync back to the graphics thread's pace, so the game's clock -- its vsync count --
// ran at 80-90% and everything was in slow motion. Now the vsync goes through on time and the same wait is done at
// the game's next graphics work (its first DMA kick / packet after the vsync): the graphics side is held to the same
// two-frame lead, but vsyncs keep real time while the game waits, as on a PS2 when its frame runs long (the game sees
// two vsyncs go by and draws fewer frames). PS2X_GFX_LATE_WAIT=0: the wait inside the vsync, as before. A frame
// capture (F9) always waits in the vsync.
std::atomic<uint64_t> g_ps2xGfxWaitChargeNs{0u}; // read by EeScheduler::checkpointDue
namespace
{
    bool gfxLateWaitOn()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_GFX_LATE_WAIT");
            return !(e && e[0] == '0');
        }();
        return on;
    }
    // set at the vsync (EE thread); taken by the next post from a thread that isn't the graphics or GS thread
    std::atomic<bool> s_lateWaitPending{false};
    std::atomic<uint64_t> s_lateWaitG{0u}, s_lateWaitS{0u};

    void ps2xGfxLateWait()
    {
        if (!s_lateWaitPending.load(std::memory_order_relaxed) || !s_lateWaitPending.exchange(false, std::memory_order_acquire))
            return;
        GfxThread &g = GfxThread::get();
        GfxThread &s = GfxThread::gs();
        const auto start = std::chrono::steady_clock::now();
        g.waitUntil(s_lateWaitG.load(std::memory_order_relaxed), 6);
        if (s.enabled)
            s.waitUntil(s_lateWaitS.load(std::memory_order_relaxed), 6);
        // the time waited passes on the game's clock too (EeScheduler counts it as EE cycles at its next safe
        // point), as it does on a PS2 waiting for its VU1 / GS: the next vsync can come while the frame is drawn
        const auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - start).count();
        if (ns > 0)
            g_ps2xGfxWaitChargeNs.fetch_add(static_cast<uint64_t>(ns), std::memory_order_relaxed);
    }
}

static void ps2xGfxOnVSync(bool capturing)
{
    t_ps2xSyncAddr = 0u; // sho patch 0110 (the [perf] wait report)
    GfxThread &g = GfxThread::get();
    if (!g.enabled)
        return;
    static uint64_t s_mark = 0u, s_gsMark = 0u;
    GfxThread &s = GfxThread::gs();
    if (capturing)
    {
        s_lateWaitPending.store(false, std::memory_order_relaxed);
        g.waitUntil(g.posted(), 7);
        if (s.enabled)
            s.waitUntil(s.posted(), 7);
    }
    else if (gfxLateWaitOn()) // sho patch 0180
    {
        // (marks only grow: one not yet waited for is covered by the newer one)
        s_lateWaitG.store(s_mark, std::memory_order_relaxed);
        s_lateWaitS.store(s_gsMark, std::memory_order_relaxed);
        s_lateWaitPending.store(true, std::memory_order_release);
    }
    else
    {
        g.waitUntil(s_mark, 6);
        if (s.enabled)
            s.waitUntil(s_gsMark, 6);
    }
    s_mark = g.posted();
    s_gsMark = s.posted();
}

// GS thread (sho patch 0027): run job on the GS thread after everything handed to it before (here, when the GS
// thread is off, when this is the GS thread, or while a frame capture records: the capture file keeps the order
// the graphics thread sees).
void ps2xGsPost(std::function<void()> job, size_t bytes)
{
    GfxThread &s = GfxThread::gs();
    if (!s.enabled || t_ps2xGsThread)
    {
        job();
        return;
    }
    if (g_ps2xCaptureState.load(std::memory_order_relaxed) != 0)
    {
        s.waitUntil(s.posted(), 7);
        job();
        return;
    }
    s.post(std::move(job), bytes);
}

bool ps2xGsThreadEnabled()
{
    return GfxThread::gs().enabled;
}

// port 12420: a GIF packet's copy for the GS thread, kept and refilled. Each packet made a shared copy of its bytes and
// a job holding it (three memory requests a packet, among the steadiest PC memory askers in play). Now the copy lives in
// a job record taken from a list of spare ones (its byte list keeps its memory) and the GS thread puts it back when the
// packet is drawn; the posted job holds only the record's address (small enough to need no memory of its own). The same
// bytes drawn in the same order with the same rounding. PS2X_12420_OFF=1: a new copy each time, as before.
namespace
{
    struct GsPacket12420
    {
        GS *gs = nullptr;
        int rounding = 0;
        std::vector<uint8_t> bytes;
    };
    std::mutex g_spareMutex12420;
    std::vector<GsPacket12420 *> g_spare12420;
    bool on12420()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_12420_OFF");
            return !(e && e[0] == '1');
        }();
        return on;
    }
    GsPacket12420 *takePacket12420()
    {
        {
            std::lock_guard<std::mutex> lock(g_spareMutex12420);
            if (!g_spare12420.empty())
            {
                GsPacket12420 *p = g_spare12420.back();
                g_spare12420.pop_back();
                return p;
            }
        }
        return new GsPacket12420();
    }
    void givePacketBack12420(GsPacket12420 *p)
    {
        if (p->bytes.capacity() > (1u << 20)) // (a rare huge one isn't kept)
            std::vector<uint8_t>().swap(p->bytes);
        std::lock_guard<std::mutex> lock(g_spareMutex12420);
        if (g_spare12420.size() < 4096u)
            g_spare12420.push_back(p);
        else
            delete p;
    }
}

// A GIF packet for the GS (PATH1/2/3 out of the arbiter): copied and drawn on the GS thread.
void ps2xGsSubmitPacket(GS &gs, const uint8_t *data, uint32_t size)
{
    GfxThread &s = GfxThread::gs();
    if (!s.enabled || t_ps2xGsThread || g_ps2xCaptureState.load(std::memory_order_relaxed) != 0)
    {
        if (s.enabled && !t_ps2xGsThread)
            s.waitUntil(s.posted(), 7);
        gs.processGIFPacket(data, size);
        return;
    }
    // drawn with the rounding mode it would have had: PATH1 packets used to be drawn inside the VU1 run, with the
    // VU's round-toward-zero, and some of the GS's setup math depends on it
    const int rounding = ps2x4700::gsRounding(); // port 4700: the game thread's own mode is not the GS's
    if (on12420()) // port 12420: the copy in a kept job record
    {
        GsPacket12420 *pk = takePacket12420();
        pk->gs = &gs;
        pk->rounding = rounding;
        pk->bytes.assign(data, data + size);
        s.post([pk]()
               {
                   const int previous = std::fegetround();
                   if (pk->rounding != previous)
                       std::fesetround(pk->rounding);
                   pk->gs->processGIFPacket(pk->bytes.data(), static_cast<uint32_t>(pk->bytes.size()));
                   if (pk->rounding != previous)
                       std::fesetround(previous);
                   givePacketBack12420(pk); },
               size);
        return;
    }
    auto copy = std::make_shared<std::vector<uint8_t>>(data, data + size);
    s.post([&gs, copy, rounding]()
           {
               const int previous = std::fegetround();
               if (rounding != previous)
                   std::fesetround(rounding);
               gs.processGIFPacket(copy->data(), static_cast<uint32_t>(copy->size()));
               if (rounding != previous)
                   std::fesetround(previous); },
           size);
}

// Sampling profiler (PS2X_PROFILE=1, recomp.bat --profile): every millisecond, what the game (EE) thread is
// doing, and for game code, which instruction. Every 10 s the log gets [profile] lines.
std::atomic<int> g_ps2xActivity{0}; // 0 game code, 1 VU1, 2 GS, 3 GS wait, 4 IOP, 5 movie, 6 idle, 7 waiting for graphics thread
extern std::atomic<const uint32_t *> g_ps2xSamplePc; // &ctx->pc of the running guest thread (defined by base 0002 in ps2_runtime.cpp)
// sho patch 0128: names for the pcs (ps2x_names.cpp); 0129: through a pointer ps2_runtime.cpp sets, so this file
// still links without ps2x_names.cpp (tools/recomp/vu1bench)
std::string (*g_ps2xGuestNameTextFn)(uint32_t addr) = nullptr;
namespace
{
    void profilerThread()
    {
        static const char *names[] = {"game code", "VU1", "GS", "GS wait", "IOP", "movie", "idle", "waiting for graphics thread"};
        std::array<uint64_t, 8> act{};
        uint64_t gfxBusy = 0, gsBusySamples = 0;
        std::unordered_map<uint32_t, uint32_t> pcs;
        uint64_t samples = 0;
        auto last = std::chrono::steady_clock::now();
        for (;;)
        {
            std::this_thread::sleep_for(std::chrono::microseconds(1000));
            const int a = g_ps2xActivity.load(std::memory_order_relaxed);
            ++act[static_cast<size_t>(a < 0 || a > 7 ? 0 : a)];
            gfxBusy += g_ps2xGfxBusy.load(std::memory_order_relaxed) ? 1u : 0u;
            gsBusySamples += g_ps2xGsBusy.load(std::memory_order_relaxed) ? 1u : 0u;
            if (a == 0)
                if (const uint32_t *pc = g_ps2xSamplePc.load(std::memory_order_relaxed))
                    ++pcs[*pc & ~3u];
            ++samples;
            const auto now = std::chrono::steady_clock::now();
            if (now - last < std::chrono::seconds(10))
                continue;
            last = now;
            std::fprintf(stderr, "[profile] %llu samples:", static_cast<unsigned long long>(samples));
            for (size_t k = 0; k < act.size(); ++k)
                std::fprintf(stderr, " %s %.1f%%", names[k], 100.0 * static_cast<double>(act[k]) / static_cast<double>(samples));
            if (ps2xGfxThreadEnabled())
                std::fprintf(stderr, " | graphics thread busy %.1f%%, GS thread busy %.1f%%", 100.0 * static_cast<double>(gfxBusy) / static_cast<double>(samples),
                             100.0 * static_cast<double>(gsBusySamples) / static_cast<double>(samples));
            std::fprintf(stderr, "\n");
            std::vector<std::pair<uint32_t, uint32_t>> top(pcs.begin(), pcs.end());
            std::sort(top.begin(), top.end(), [](auto &x, auto &y) { return x.second > y.second; });
            std::fprintf(stderr, "[profile] game code pcs:");
            for (size_t k = 0; k < top.size() && k < 40; ++k)
                std::fprintf(stderr, " %x%s:%u", top[k].first, (g_ps2xGuestNameTextFn ? g_ps2xGuestNameTextFn(top[k].first) : std::string()).c_str(), top[k].second); // 0128: name
            std::fprintf(stderr, "\n");
            act.fill(0);
            gfxBusy = gsBusySamples = 0;
            pcs.clear();
            samples = 0;
        }
    }
}

extern std::atomic<uint64_t> g_ps2xStatVu1Compiled;
extern std::atomic<uint64_t> g_ps2xStatVu1Other;
extern std::atomic<uint64_t> g_ps2xStatVu1BlockPairs;

// sho patch 0130: the sweep runs (ps2x_sweep.cpp, set when PS2X_PAD_SCRIPT / PS2X_RUN_SECONDS is): the pad script
// every vsync, and each [perf] window's speed and VU1 time; pointers, so this file still links without it (vu1bench)
void (*g_ps2xSweepVSync)(uint64_t tick) = nullptr;
void (*g_ps2xSweepPerf)(double vsyncsPerSecond, double vu1Ms) = nullptr;
// sho patch 0261: FAST LOADING's check, every vsync (ps2_runtime.cpp sets it)
void (*g_ps2xFastLoadVSync)(uint64_t tick) = nullptr;

static void ps2xPerfOnVSync(uint64_t tick)
{
    static const bool s_profiler = []
    {
        const char *env = ps2xDebugEnv("PS2X_PROFILE");
        if (env && env[0] && env[0] != '0')
        {
            std::thread(profilerThread).detach();
            return true;
        }
        return false;
    }();
    (void)s_profiler;
    // port 6405: the [perf] line every 2 s is a diagnostic: only with the debug tools (debug\sho_debug.dll)
    if (!ps2xDebugTools())
        return;
    static std::chrono::steady_clock::time_point s_start = std::chrono::steady_clock::now();
    static uint64_t s_startTick = tick;
    if (tick - s_startTick < 120u)
        return;
    const auto now = std::chrono::steady_clock::now();
    const double wall = std::chrono::duration<double>(now - s_start).count();
    const double frames = static_cast<double>(tick - s_startTick);
    auto ms = [&](std::atomic<uint64_t> &a) { return static_cast<double>(a.exchange(0)) / 1e6 / frames; };
    const double vu1 = ms(g_ps2xStatVu1Ns), gs = ms(g_ps2xStatGsNs), wait = ms(g_ps2xStatGsWaitNs), idle = ms(g_ps2xStatIdleNs);
    const double iop = ms(g_ps2xStatIopNs), mpeg = ms(g_ps2xStatMpegNs);
    const double busy = ms(g_ps2xStatGfxBusyNs), gfxWait = ms(g_ps2xStatGfxWaitNs);
    const double per = wall * 1000.0 / frames;
    if (g_ps2xSweepPerf)
        g_ps2xSweepPerf(frames / wall, vu1); // sho patch 0130
    if (!ps2xGfxThreadEnabled())
        std::fprintf(stderr, "[perf] %.1f vsyncs/s (%.0f%% speed); per vsync: %.1f ms = VU1 %.1f + GS %.1f + GS waits %.1f + IOP %.1f + movie %.1f + idle %.1f + game code/other %.1f\n",
                     frames / wall, frames / wall / 59.94 * 100.0, per, vu1, gs, wait, iop, mpeg, idle, per - vu1 - gs - wait - iop - mpeg - idle);
    {
        const uint64_t comp = g_ps2xStatVu1Compiled.exchange(0), other = g_ps2xStatVu1Other.exchange(0);
        const uint64_t blocks = g_ps2xStatVu1BlockPairs.exchange(0);
        const double all = static_cast<double>(comp + other + blocks);
        if (all > 0.0)
            std::fprintf(stderr, "[perf] VU1: %.0fk instruction pairs per vsync, %.1f%% in compiled blocks, %.1f%% compiled pairs, %.1f%% the general way\n",
                         all / frames / 1000.0, 100.0 * static_cast<double>(blocks) / all, 100.0 * static_cast<double>(comp) / all,
                         100.0 * static_cast<double>(other) / all);
    }
    if (ps2xGfxThreadEnabled())
    {
        // VU1/GS time measured on the EE thread itself (sceGs* functions etc.) = total - graphics thread's share
        const double eeGfx = std::max(0.0, vu1 + gs - busy); // (GS waits happen inside GS time)
        const double gsBusy = ms(g_ps2xStatGsBusyNs), gsQueueWait = ms(g_ps2xStatGsQueueWaitNs);
        std::fprintf(stderr, "[perf] %.1f vsyncs/s (%.0f%% speed); per vsync: %.1f ms. Game thread: waiting for graphics %.1f + IOP %.1f + movie %.1f + idle %.1f + graphics work %.1f + game code/other %.1f. Graphics thread: busy %.1f (VU1 %.1f, waiting for GS thread %.1f). GS thread: busy %.1f (GS %.1f, waiting for drawing threads %.1f)\n",
                     frames / wall, frames / wall / 59.94 * 100.0, per, gfxWait, iop, mpeg, idle, std::max(0.0, eeGfx - gsBusy),
                     per - gfxWait - iop - mpeg - idle - std::max(0.0, eeGfx - gsBusy), busy, vu1, gsQueueWait, gsBusy, gs, wait);
        static const char *reasons[] = {"VU1 memory", "GIF regs", "VIF1 reg write", "GS reg read", "sceGs/runtime", "GIF chain", "vsync", "capture", "queue full", "?"};
        std::fprintf(stderr, "[perf] graphics waits per vsync:");
        for (size_t k = 0; k < g_ps2xStatGfxWaits.size(); ++k)
        {
            const uint32_t n = g_ps2xStatGfxWaits[k].exchange(0u);
            if (n)
                std::fprintf(stderr, " %s %.1f", reasons[k], static_cast<double>(n) / frames);
        }
        std::fprintf(stderr, "\n");
        // sho patch 0110: the waits of 1 ms or more, by where the game was (the longest first)
        std::array<WaitSpot, 16> spots;
        {
            std::lock_guard<std::mutex> lock(s_waitSpotMutex);
            spots = s_waitSpots;
            s_waitSpots = {};
        }
        std::sort(spots.begin(), spots.end(), [](const WaitSpot &a, const WaitSpot &b) { return a.ns > b.ns; });
        if (spots[0].count)
        {
            std::fprintf(stderr, "[perf] long graphics waits per vsync:");
            for (size_t k = 0; k < 3 && spots[k].count; ++k)
                std::fprintf(stderr, " %s 0x%X (game ra 0x%X) %.1f ms x%.1f;", reasons[std::min<uint32_t>(spots[k].reason, 9u)], spots[k].addr,
                             spots[k].ra, static_cast<double>(spots[k].ns) / 1e6 / frames, static_cast<double>(spots[k].count) / frames);
            std::fprintf(stderr, "\n");
        }
    }
    {
        // sound (0030): how much the SPU2 made per vsync (801 at full speed), and how much is waiting for the
        // PC's audio device
        static uint64_t s_lastAudio = 0;
        const uint64_t produced = ps2x::iop::audioProduced();
        uint32_t keyOns = 0, cutOffs = 0; // sho patch 0148: and the voices
        const uint32_t peak = ps2x::iop::audioVoiceStats(keyOns, cutOffs);
        const uint64_t slowed = g_ps2xAudioSlowed4805.exchange(0u, std::memory_order_relaxed),
                       cut = g_ps2xAudioCut4805.exchange(0u, std::memory_order_relaxed);
        std::fprintf(stderr, "[perf] sound: %.0f samples per vsync (801 = real time), %.0f ms buffered; voices: up to %u of 48 at once, "
                             "%u started, %u cut off while still sounding; played slower (the game behind) by %.0f ms, cut %.0f ms (too far ahead) (port 4805)\n",
                     static_cast<double>(produced - s_lastAudio) / frames, ps2x::iop::audioBuffered() / 48.0, peak, keyOns, cutOffs,
                     slowed / 48.0, cut / 48.0);
        s_lastAudio = produced;
    }
    ps2xCdStreamPerfReport(); // sho patch 0051
    s_start = now;
    s_startTick = tick;
}

namespace vu1fast
{
void ps2xVu1DumpBlocks(const char *path);
}

void ps2xCaptureOnVSync(uint64_t tick)
{
    if (g_ps2xSweepVSync)
        g_ps2xSweepVSync(tick); // sho patch 0130: the pad script
    if (g_ps2xFastLoadVSync)
        g_ps2xFastLoadVSync(tick); // sho patch 0261
    ps2xGfxOnVSync(g_ps2xCaptureState.load(std::memory_order_relaxed) != 0);
    ps2xPerfOnVSync(tick);
    // sho patch 0106: the VU1 blocks that ran uncompiled are written to vu1_blocks.txt every 30 s too (only when
    // new ones were seen). They were written at exit and after 2 million recorded block runs; a block is only
    // recorded its first few runs, so that count was never reached, and a game closed by force (or that crashed)
    // never got to exit: the fire and fog scenes' VU1 programs (30-60% of VU1 work running the slow general way)
    // were never handed to the next build to compile.
    if (tick % 1800u == 0u && tick != 0u)
        vu1fast::ps2xVu1DumpBlocks("vu1_blocks.txt");
    // port 6404: F9 captures (and PS2X_CAPTURE_AT) are a debug tool: only with debug\sho_debug.dll, which writes the
    // file (captureWrite); compiled out in a release build (PS2X_DEBUG_TOOLS=0)
    if (!ps2xDebugTools())
        return;
    static const uint64_t s_captureAt = []
    {
        const char *env = ps2xDebugEnv("PS2X_CAPTURE_AT");
        return env ? std::strtoull(env, nullptr, 0) : 0ull;
    }();
    static const uint64_t s_frames = []
    {
        const char *env = ps2xDebugEnv("PS2X_CAPTURE_FRAMES");
        const uint64_t n = env ? std::strtoull(env, nullptr, 0) : 0ull;
        return n ? n : 2ull;
    }();
    int state = g_ps2xCaptureState.load(std::memory_order_relaxed);
    if (state == 0 && s_captureAt != 0u && tick == s_captureAt)
        state = 1;
    if (state == 1)
    {
        {
            std::lock_guard<std::mutex> lock(s_captureMutex);
            s_captureBuffer.clear();
            static const char magic[8] = {'S', 'H', 'O', 'C', 'A', 'P', '0', '1'};
            s_captureBuffer.insert(s_captureBuffer.end(), magic, magic + 8);
            s_captureEndTick = tick + s_frames;
            g_ps2xCaptureLibrwShot.store(s_captureCount + 1); // sho patch 0187: this capture's NN
        }
        g_ps2xCaptureState.store(2, std::memory_order_relaxed);
        if (g_ps2xCaptureSnapshot)
            g_ps2xCaptureSnapshot();
        ps2xCaptureRecord(13, &tick, sizeof(tick));
        std::cerr << "[capture] recording from vsync " << tick << std::endl;
    }
    else if (state == 2)
    {
        ps2xCaptureRecord(13, &tick, sizeof(tick));
        if (tick >= s_captureEndTick)
        {
            g_ps2xCaptureState.store(0, std::memory_order_relaxed);
            std::lock_guard<std::mutex> lock(s_captureMutex);
            char name[64];
            std::snprintf(name, sizeof(name), "sho_capture_%02d.bin", ++s_captureCount);
            // port 6404: the debug DLL writes the file (into logs) and its [capture] line
            if (const Ps2xDebugTools *dt = ps2xDebugTable(); dt && dt->captureWrite)
                dt->captureWrite(name, s_captureBuffer.data(), s_captureBuffer.size(), tick);
            s_captureBuffer.clear();
            s_captureBuffer.shrink_to_fit();
        }
    }
}

enum VIFCmd : uint8_t
{
    VIF_NOP = 0x00,
    VIF_STCYCL = 0x01,
    VIF_OFFSET = 0x02,
    VIF_BASE = 0x03,
    VIF_ITOP = 0x04,
    VIF_STMOD = 0x05,
    VIF_MSKPATH3 = 0x06,
    VIF_MARK = 0x07,
    VIF_FLUSHE = 0x10,
    VIF_FLUSH = 0x11,
    VIF_FLUSHA = 0x13,
    VIF_MSCAL = 0x14,
    VIF_MSCALF = 0x15,
    VIF_MSCNT = 0x17,
    VIF_STMASK = 0x20,
    VIF_STROW = 0x30,
    VIF_STCOL = 0x31,
    VIF_MPG = 0x4A,
    VIF_DIRECT = 0x50,
    VIF_DIRECTHL = 0x51,
};

namespace
{
    constexpr uint8_t kGifFmtImage = 2u;

    uint32_t pendingGifImageQwc(const uint8_t *data, uint32_t sizeBytes)
    {
        if (!data || sizeBytes < 16u)
            return 0u;

        uint32_t offset = 0u;
        while (offset + 16u <= sizeBytes)
        {
            uint64_t tagLo = 0u;
            std::memcpy(&tagLo, data + offset, sizeof(tagLo));
            offset += 16u;

            const uint32_t nloop = static_cast<uint32_t>(tagLo & 0x7FFFu);
            const uint8_t flg = static_cast<uint8_t>((tagLo >> 58) & 0x3u);
            uint32_t nreg = static_cast<uint32_t>((tagLo >> 60) & 0xFu);
            if (nreg == 0u)
                nreg = 16u;

            uint64_t payloadBytes = 0u;
            if (flg == 0u) // PACKED
            {
                payloadBytes = static_cast<uint64_t>(nloop) * nreg * 16ull;
            }
            else if (flg == 1u) // REGLIST, padded to a quadword
            {
                payloadBytes = static_cast<uint64_t>(nloop) * nreg * 8ull;
                payloadBytes = (payloadBytes + 15ull) & ~15ull;
            }
            else if (flg == kGifFmtImage || flg == 3u) // FLG=3 ("disabled" in the GS manual) behaves exactly like IMAGE: NLOOP qwords of image data.
            {
                payloadBytes = static_cast<uint64_t>(nloop) * 16ull;
                const uint64_t availableBytes = sizeBytes - offset;
                if (payloadBytes > availableBytes)
                {
                    return static_cast<uint32_t>((payloadBytes - availableBytes) / 16ull);
                }
            }
            else
            {
                return 0u;
            }

            if (payloadBytes > static_cast<uint64_t>(sizeBytes - offset))
                return 0u;
            offset += static_cast<uint32_t>(payloadBytes);
        }

        return 0u;
    }
}

void PS2Memory::processVIF0Data(uint32_t srcPhys, uint32_t sizeBytes)
{
    if (sizeBytes == 0u || srcPhys >= g_ps2xRamBytes9711)
        return;

    const uint64_t requestedEnd = static_cast<uint64_t>(srcPhys) + static_cast<uint64_t>(sizeBytes);
    if (requestedEnd > static_cast<uint64_t>(g_ps2xRamBytes9711))
        sizeBytes = g_ps2xRamBytes9711 - srcPhys;

    processVIF0Data(m_rdram + srcPhys, sizeBytes);
}

void PS2Memory::processVIF0Data(const uint8_t *data, uint32_t sizeBytes)
{
    if (sizeBytes == 0u)
        return;

    uint32_t pos = 0;
    while (pos + 4 <= sizeBytes)
    {
        uint32_t cmd = 0u;
        std::memcpy(&cmd, data + pos, sizeof(cmd));
        pos += 4u;

        const uint8_t opcode = static_cast<uint8_t>((cmd >> 24) & 0x7Fu);
        const uint16_t imm = static_cast<uint16_t>(cmd & 0xFFFFu);
        const uint8_t num = static_cast<uint8_t>((cmd >> 16) & 0xFFu);
        const bool irq = (cmd & 0x80000000u) != 0u;

        vif0_regs.code = cmd;
        vif0_regs.num = num;
        if (irq)
            vif0_regs.stat |= (1u << 11);

        if (opcode == VIF_NOP)
        {
            continue;
        }
        else if (opcode == VIF_STCYCL)
        {
            vif0_regs.cycle = imm;
            continue;
        }
        else if (opcode == VIF_ITOP)
        {
            vif0_regs.itops = imm & 0x3FFu;
            continue;
        }
        else if (opcode == VIF_STMOD)
        {
            vif0_regs.mode = imm & 3u;
            continue;
        }
        else if (opcode == VIF_MARK)
        {
            vif0_regs.mark = imm;
            vif0_regs.stat |= (1u << 6);
            continue;
        }
        else if (opcode == VIF_FLUSHE || opcode == VIF_FLUSH || opcode == VIF_FLUSHA)
        {
            continue;
        }
        else if (opcode == VIF_STMASK)
        {
            if (pos + 4u > sizeBytes)
                break;
            std::memcpy(&vif0_regs.mask, data + pos, sizeof(vif0_regs.mask));
            pos += 4u;
            continue;
        }
        else if (opcode == VIF_STROW)
        {
            if (pos + 16u > sizeBytes)
                break;
            std::memcpy(vif0_regs.row, data + pos, 16u);
            pos += 16u;
            continue;
        }
        else if (opcode == VIF_STCOL)
        {
            if (pos + 16u > sizeBytes)
                break;
            std::memcpy(vif0_regs.col, data + pos, 16u);
            pos += 16u;
            continue;
        }
        else if (opcode == VIF_MPG)
        {
            const uint32_t destAddr = static_cast<uint32_t>(imm & 0x1FFu) * 8u;
            const uint32_t instructionCount = (num == 0u) ? 256u : static_cast<uint32_t>(num);
            const uint32_t mpgBytes = instructionCount * 8u;
            uint32_t copyBytes = 0u;
            if (m_vu0Code && destAddr < PS2_VU0_CODE_SIZE && mpgBytes > 0u)
            {
                copyBytes = mpgBytes;
                if (destAddr + copyBytes > PS2_VU0_CODE_SIZE)
                    copyBytes = PS2_VU0_CODE_SIZE - destAddr;
                if (pos + copyBytes <= sizeBytes)
                {
                    std::memcpy(m_vu0Code + destAddr, data + pos, copyBytes);
                    markVU0CodeModified();
                }
            }

            pos += mpgBytes;
            if (pos > sizeBytes)
                break;
            continue;
        }
        else if ((opcode & 0x60u) == 0x60u)
        {
            const uint8_t vn = static_cast<uint8_t>((opcode >> 2) & 0x3u);
            const uint8_t vl = static_cast<uint8_t>(opcode & 0x3u);
            const int components = static_cast<int>(vn) + 1;
            int bitsPerComponent = 32;
            switch (vl)
            {
            case 0:
                bitsPerComponent = 32;
                break;
            case 1:
                bitsPerComponent = 16;
                break;
            case 2:
                bitsPerComponent = 8;
                break;
            case 3:
                bitsPerComponent = (vn == 3u) ? 4 : 16;
                break;
            default:
                break;
            }
            const int bitsPerVector = (vl == 3u && vn == 3u) ? 16 : (components * bitsPerComponent);
            uint32_t bytesPerVector = static_cast<uint32_t>((bitsPerVector + 7) / 8);
            const uint32_t writeVectorCount = (num == 0u) ? 256u : static_cast<uint32_t>(num);
            uint32_t cl = vif0_regs.cycle & 0xFFu;
            uint32_t wl = (vif0_regs.cycle >> 8) & 0xFFu;
            if (cl == 0u)
                cl = 1u;
            if (wl == 0u)
                wl = 1u;
            uint32_t sourceVectorCount = writeVectorCount;
            if (cl < wl)
            {
                const uint32_t fullBlocks = writeVectorCount / wl;
                uint32_t remainder = writeVectorCount % wl;
                if (remainder > cl)
                    remainder = cl;
                sourceVectorCount = fullBlocks * cl + remainder;
            }
            uint32_t totalBytes = sourceVectorCount * bytesPerVector;
            totalBytes = (totalBytes + 3u) & ~3u;

            if (m_vu0Data && pos + totalBytes <= sizeBytes && vl == 0u)
            {
                uint32_t vuAddr = static_cast<uint32_t>(imm & 0x3FFu);
                if ((imm & 0x8000u) != 0u)
                    vuAddr = (vuAddr + (vif0_regs.tops & 0x3FFu)) & 0x3FFu;
                const uint8_t *srcBase = data + pos;
                uint32_t srcIndex = 0u;
                for (uint32_t writeIndex = 0; writeIndex < writeVectorCount; ++writeIndex)
                {
                    const uint32_t cyclePos = writeIndex % wl;
                    const bool sourceAvailable = (cl >= wl) || (cyclePos < cl);
                    uint32_t destVec = (cl >= wl) ? ((vuAddr + (writeIndex / wl) * cl + cyclePos) & 0x3FFu)
                                                  : ((vuAddr + writeIndex) & 0x3FFu);
                    const uint32_t destOff = destVec * 16u;
                    if (destOff + 16u > PS2_VU0_DATA_SIZE)
                    {
                        if (sourceAvailable && srcIndex < sourceVectorCount)
                            ++srcIndex;
                        continue;
                    }
                    if (!sourceAvailable || srcIndex >= sourceVectorCount)
                        continue;
                    const uint8_t *srcVec = srcBase + srcIndex * bytesPerVector;
                    ++srcIndex;
                    uint32_t lanes[4] = {0u, 0u, 0u, 0u};
                    std::memcpy(lanes, m_vu0Data + destOff, sizeof(lanes));
                    const uint32_t limit = (components > 4) ? 4u : static_cast<uint32_t>(components);
                    for (uint32_t c = 0; c < limit; ++c)
                    {
                        uint32_t scalar = 0u;
                        std::memcpy(&scalar, srcVec + c * 4u, sizeof(scalar));
                        lanes[c] = scalar;
                    }
                    _mm_storeu_si128(reinterpret_cast<__m128i *>(m_vu0Data + destOff), _mm_loadu_si128(reinterpret_cast<const __m128i *>(lanes)));
                }
            }
            pos += totalBytes;
            if (pos > sizeBytes)
                break;
            continue;
        }
        else
        {
            break;
        }
    }
}

bool noVu14889(); // port 4889 / 5502 (ps2_runtime.cpp): no VU1 programs run
extern "C" void ps2xUse12400Vu1Unpack(uint32_t bytes, int skipped); // port 12400 (log, native/ps2x_hwuse_12400.c)
void PS2Memory::processVIF1Data(uint32_t srcPhys, uint32_t sizeBytes)
{
    if (sizeBytes == 0u || srcPhys >= g_ps2xRamBytes9711)
        return;

    const uint64_t requestedEnd = static_cast<uint64_t>(srcPhys) + static_cast<uint64_t>(sizeBytes);
    if (requestedEnd > static_cast<uint64_t>(g_ps2xRamBytes9711))
        sizeBytes = g_ps2xRamBytes9711 - srcPhys;

    processVIF1Data(m_rdram + srcPhys, sizeBytes);
}

void PS2Memory::processVIF1Data(const uint8_t *data, uint32_t sizeBytes)
{
    if (sizeBytes == 0u)
        return;
    ps2xCaptureRecord(10, data, sizeBytes);

    uint32_t pos = 0;

    while (pos + 4 <= sizeBytes)
    {
        if (m_vif1PendingPath2ImageQwc != 0u)
        {
            const uint32_t availableQw = (sizeBytes - pos) / 16u;
            if (availableQw == 0u)
            {
                break;
            }

            const uint32_t chunkQw = std::min<uint32_t>(m_vif1PendingPath2ImageQwc, availableQw);
            std::vector<uint8_t> imagePacket(16u + static_cast<size_t>(chunkQw) * 16u, 0u);
            const uint64_t imageTag =
                static_cast<uint64_t>(chunkQw & 0x7FFFu) |
                ((m_vif1PendingPath2ImageQwc == chunkQw) ? (1ull << 15) : 0ull) |
                (static_cast<uint64_t>(kGifFmtImage) << 58);
            std::memcpy(imagePacket.data(), &imageTag, sizeof(imageTag));
            std::memcpy(imagePacket.data() + 16u, data + pos, static_cast<size_t>(chunkQw) * 16u);
            submitGifPacket(GifPathId::Path2, imagePacket.data(), static_cast<uint32_t>(imagePacket.size()), true, m_vif1PendingPath2DirectHl);

            pos += chunkQw * 16u;
            m_vif1PendingPath2ImageQwc -= chunkQw;
            if (m_vif1PendingPath2ImageQwc == 0u)
            {
                m_vif1PendingPath2DirectHl = false;
            }
            continue;
        }

        uint32_t cmd;
        memcpy(&cmd, data + pos, 4);
        pos += 4;

        uint8_t opcode = (cmd >> 24) & 0x7F;
        uint16_t imm = cmd & 0xFFFF;
        uint8_t num = (cmd >> 16) & 0xFF;
        const bool irq = (cmd & 0x80000000u) != 0u;

        // Track most-recent command for VIFn_CODE emulation.
        vif1_regs.code = cmd;
        vif1_regs.num = num;
        if (irq)
            vif1_regs.stat |= (1u << 11); // INT

        if (opcode == VIF_NOP)
        {
            continue;
        }
        else if (opcode == VIF_STCYCL)
        {
            vif1_regs.cycle = imm;
            continue;
        }
        else if (opcode == VIF_OFFSET)
        {
            // VIF double-buffer setup. OFFSET clears DBF and resets TOPS to BASE.
            // Do not rewrite BASE from the previous TOPS value.
            vif1_regs.ofst = imm & 0x3FFu;
            vif1_regs.tops = vif1_regs.base & 0x3FFu;
            vif1_regs.stat &= ~(1u << 7); // clear DBF
            continue;
        }
        else if (opcode == VIF_BASE)
        {
            // BASE only updates the base register. TOPS changes on OFFSET/MSCAL.
            vif1_regs.base = imm & 0x3FFu;
            continue;
        }
        else if (opcode == VIF_ITOP)
        {
            // ITOP VIFcode writes pending ITOPS; VU XITOP observes it after MSCAL/MSCNT.
            vif1_regs.itops = imm & 0x3FFu;
            continue;
        }
        else if (opcode == VIF_STMOD)
        {
            vif1_regs.mode = imm & 3u;
            continue;
        }
        else if (opcode == VIF_MSKPATH3)
        {
            // VIF command docs: MSKPATH3 uses IMMEDIATE bit 15.
            const bool wasMasked = m_path3Masked;
            m_path3Masked = (imm & 0x8000u) != 0u;
            if (wasMasked && !m_path3Masked)
                releaseOneMaskedPath3Packet(); // the rest when PATH3 stays unmasked (below, sho patch 0050)
            continue;
        }
        else if (opcode == VIF_MARK)
        {
            vif1_regs.mark = imm;
            vif1_regs.stat |= (1u << 6); // MRK
            continue;
        }
        else if (opcode == VIF_FLUSHE || opcode == VIF_FLUSH || opcode == VIF_FLUSHA)
        {
            continue;
        }
        else if (opcode == VIF_MSCAL || opcode == VIF_MSCALF)
        {
            uint32_t startPC = (uint32_t)imm * 8u;

            const uint32_t runTop = vif1_regs.tops & 0x3FFu;
            const uint32_t runItop = vif1_regs.itops & 0x3FFu;
            vif1_regs.top = runTop;
            vif1_regs.itop = runItop;

            const bool dbf = (vif1_regs.stat & (1u << 7)) != 0u;
            if (dbf)
                vif1_regs.tops = vif1_regs.base & 0x3FFu;
            else
                vif1_regs.tops = (vif1_regs.base + vif1_regs.ofst) & 0x3FFu;
            vif1_regs.stat ^= (1u << 7); // toggle DBF

            if (m_vu1MscalCallback)
                m_vu1MscalCallback(startPC, runTop, runItop);
            continue;
        }
        else if (opcode == VIF_MSCNT)
        {
            const uint32_t runTop = vif1_regs.tops & 0x3FFu;
            const uint32_t runItop = vif1_regs.itops & 0x3FFu;
            vif1_regs.top = runTop;
            vif1_regs.itop = runItop;

            const bool dbf = (vif1_regs.stat & (1u << 7)) != 0u;
            if (dbf)
                vif1_regs.tops = vif1_regs.base & 0x3FFu;
            else
                vif1_regs.tops = (vif1_regs.base + vif1_regs.ofst) & 0x3FFu;
            vif1_regs.stat ^= (1u << 7); // toggle DBF

            if (m_vu1MscntCallback)
                m_vu1MscntCallback(runTop, runItop);
            continue;
        }
        else if (opcode == VIF_STMASK)
        {
            if (pos + 4 > sizeBytes)
                break;
            uint32_t maskValue = 0;
            std::memcpy(&maskValue, data + pos, sizeof(maskValue));
            vif1_regs.mask = maskValue;
            pos += 4;
            continue;
        }
        else if (opcode == VIF_STROW)
        {
            if (pos + 16 > sizeBytes)
                break;
            std::memcpy(vif1_regs.row, data + pos, 16);
            pos += 16;
            continue;
        }
        else if (opcode == VIF_STCOL)
        {
            if (pos + 16 > sizeBytes)
                break;
            std::memcpy(vif1_regs.col, data + pos, 16);
            pos += 16;
            continue;
        }
        else if (opcode == VIF_MPG)
        {
            uint32_t destAddr = (uint32_t)imm * 8u;
            const uint32_t instructionCount = (num == 0u) ? 256u : static_cast<uint32_t>(num);
            const uint32_t mpgBytes = instructionCount * 8u;
            if (m_vu1Code && destAddr < PS2_VU1_CODE_SIZE && mpgBytes > 0 && !ps2xGsFrontOff5527()) // (port 5527: no VU1 program runs, its code isn't copied)
            {
                uint32_t copyBytes = mpgBytes;
                if (destAddr + copyBytes > PS2_VU1_CODE_SIZE)
                    copyBytes = PS2_VU1_CODE_SIZE - destAddr;
                if (pos + copyBytes <= sizeBytes)
                {
                    std::memcpy(m_vu1Code + destAddr, data + pos, copyBytes);
                    markVU1CodeModified();
                }
            }
            pos += mpgBytes;
            if (pos > sizeBytes)
                break;
            continue;
        }
        else if (opcode == VIF_DIRECT || opcode == VIF_DIRECTHL)
        {
            uint32_t qwCount = imm;
            if (qwCount == 0)
                qwCount = 65536;
            const uint32_t availableQw = (sizeBytes - pos) / 16u;
            const bool truncated = qwCount > availableQw;
            if (qwCount > availableQw)
                qwCount = availableQw;

            if (qwCount > 0)
            {
                const bool directHl = (opcode == VIF_DIRECTHL);
                submitGifPacket(GifPathId::Path2, data + pos, qwCount * 16, true, directHl);

                const uint32_t pendingImageQw = pendingGifImageQwc(data + pos, qwCount * 16u);
                if (pendingImageQw != 0u)
                {
                    m_vif1PendingPath2ImageQwc = pendingImageQw;
                    m_vif1PendingPath2DirectHl = directHl;
                }
            }

            pos += qwCount * 16;
            if (truncated)
            {
                pos = sizeBytes;
                break;
            }
            continue;
        }
        else if ((opcode & 0x60) == 0x60)
        {
            uint8_t vn = (opcode >> 2) & 0x3;
            uint8_t vl = opcode & 0x3;
            const bool maskEnable = (opcode & 0x10u) != 0u;
            int components = vn + 1;
            int bitsPerComponent = 32;
            switch (vl)
            {
            case 0:
                bitsPerComponent = 32;
                break;
            case 1:
                bitsPerComponent = 16;
                break;
            case 2:
                bitsPerComponent = 8;
                break;
            case 3:
                bitsPerComponent = (vn == 3) ? 4 : 16;
                break;
            default:
                break;
            }
            int bitsPerVector = (vl == 3 && vn == 3) ? 16 : (components * bitsPerComponent);
            uint32_t bytesPerVector = (bitsPerVector + 7) / 8;
            // UNPACK semantics: NUM is 8-bit and NUM==0 means 256 vectors (writes).
            const uint32_t writeVectorCount = (num == 0u) ? 256u : static_cast<uint32_t>(num);

            // STCYCL controls write cycles for UNPACK.
            uint32_t cl = vif1_regs.cycle & 0xFFu;
            uint32_t wl = (vif1_regs.cycle >> 8) & 0xFFu;
            if (cl == 0u)
                cl = 1u;
            if (wl == 0u)
                wl = 1u;

            uint32_t sourceVectorCount = writeVectorCount;
            if (cl < wl)
            {
                const uint32_t fullBlocks = writeVectorCount / wl;
                uint32_t remainder = writeVectorCount % wl;
                if (remainder > cl)
                    remainder = cl;
                sourceVectorCount = fullBlocks * cl + remainder;
            }

            uint32_t totalBytes = sourceVectorCount * bytesPerVector;
            totalBytes = (totalBytes + 3) & ~3u;

            uint32_t vuAddr = (uint32_t)imm & 0x3FFu;
            if ((imm & 0x8000u) != 0u)
                vuAddr = (vuAddr + (vif1_regs.tops & 0x3FFu)) & 0x3FFu;

            const bool zeroExtend = (imm & 0x4000u) != 0u;

            // port 5503: no VU1 program runs (5502 / 4889), so VU1 data memory is never read: its UNPACKs are skipped
            // (their bytes still stepped over). PS2X_5503_OFF=1: unpacked as before
            static const bool off5503 = [] { const char *e = std::getenv("PS2X_5503_OFF"); return e && e[0] == '1'; }();
            const bool skip5503 = !off5503 && noVu14889();
            ps2xUse12400Vu1Unpack(totalBytes, skip5503 ? 1 : 0); // port 12400 (log)
            if (m_vu1Data && totalBytes > 0 && pos + totalBytes <= sizeBytes && !skip5503)
            {
                const uint8_t *srcBase = data + pos;
                uint32_t srcIndex = 0u;
                for (uint32_t writeIndex = 0; writeIndex < writeVectorCount; ++writeIndex)
                {
                    const uint32_t cyclePos = writeIndex % wl;
                    const bool sourceAvailable = (cl >= wl) || (cyclePos < cl);

                    uint32_t destVec = 0;
                    if (cl >= wl)
                    {
                        destVec = (vuAddr + (writeIndex / wl) * cl + cyclePos) & 0x3FFu;
                    }
                    else
                    {
                        destVec = (vuAddr + writeIndex) & 0x3FFu;
                    }

                    uint32_t destOff = destVec * 16u;
                    if (destOff + 16u > PS2_VU1_DATA_SIZE)
                    {
                        if (sourceAvailable && srcIndex < sourceVectorCount)
                            ++srcIndex;
                        continue;
                    }

                    uint32_t lanes[4] = {0u, 0u, 0u, 0u};
                    std::memcpy(lanes, m_vu1Data + destOff, sizeof(lanes));
                    uint32_t decompressed[4] = {lanes[0], lanes[1], lanes[2], lanes[3]};
                    bool decoded = false;

                    const uint8_t *srcVec = nullptr;
                    if (sourceAvailable && srcIndex < sourceVectorCount)
                    {
                        srcVec = srcBase + srcIndex * bytesPerVector;
                        ++srcIndex;
                        decoded = true;
                    }

                    auto extend16 = [&](uint16_t raw) -> uint32_t
                    {
                        if (zeroExtend)
                            return static_cast<uint32_t>(raw);
                        return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(raw)));
                    };

                    auto extend8 = [&](uint8_t raw) -> uint32_t
                    {
                        if (zeroExtend)
                            return static_cast<uint32_t>(raw);
                        return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(raw)));
                    };

                    bool handledFormat = true;
                    if (!decoded)
                    {
                        handledFormat = false;
                    }
                    else if (vl == 0u)
                    {
                        if (components == 1)
                        {
                            uint32_t scalar = 0;
                            std::memcpy(&scalar, srcVec, sizeof(scalar));
                            decompressed[0] = scalar;
                            decompressed[1] = scalar;
                            decompressed[2] = scalar;
                            decompressed[3] = scalar;
                        }
                        else
                        {
                            const uint32_t limit = (components > 4) ? 4u : static_cast<uint32_t>(components);
                            for (uint32_t c = 0; c < limit; ++c)
                            {
                                uint32_t scalar = 0;
                                std::memcpy(&scalar, srcVec + c * 4u, sizeof(scalar));
                                decompressed[c] = scalar;
                            }
                        }
                    }
                    else if (vl == 1u)
                    {
                        if (components == 1)
                        {
                            uint16_t raw = 0;
                            std::memcpy(&raw, srcVec, sizeof(raw));
                            const uint32_t scalar = extend16(raw);
                            decompressed[0] = scalar;
                            decompressed[1] = scalar;
                            decompressed[2] = scalar;
                            decompressed[3] = scalar;
                        }
                        else
                        {
                            const uint32_t limit = (components > 4) ? 4u : static_cast<uint32_t>(components);
                            for (uint32_t c = 0; c < limit; ++c)
                            {
                                uint16_t raw = 0;
                                std::memcpy(&raw, srcVec + c * 2u, sizeof(raw));
                                decompressed[c] = extend16(raw);
                            }
                        }
                    }
                    else if (vl == 2u)
                    {
                        if (components == 1)
                        {
                            const uint32_t scalar = extend8(srcVec[0]);
                            decompressed[0] = scalar;
                            decompressed[1] = scalar;
                            decompressed[2] = scalar;
                            decompressed[3] = scalar;
                        }
                        else
                        {
                            const uint32_t limit = (components > 4) ? 4u : static_cast<uint32_t>(components);
                            for (uint32_t c = 0; c < limit; ++c)
                            {
                                decompressed[c] = extend8(srcVec[c]);
                            }
                        }
                    }
                    else if (vl == 3u && vn == 3u)
                    {
                        // V4-5: packed color-like format in a single 16-bit value.
                        uint16_t packed = 0;
                        std::memcpy(&packed, srcVec, sizeof(packed));
                        decompressed[0] = packed & 0x1Fu;
                        decompressed[1] = (packed >> 5) & 0x1Fu;
                        decompressed[2] = (packed >> 10) & 0x1Fu;
                        decompressed[3] = (packed >> 15) & 0x01u;
                    }
                    else
                    {
                        handledFormat = false;
                    }

                    // Unknown compressed format fallback: preserve legacy raw-copy behavior.
                    if (!handledFormat && decoded && !maskEnable && (vif1_regs.mode == 0u || vif1_regs.mode == 3u))
                    {
                        uint32_t copyBytes = (bytesPerVector < 16u) ? bytesPerVector : 16u;
                        std::memcpy(m_vu1Data + destOff, srcVec, copyBytes);
                        continue;
                    }

                    const bool canAdd = (vl != 3u || vn != 3u);
                    const uint32_t mode = vif1_regs.mode & 3u;
                    const uint32_t colIdx = (cyclePos > 3u) ? 3u : cyclePos;
                    const uint32_t maskCycle = (cyclePos > 3u) ? 3u : cyclePos;

                    for (uint32_t field = 0u; field < 4u; ++field)
                    {
                        uint32_t maskSpec = 0u;
                        if (maskEnable)
                        {
                            const uint32_t shift = ((maskCycle * 4u) + field) * 2u;
                            maskSpec = (vif1_regs.mask >> shift) & 0x3u;
                        }

                        // In fill-write cycles with suspended source reads, treat raw-data selections as row-fill.
                        if (!decoded && maskSpec == 0u)
                            maskSpec = 1u;

                        uint32_t writeVal = lanes[field];
                        if (maskSpec == 0u)
                        {
                            if (handledFormat)
                            {
                                writeVal = decompressed[field];
                                if (canAdd && (mode == 1u || mode == 2u))
                                {
                                    writeVal = writeVal + vif1_regs.row[field];
                                    if (mode == 2u)
                                        vif1_regs.row[field] = writeVal;
                                }
                            }
                        }
                        else if (maskSpec == 1u)
                        {
                            writeVal = vif1_regs.row[field];
                        }
                        else if (maskSpec == 2u)
                        {
                            writeVal = vif1_regs.col[colIdx];
                        }
                        else
                        {
                            continue; // write-protect
                        }

                        lanes[field] = writeVal;
                    }

                    std::memcpy(m_vu1Data + destOff, lanes, sizeof(lanes));
                }
            }
            pos += totalBytes;

            if (pos > sizeBytes)
                break;
            continue;
        }
        else
        {
            continue;
        }
    }
    // PATH3 left unmasked: the GIF sends the rest of its queue (sho patch 0050)
    if (!m_path3Masked && !m_path3MaskedFifo.empty())
        flushMaskedPath3Packets();
}
