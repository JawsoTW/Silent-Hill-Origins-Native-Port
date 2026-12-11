// 0x297438 DmaPutEnv297438(env): sceDmaPutEnv. env: +0 the stall source, +1 the stall drain, +2 the MFIFO drain
// (each < 10, else returns -1 / -2 / -3), +3 the release cycle (< 7, else -4; 0 = cycle stealing off), +4 / +6 PCR
// halves, +8 / +0xA SQWC halves, +0xC RBSR, +0x10 RBOR. Builds D_CTRL from the old one with the fields from the
// tables at 0x6AD7B8 / 0x6AD7C8 / 0x6AD7D8, writes D_CTRL, D_PCR, D_SQWC, D_RBSR, D_RBOR, and keeps a copy of the
// 0x14 bytes at 0x707BE0. Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x297438, DmaPutEnv297438, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t env = arg(ctx, 0);
    uint32_t ctrl = g.ld32(0x1000E000u);
    g.ld32(0x1000E020u); // the game reads the other registers too (unused)
    g.ld32(0x1000E030u);
    g.ld32(0x1000E050u);
    g.ld32(0x1000E040u);
    const uint8_t sts = g.ld8(env), std = g.ld8(env + 1u), mfd = g.ld8(env + 2u), rcyc = g.ld8(env + 3u);
    if (sts >= 10u)
        return ret(ctx, 0xFFFFFFFFu);
    if (std >= 10u)
        return ret(ctx, 0xFFFFFFFEu);
    if (mfd >= 10u)
        return ret(ctx, 0xFFFFFFFDu);
    if (rcyc >= 7u)
        return ret(ctx, 0xFFFFFFFCu);
    ctrl = (ctrl & 0xFFFFFFCFu) | static_cast<uint32_t>(g.ld8(0x6AD7B8u + sts)) << 4;
    ctrl = (ctrl & 0xFFFFFF3Fu) | static_cast<uint32_t>(g.ld8(0x6AD7C8u + std)) << 6;
    ctrl = (ctrl & 0xFFFFFFF3u) | static_cast<uint32_t>(g.ld8(0x6AD7D8u + mfd)) << 2;
    if (rcyc != 0)
        ctrl = ((ctrl | 2u) & 0xFFFFFCFFu) | static_cast<uint32_t>(rcyc - 1u) << 8;
    else
        ctrl &= 0xFFFFFFFDu;
    g.st32(0x1000E000u, ctrl);
    g.st32(0x1000E020u, static_cast<uint32_t>(g.ld16(env + 4u)) << 16 | g.ld16(env + 6u));
    g.st32(0x1000E030u, static_cast<uint32_t>(g.ld16(env + 0xAu)) << 16 | g.ld16(env + 8u));
    g.st32(0x1000E050u, g.ld32(env + 0xCu));
    g.st32(0x1000E040u, g.ld32(env + 0x10u));
    for (uint32_t o = 0; o < 0x14u; ++o)
        g.st8(0x707BE0u + o, g.ld8(env + o));
    return ret(ctx, 0);
}
