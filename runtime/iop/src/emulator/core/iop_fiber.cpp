// sho-decomp-clean port 4800: see iop_fiber.h
#include "iop_fiber.h"

#include <cstdlib>

#include "ps2x_mem_5800.h" // port 5800: fiber stacks in the RAM counter (disc+IOP)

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

namespace ps2x::iop::detail
{
    struct IopFiber
    {
        LPVOID handle = nullptr;
        LPVOID caller = nullptr;
        void (*entry)(void *) = nullptr;
        void *arg = nullptr;
        int64_t counted5800 = 0; // port 5800: the stack bytes counted for it
    };

    namespace
    {
        void WINAPI fiberProc(LPVOID p)
        {
            IopFiber *f = static_cast<IopFiber *>(p);
            f->entry(f->arg);
            std::abort(); // entry never returns
        }
    }

    IopFiber *iopFiberCreate(void (*entry)(void *), void *arg, size_t stackBytes)
    {
        IopFiber *f = new IopFiber;
        f->entry = entry;
        f->arg = arg;
        // port 5805: the stack's room is kept (reserved) as before, but only 64 KB of it is taken (committed) at the
        // start; Windows takes more a page at a time as the stack grows into it, as for a thread's own stack. CreateFiber
        // took all 512 KB of each IOP thread's fiber at once. PS2X_5805_OFF=1: CreateFiber as before.
        static const bool lazy5805 = [] { const char *e = std::getenv("PS2X_5805_OFF"); return !(e && *e == '1'); }();
        constexpr size_t kCommit5805 = 64u << 10;
        const bool lazy = lazy5805 && stackBytes > kCommit5805;
        f->handle = lazy ? CreateFiberEx(kCommit5805, stackBytes, 0, fiberProc, f) : CreateFiber(stackBytes, fiberProc, f);
        if (!f->handle)
        {
            delete f;
            return nullptr;
        }
        f->counted5800 = static_cast<int64_t>(lazy ? kCommit5805 : stackBytes); // (CreateFiber commits all of it at once;
                                                                                  //  5805: what it starts with)
        ps2xMemAdd5900(PS2X_MEM_DISC_IOP, f->counted5800);
        return f;
    }

    void iopFiberDestroy(IopFiber *fiber)
    {
        if (!fiber)
            return;
        if (fiber->handle)
            DeleteFiber(fiber->handle);
        ps2xMemSub5900(PS2X_MEM_DISC_IOP, fiber->counted5800); // port 5800
        delete fiber;
    }

    void iopFiberSwitchTo(IopFiber *fiber)
    {
        if (!IsThreadAFiber())
            ConvertThreadToFiber(nullptr); // the host thread running the IOP becomes a fiber the first time
        fiber->caller = GetCurrentFiber();
        SwitchToFiber(fiber->handle);
    }

    void iopFiberSwitchBack(IopFiber *fiber)
    {
        SwitchToFiber(fiber->caller);
    }
}
#else
#include <ucontext.h>

namespace ps2x::iop::detail
{
    struct IopFiber
    {
        ucontext_t context{};
        ucontext_t caller{};
        void *stack = nullptr;
        void (*entry)(void *) = nullptr;
        void *arg = nullptr;
        int64_t counted5800 = 0; // port 5800: the stack bytes counted for it
    };

    namespace
    {
        thread_local IopFiber *t_starting = nullptr;

        void fiberProc()
        {
            IopFiber *f = t_starting;
            f->entry(f->arg);
            std::abort();
        }
    }

    IopFiber *iopFiberCreate(void (*entry)(void *), void *arg, size_t stackBytes)
    {
        IopFiber *f = new IopFiber;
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
        t_starting = nullptr;
        f->counted5800 = static_cast<int64_t>(stackBytes); // port 5800
        ps2xMemAdd5900(PS2X_MEM_DISC_IOP, f->counted5800);
        return f;
    }

    void iopFiberDestroy(IopFiber *fiber)
    {
        if (!fiber)
            return;
        std::free(fiber->stack);
        ps2xMemSub5900(PS2X_MEM_DISC_IOP, fiber->counted5800); // port 5800
        delete fiber;
    }

    void iopFiberSwitchTo(IopFiber *fiber)
    {
        t_starting = fiber; // read by fiberProc on the first switch only
        swapcontext(&fiber->caller, &fiber->context);
    }

    void iopFiberSwitchBack(IopFiber *fiber)
    {
        swapcontext(&fiber->context, &fiber->caller);
    }
}
#endif
