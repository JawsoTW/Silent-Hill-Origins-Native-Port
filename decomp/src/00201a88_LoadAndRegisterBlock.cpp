// 0x201A88 LoadAndRegisterBlock(desc, source): reads desc's block (size at desc+4) into a new buffer (0x2023C0(size,
// 2), then 0x24D518(source, buffer, size)); the buffer holds five sections, each after the previous one's size word
// (buffer + 4 + [buffer], then +0x14 + [+0x10], ...). When 0x2018F0(second section, 0, 0, 0) finds nothing, they go
// to 0x201428 (all five) and the result's count (+0x20) goes up. The buffer is freed (0x2022E0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x201A88, LoadAndRegisterBlock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0), source = arg(ctx, 1);
    const uint32_t buffer = call(rdram, ctx, runtime, 0x2023C0u, {g.ld32(desc + 0x4u), 2u});
    call(rdram, ctx, runtime, 0x24D518u, {source, buffer, g.ld32(desc + 0x4u)});
    const uint32_t first = buffer + 0x4u;
    const uint32_t second = first + g.ld32(buffer);
    const uint32_t third = second + 0x14u;
    const uint32_t fourthSize = third + g.ld32(second + 0x10u);
    const uint32_t fourth = fourthSize + 0x4u;
    const uint32_t fifth = fourth + g.ld32(fourthSize) + 0x4u;
    if (call(rdram, ctx, runtime, 0x2018F0u, {second, 0u, 0u, 0u}) == 0)
    {
        const uint32_t made = call(rdram, ctx, runtime, 0x201428u, {first, second, third, fourth, fifth});
        if (made != 0)
            g.st32(made + 0x20u, g.ld32(made + 0x20u) + 1u);
    }
    call(rdram, ctx, runtime, 0x2022E0u, {buffer});
    retVoid(ctx);
}
