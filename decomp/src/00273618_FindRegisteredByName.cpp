// 0x273618 FindRegisteredByName(name): looks through the list at 0x7053C8 (next at +0) for the entry whose name
// (+0x50) matches (stringFuncs rwstrcmp == 0) and returns it. If none does, calls the error handler at 0x7053DC
// (when set) with 6 and returns NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x273618, FindRegisteredByName, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kList = 0x7053C8u, kErrorHandler = kList + 0x14u;
    constexpr uint32_t kStrcmp = rw_engine::kGlobals + 0xE8u; // stringFuncs.rwstrcmp
    const uint64_t name = reg64(ctx, 4);
    for (uint32_t entry = g.ld32(kList); entry != 0; entry = g.ld32(entry))
    {
        setReg64(ctx, 5, name);
        call(rdram, ctx, runtime, g.ld32(kStrcmp), {entry + 0x50u});
        if (reg64(ctx, 2) == 0)
            return ret(ctx, entry);
    }
    const uint32_t handler = g.ld32(kErrorHandler);
    setReg(ctx, 2, handler);
    if (handler != 0)
        call(rdram, ctx, runtime, handler, {6u});
    return ret(ctx, 0);
}
