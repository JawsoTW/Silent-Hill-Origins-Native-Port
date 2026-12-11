// 0x300600 IpuSkipBits (dec, n): after 0x300698, FDEC n (IPU_CMD 0x40000000 | n; +0x828 = 1 for a command other than 2/3/4 << 28),
// then IPU_TOP again (0x300308): +0x848 its word, +0x84C 32 bits left; returns the word
#include "decomp_d.h"

PS2X_DECOMP(0x300600, IpuSkipBits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const uint64_t n = reg64(ctx, 5);
    const Frame frame(ctx, 0x30);
    jal(rdram, ctx, runtime, 0x300698u);
    const uint64_t cmd = n | 0x40000000u;
    const uint64_t kind = cmd & 0xFFFFFFFFF0000000ull;
    g.st32(0x10002000u, static_cast<uint32_t>(cmd));
    g.st32(dec + 0x82C, static_cast<uint32_t>(kind));
    g.st32(dec + 0x828, kind == 0x20000000u || kind == 0x30000000u || kind == 0x40000000u ? 0 : 1);
    jal(rdram, ctx, runtime, 0x300308u, {dec});
    const uint32_t top = reg(ctx, 2);
    g.st32(dec + 0x84C, 0x20);
    g.st32(dec + 0x848, top);
    ret(ctx, top);
}
