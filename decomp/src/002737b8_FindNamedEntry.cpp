// 0x2737B8 FindNamedEntry(name): looks for an entry called name (string at entry +0x50, compared with
// RwEngineInstance's strcmp, 0x730FC8 + 0xE8) in the list 0x7053C8 (next at +0). Found: tells the callback
// (0x7053C8 + 0x14) event 7 and returns 1; not found: event 6 and returns 0. No callback: nothing is told.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2737B8, FindNamedEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kList = 0x7053C8u, kEngine = 0x730FC8u;
    const uint32_t name = arg(ctx, 0);
    for (uint32_t entry = g.ld32(kList); entry != 0; entry = g.ld32(entry))
    {
        if (call(rdram, ctx, runtime, g.ld32(kEngine + 0xE8u), {entry + 0x50u, name}) == 0)
        {
            const uint32_t callback = g.ld32(kList + 0x14u);
            if (callback != 0)
                call(rdram, ctx, runtime, callback, {7});
            return ret(ctx, 1);
        }
    }
    const uint32_t callback = g.ld32(kList + 0x14u);
    if (callback != 0)
        call(rdram, ctx, runtime, callback, {6});
    return ret(ctx, 0);
}
