// 0x2FA698 FinishDecode (obj): with dec = obj->+0x40: 0 unless dec->+4 and dec->+8 are set; reports 0x6B0708 (0x2FDD70(dec, ..., a2 = +0x128))
// when +0x130 is set, else finishes the picture (mode 3: 0x2F9FB8(dec, +0x1CC, n - 1, n - 1); others: 0x2FA278(dec, +0x1DC,
// +0x1EC, n - 1); n = +0x128); then obj->+8 = +0x128 - +0xC0, clears +0x130 and +4; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2FA698, FinishDecode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t dec = g.ld32(obj + 0x40);
    if (g.ld32(dec + 4) == 0 || g.ld32(dec + 8) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t n = g.ld32(dec + 0x128);
    if (g.ld32(dec + 0x130) != 0)
    {
        setReg(ctx, 6, n);
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0708u});
    }
    else if (g.ld32(dec + 0x184) == 3)
    {
        setReg(ctx, 7, n - 1);
        jal(rdram, ctx, runtime, 0x2F9FB8u, {dec, g.ld32(dec + 0x1CC), n - 1, n - 1});
    }
    else
        jal(rdram, ctx, runtime, 0x2FA278u, {dec, g.ld32(dec + 0x1DC), g.ld32(dec + 0x1EC), n - 1});
    const uint32_t done = g.ld32(dec + 0x128);
    const uint32_t start = g.ld32(dec + 0xC0);
    g.st32(dec + 0x130, 0);
    g.st32(obj + 8, done - start);
    g.st32(dec + 4, 0);
    ret(ctx, 1);
}
