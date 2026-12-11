// 0x273560 RegisterNamedEntry(entry): adds the entry to the front of the list at 0x7053C8 (next +0; limit
// 0x7053CC, count 0x7053D0) unless the list is full (a positive limit already reached: the error handler at
// 0x7053DC, if set, is called with 5) or an entry of the same name (+0x50) is already on it (0x273618
// FindRegisteredByName); 0x275050(entry, 1) sets it up first. Returns 1 when added, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x273560, RegisterNamedEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kList = 0x7053C8u, kLimit = kList + 4u, kCount = kList + 8u, kErrorHandler = kList + 0x14u;
    const uint64_t entry = reg64(ctx, 4);
    const uint32_t e = static_cast<uint32_t>(entry);
    const int32_t limit = static_cast<int32_t>(g.ld32(kLimit));
    if (limit > 0 && limit < static_cast<int32_t>(g.ld32(kCount) + 1u)) // full
    {
        const uint32_t handler = g.ld32(kErrorHandler);
        setReg(ctx, 4, kList);
        if (handler != 0)
            call(rdram, ctx, runtime, handler, {5u});
        return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x273618u, {e + 0x50u});
    if (reg64(ctx, 2) != 0)
        return ret(ctx, 0);
    setReg64(ctx, 4, entry);
    call(rdram, ctx, runtime, 0x275050u, {e, 1u});
    g.st32(e, g.ld32(kList));
    g.st32(kList, e);
    g.st32(kCount, g.ld32(kCount) + 1u);
    return ret(ctx, 1);
}
