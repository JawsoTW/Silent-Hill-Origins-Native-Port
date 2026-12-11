#pragma once

#include "iop_cpu.h"

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace ps2x::iop::detail
{
    class IopMemory;

    enum class IopThreadState : uint8_t
    {
        Dormant,
        Ready,
        Running,
        Sleep,
        Delay,
        Semaphore,
        EventFlag,
        Suspended,
        Dead,
    };

    struct IopThread
    {
        int id = 0;
        IopThreadState state = IopThreadState::Dormant;
        IopCpuState cpu;
        uint32_t entry = 0;
        uint32_t stackBase = 0;
        uint32_t stackSize = 0;
        uint32_t priority = 0x40;
        uint32_t initialPriority = 0x40;
        uint32_t option = 0;
        uint32_t attr = 0;
        uint64_t wakeCycle = 0;
        int waitId = 0;
        uint32_t waitBits = 0;
        uint32_t waitMode = 0;
        uint32_t waitResultAddress = 0;
        int wakeupCount = 0;
        // sho patch 0103: a function the emulator calls directly (an RPC server function), given a thread so it
        // can wait like one; never picked by the scheduler (its CPU state is the call's, not this one's)
        bool callContext = false;
        // port 7213: the thread's own interrupt-enable state (a real IOP keeps it per thread in the saved status
        // register); IopEmulator::scheduleStep puts it in place for the thread's turn and takes it back after
        uint32_t intrControl7213 = 1u;
    };

    class IopKernel
    {
    public:
        explicit IopKernel(IopMemory &memory) noexcept;

        void reset();

        [[nodiscard]] bool dispatchThreadImport(uint16_t ordinal, IopCpuState &cpu, uint64_t currentCycle);
        [[nodiscard]] bool dispatchSemaphoreImport(uint16_t ordinal, IopCpuState &cpu);
        [[nodiscard]] bool dispatchEventImport(uint16_t ordinal, IopCpuState &cpu);

        [[nodiscard]] int createInternalEventFlag(uint32_t attr, uint32_t option, uint32_t bits);
        [[nodiscard]] bool setInternalEventFlag(int id, uint32_t bits);

        // sho patch 0103: a direct call (IopEmulator::callFunction) that may wait: beginCall gives it a thread and
        // makes it the current one (returning the thread that was current), resumeCall makes it current again
        // after it waited, endCall removes it and puts the previous one back
        [[nodiscard]] IopThread *beginCall(uint32_t priority, IopThread *&previous);
        void resumeCall(IopThread &call);
        void endCall(IopThread &call, IopThread *previous);
        [[nodiscard]] static bool isWaiting(const IopThread &thread) noexcept
        {
            return thread.state == IopThreadState::Sleep || thread.state == IopThreadState::Delay ||
                   thread.state == IopThreadState::Semaphore || thread.state == IopThreadState::EventFlag ||
                   thread.state == IopThreadState::Suspended;
        }

        void sleepCurrent(IopCpuState &cpu);
        void delayCurrentUntil(uint64_t wakeCycle, IopCpuState &cpu);

        [[nodiscard]] IopThread *beginNextReady(uint64_t currentCycle);
        [[nodiscard]] uint64_t nextWakeCycle(uint64_t fallback) const;
        void endTimeslice(IopThread &thread, uint32_t returnSentinel);
        // changes on every thread state change except a slice starting/ending (idle-loop detection)
        [[nodiscard]] uint64_t stateGeneration() const noexcept { return m_stateGen; }
        [[nodiscard]] bool hasOtherReady(const IopThread &self) const;
        void cleanupDeadThreads();
        void terminateThreadsInRange(uint32_t base, uint32_t size);

        [[nodiscard]] size_t threadCount() const noexcept { return m_threads.size(); }
        [[nodiscard]] const std::map<int, IopThread> &threads() const noexcept { return m_threads; } // port 4809
        [[nodiscard]] const IopThread *currentThread() const noexcept { return m_currentThread; }
        // one line per thread: id, entry, state, pc, ra, what it waits on (for debugging hangs)
        [[nodiscard]] std::vector<std::string> describeThreads() const;

    private:
        struct Semaphore
        {
            int id = 0;
            uint32_t attr = 0;
            uint32_t option = 0;
            int current = 0;
            int maximum = 1;
        };

        struct EventFlag
        {
            int id = 0;
            uint32_t bits = 0;
            uint32_t attr = 0;
            uint32_t option = 0;
        };

        [[nodiscard]] bool referThreadStatus(int id, uint32_t outputAddress);
        void wakeOneSemaphore(int id);
        [[nodiscard]] static bool eventSatisfied(const EventFlag &event, uint32_t bits, uint32_t mode);
        void wakeEventWaiters(EventFlag &event);

        IopMemory &m_memory;
        std::map<int, IopThread> m_threads;
        std::map<int, Semaphore> m_semaphores;
        std::map<int, EventFlag> m_eventFlags;
        uint32_t m_nextThreadId = 1;
        uint32_t m_nextSemaphoreId = 1;
        uint32_t m_nextEventFlagId = 1;
        IopThread *m_currentThread = nullptr;
        uint64_t m_stateGen = 0;
    };
}
