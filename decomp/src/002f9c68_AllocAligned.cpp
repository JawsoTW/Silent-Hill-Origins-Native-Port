// 0x2F9C68 AllocAligned (obj, area, base, align): rounds the used size area->+8 up to align (break on align 0, as the game does); when
// base + that fits before area start + size (+4, +0) it becomes the new used size and v0 = the rounded size; else
// 0x2FDD70(obj, 0x6B06B8) (an error) and 0
#include "decomp_d.h"

PS2X_DECOMP(0x2F9C68, AllocAligned, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), area = arg(ctx, 1), base = arg(ctx, 2), align = arg(ctx, 3);
    setReg64(ctx, 8, reg64(ctx, 4)); // the game keeps obj in t0 (the error call sees it there)
    if (reg64(ctx, 7) == 0)
        divZeroBreak(rdram, ctx, runtime);
    const uint32_t used = g.ld32(area + 8);
    const uint32_t start = g.ld32(area + 4);
    const uint32_t blocks = divuLo(ctx, used + align - 1, align);
    const uint32_t end = g.ld32(area) + start;
    const uint32_t rounded = blocks * align;
    const uint32_t next = rounded + base;
    if (end < next)
    {
        jal(rdram, ctx, runtime, 0x2FDD70u, {obj, 0x6B06B8u});
        ret(ctx, 0);
        return;
    }
    g.st32(area + 8, next);
    ret(ctx, rounded);
}
