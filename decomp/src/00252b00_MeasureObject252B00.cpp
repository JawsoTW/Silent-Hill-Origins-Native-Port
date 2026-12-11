// 0x252B00 MeasureObject252B00(object, box): fills the query block at 0x735618 = {object, .., +0x20 = -1, +0x24 =
// box's first 12 bytes (copied unaligned, as the game does with ldl/ldr), +0x30 = 0}, then 0x25CBC8(object,
// 0x252A28, &stackWord) with that stack word cleared. Returns block+0x30 minus block+8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x252B00, MeasureObject252B00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t block = 0x735618u, box = arg(ctx, 1);
    g.st32(block, arg(ctx, 0));
    uint64_t first8 = 0;
    for (uint32_t i = 0; i < 8; ++i)
        first8 |= static_cast<uint64_t>(g.ld8(box + i)) << (8 * i);
    const uint32_t third = g.ld32(box + 8u);
    for (uint32_t i = 0; i < 8; ++i)
        g.st8(block + 0x24u + i, static_cast<uint8_t>(first8 >> (8 * i)));
    g.st32(block + 0x2Cu, third);
    g.st32(block + 0x20u, 0xFFFFFFFFu);
    g.st32(block + 0x30u, 0);
    g.st32(stackFrame.at(0), 0);
    setReg(ctx, 2, -1);
    setReg(ctx, 3, 0x250000);
    setReg(ctx, 7, third);
    call(rdram, ctx, runtime, 0x25CBC8u, {arg(ctx, 0), 0x252A28u, stackFrame.at(0)});
    setReg(ctx, 3, g.ld32(block + 8u));
    return ret(ctx, g.ld32(block + 0x30u) - g.ld32(block + 8u));
}
