// 0x300570 IpuShowBits (dec, n): the next n bits without using them up: reloads IPU_TOP (0x300698, FDEC 0, 0x300308; 32 bits
// left) when +0x828 asks or fewer than n are left; returns the top n bits of +0x848
#include "decomp_d.h"

PS2X_DECOMP(0x300570, IpuShowBits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const uint64_t n = reg64(ctx, 5);
    const Frame frame(ctx, 0x30);
    if (g.ld32(dec + 0x828) != 0 || static_cast<int64_t>(sext(g.ld32(dec + 0x84C))) < static_cast<int64_t>(n))
    {
        jal(rdram, ctx, runtime, 0x300698u, {dec});
        g.st32(0x10002000u, 0x40000000u); // FDEC 0: reload IPU_TOP
        g.st32(dec + 0x828, 0);
        g.st32(dec + 0x82C, 0x40000000u);
        jal(rdram, ctx, runtime, 0x300308u, {dec});
        g.st32(dec + 0x848, reg(ctx, 2));
        g.st32(dec + 0x84C, 0x20);
    }
    ret(ctx, g.ld32(dec + 0x848) >> ((0u - static_cast<uint32_t>(n)) & 31));
}
