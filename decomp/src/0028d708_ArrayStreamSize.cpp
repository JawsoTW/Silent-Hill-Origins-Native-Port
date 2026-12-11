// 0x28D708 ArrayStreamSize(holder): the stream size of the array at *holder ({data, count}, 0x24A530 / 0x24A4A8) of
// 12-byte entries: each takes 8 bytes plus 0x288CA8(entry[+4]) and 0x28F338(entry[+8]) for the parts it has.
// (The game unrolls the loop by four; the calls come in the same order.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28D708, ArrayStreamSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t holder = arg(ctx, 0);
    const int32_t count = static_cast<int32_t>(call(rdram, ctx, runtime, 0x24A530u, {g.ld32(holder)}));
    const uint32_t entries = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(holder)});
    uint32_t total = 0;
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t entry = entries + static_cast<uint32_t>(i) * 12u;
        uint32_t size = 8;
        if (const uint32_t first = g.ld32(entry + 4u); first != 0)
            size = call(rdram, ctx, runtime, 0x288CA8u, {first}) + 8u;
        if (const uint32_t second = g.ld32(entry + 8u); second != 0)
            size += call(rdram, ctx, runtime, 0x28F338u, {second});
        total += size;
    }
    return ret(ctx, total);
}
