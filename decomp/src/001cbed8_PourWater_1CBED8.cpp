// 0x1CBED8 PourWater_1CBED8(puzzle, i): when 0x1CC710(puzzle, i, 50) allows it, glass i (+0x274 words) gets 50
// (0x1CC198(puzzle, i, 50, 0)). Glasses 1-3 then need both neighbours to take 25 (0x1CC710(.., 25)) and give
// each 25; glass 0 needs glass 1, glass 4 glass 3. Returns 0 when a check fails, else 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CBED8, PourWater_1CBED8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t puzzle = arg(ctx, 0), i = arg(ctx, 1);
    const uint32_t glasses = puzzle + 0x274u;
    if (call(rdram, ctx, runtime, 0x1CC710u, {puzzle, i, 0x32u}) == 0)
    {
        setReg(ctx, 3, i << 2);
        ret(ctx, 0);
        return;
    }
    auto add = [&](uint32_t k, uint32_t amount)
    {
        g.st32(glasses + k * 4u, g.ld32(glasses + k * 4u) + amount);
    };
    add(i, 0x32u);
    call(rdram, ctx, runtime, 0x1CC198u, {puzzle, i, 0x32u, 0});
    if (i - 1u < 3u)
    {
        if (call(rdram, ctx, runtime, 0x1CC710u, {puzzle, i - 1u, 0x19u}) == 0 ||
            call(rdram, ctx, runtime, 0x1CC710u, {puzzle, i + 1u, 0x19u}) == 0)
        {
            ret(ctx, 0);
            return;
        }
        add(i - 1u, 0x19u);
        add(i + 1u, 0x19u);
        setReg(ctx, 8, glasses + (i - 1u) * 4u);
        setReg(ctx, 9, glasses + (i + 1u) * 4u);
        call(rdram, ctx, runtime, 0x1CC198u, {puzzle, i - 1u, 0x19u, 0});
        call(rdram, ctx, runtime, 0x1CC198u, {puzzle, i + 1u, 0x19u, 0});
        ret(ctx, 1);
        return;
    }
    if (i != 0 && i != 4u)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t next = i == 0 ? 1u : 3u;
    if (call(rdram, ctx, runtime, 0x1CC710u, {puzzle, next, 0x19u}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    add(next, 0x19u);
    call(rdram, ctx, runtime, 0x1CC198u, {puzzle, next, 0x19u, 0});
    ret(ctx, 1);
}
