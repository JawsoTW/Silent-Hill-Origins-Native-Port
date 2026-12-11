// 0x300488 IpuGetBits (dec, n): after 0x300698, reloads IPU_TOP (FDEC 0, 0x300308) when +0x828 asks or fewer than n bits are
// left; then FDEC n (IPU_CMD 0x40000000 | n; +0x828 = 1 for a command other than 2/3/4 << 28), 32 bits left and
// IPU_TOP read again; returns the n bits it had
#include "decomp_d.h"

PS2X_DECOMP(0x300488, IpuGetBits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const uint64_t n = reg64(ctx, 5);
    const Frame frame(ctx, 0x30);
    jal(rdram, ctx, runtime, 0x300698u);
    if (g.ld32(dec + 0x828) != 0 || static_cast<int64_t>(sext(g.ld32(dec + 0x84C))) < static_cast<int64_t>(n))
    {
        g.st32(0x10002000u, 0x40000000u); // FDEC 0: reload IPU_TOP
        g.st32(dec + 0x828, 0);
        g.st32(dec + 0x82C, 0x40000000u);
        jal(rdram, ctx, runtime, 0x300308u, {dec});
        g.st32(dec + 0x848, reg(ctx, 2));
    }
    const uint64_t cmd = n | 0x40000000u;
    const uint64_t kind = cmd & 0xFFFFFFFFF0000000ull;
    g.st32(dec + 0x84C, 0x20);
    const uint32_t top = g.ld32(dec + 0x848);
    g.st32(0x10002000u, static_cast<uint32_t>(cmd));
    g.st32(dec + 0x82C, static_cast<uint32_t>(kind));
    const uint32_t bits = top >> ((0x20 - static_cast<uint32_t>(n)) & 31);
    g.st32(dec + 0x828, kind == 0x20000000u || kind == 0x30000000u || kind == 0x40000000u ? 0 : 1);
    setReg64(ctx, 5, cmd);
    setReg(ctx, 6, top);
    setReg64(ctx, 7, kind);
    setReg(ctx, 8, 0x40000000u);
    jal(rdram, ctx, runtime, 0x300308u, {dec});
    g.st32(dec + 0x848, reg(ctx, 2));
    ret(ctx, bits);
}
