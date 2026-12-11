// sho-decomp-clean port 5511: a host stack of its own for each EE scheduler step that runs hand-written game code
// (EeScheduler.cpp, "port 5511"). Windows fibers, or ucontext elsewhere. Kept in its own file: windows.h clashes
// with raylib's names elsewhere.
#include <cstddef>
#include <cstdlib>

namespace ps2x_ee5511
{
    struct EeFiber;
    EeFiber *eeFiberCreate(void (*entry)(void *), void *arg, size_t stackBytes);
    void eeFiberSwitchTo(EeFiber *fiber);   // from the scheduler: run the fiber until it switches back
    void eeFiberSwitchBack(EeFiber *fiber); // from inside the fiber: back to the scheduler
}

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#if !defined(_WIN32_WINNT) || _WIN32_WINNT < 0x0600
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0600 // IsThreadAFiber
#endif
#include <windows.h>

namespace ps2x_ee5511
{
    struct EeFiber
    {
        LPVOID handle = nullptr;
        LPVOID caller = nullptr;
        void (*entry)(void *) = nullptr;
        void *arg = nullptr;
    };

    namespace
    {
        void WINAPI fiberProc(LPVOID p)
        {
            EeFiber *f = static_cast<EeFiber *>(p);
            f->entry(f->arg);
            std::abort(); // entry never returns
        }
    }

    EeFiber *eeFiberCreate(void (*entry)(void *), void *arg, size_t stackBytes)
    {
        EeFiber *f = new EeFiber;
        f->entry = entry;
        f->arg = arg;
        // 64 KB committed at first, the rest reserved and committed as the stack grows
        f->handle = CreateFiberEx(64u * 1024u, stackBytes, FIBER_FLAG_FLOAT_SWITCH, fiberProc, f);
        if (!f->handle)
        {
            delete f;
            return nullptr;
        }
        return f;
    }

    void eeFiberSwitchTo(EeFiber *fiber)
    {
        if (!IsThreadAFiber())
            ConvertThreadToFiberEx(nullptr, FIBER_FLAG_FLOAT_SWITCH); // the EE thread becomes a fiber the first time
        fiber->caller = GetCurrentFiber();
        SwitchToFiber(fiber->handle);
    }

    void eeFiberSwitchBack(EeFiber *fiber) { SwitchToFiber(fiber->caller); }
}
#else
#include <ucontext.h>

namespace ps2x_ee5511
{
    struct EeFiber
    {
        ucontext_t context{};
        ucontext_t caller{};
        void *stack = nullptr;
        void (*entry)(void *) = nullptr;
        void *arg = nullptr;
    };

    namespace
    {
        thread_local EeFiber *t_starting = nullptr;

        void fiberProc()
        {
            EeFiber *f = t_starting;
            f->entry(f->arg);
            std::abort();
        }
    }

    EeFiber *eeFiberCreate(void (*entry)(void *), void *arg, size_t stackBytes)
    {
        EeFiber *f = new EeFiber;
        f->entry = entry;
        f->arg = arg;
        f->stack = std::malloc(stackBytes);
        if (!f->stack || getcontext(&f->context) != 0)
        {
            std::free(f->stack);
            delete f;
            return nullptr;
        }
        f->context.uc_stack.ss_sp = f->stack;
        f->context.uc_stack.ss_size = stackBytes;
        f->context.uc_link = nullptr;
        makecontext(&f->context, fiberProc, 0);
        return f;
    }

    void eeFiberSwitchTo(EeFiber *fiber)
    {
        t_starting = fiber; // read by fiberProc on the first switch only
        swapcontext(&fiber->caller, &fiber->context);
    }

    void eeFiberSwitchBack(EeFiber *fiber) { swapcontext(&fiber->context, &fiber->caller); }
}
#endif
