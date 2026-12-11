#pragma once
// sho-decomp-clean port 4800: a native stack for an IOP thread that is inside native code (iop_native.h), so it
// can wait in the middle of a native function. Windows fibers, or ucontext elsewhere.
#include <cstddef>

namespace ps2x::iop::detail
{
    struct IopFiber;

    // a fiber that runs entry(arg) when first switched to; entry must never return (it switches back instead)
    IopFiber *iopFiberCreate(void (*entry)(void *), void *arg, size_t stackBytes);
    void iopFiberDestroy(IopFiber *fiber); // not while it is running
    // from outside: run the fiber until it switches back
    void iopFiberSwitchTo(IopFiber *fiber);
    // from inside the fiber: back to whoever switched to it last
    void iopFiberSwitchBack(IopFiber *fiber);
}
