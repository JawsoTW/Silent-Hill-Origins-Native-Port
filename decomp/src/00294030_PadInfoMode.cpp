// 0x294030 PadInfoMode(port, slot, term, index) (pad library, scePadInfoMode): 0 when the port / slot entry (0x707690
// + port * 0x70 + slot * 0x1C, +0x10) is not open. Else reads the pad's state block into the stack (0x293CC0(port,
// slot, buffer)); 0 unless the block is valid (+0x72 == 1) and the pad is not in state 2 (+0x71). Then by term:
// 1 = the current mode's id (+0x65) >> 4 (0 for 0xF3); 2 = the current mode's id from the mode table (+0x50, half
// words) at the current index (+0x69); 3 = the current index; 4 = the number of modes (+0x68) when index is -1,
// else table entry index when index < that number (else 0). Terms 2-4 give 0 when +0x64 is 1. Anything else gives 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x294030, PadInfoMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the game's stack frame: the state block is at its +0
    const uint32_t port = arg(ctx, 0), slot = arg(ctx, 1), term = arg(ctx, 2);
    const int32_t index = static_cast<int32_t>(arg(ctx, 3));
    if (g.ld32(0x707690u + slot * 0x1Cu + port * 0x70u + 0x10u) == 0)
        return ret(ctx, 0);
    const uint32_t info = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x293CC0u, {port, slot, info});
    if (g.ld8(info + 0x72u) != 1 || g.ld8(info + 0x71u) == 2)
        return ret(ctx, 0);
    auto modeId = [&](uint32_t i) { return static_cast<uint32_t>(g.ld16(info + 0x50u + i * 2u)); };
    switch (static_cast<int32_t>(term))
    {
    case 1:
    {
        const uint32_t current = g.ld8(info + 0x65u);
        return ret(ctx, current == 0xF3u ? 0u : current >> 4);
    }
    case 2:
        if (g.ld8(info + 0x64u) == 1)
            return ret(ctx, 0);
        return ret(ctx, modeId(g.ld8(info + 0x69u)));
    case 3:
        if (g.ld8(info + 0x64u) == 1)
            return ret(ctx, 0);
        return ret(ctx, g.ld8(info + 0x69u));
    case 4:
        if (g.ld8(info + 0x64u) == 1)
            return ret(ctx, 0);
        if (index == -1)
            return ret(ctx, g.ld8(info + 0x68u));
        if (index < static_cast<int32_t>(g.ld8(info + 0x68u)))
            return ret(ctx, modeId(static_cast<uint32_t>(index)));
        return ret(ctx, 0);
    default:
        return ret(ctx, 0);
    }
}
