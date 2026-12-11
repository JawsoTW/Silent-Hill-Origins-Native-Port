// 0x2F8C40 SetupIpuOutput (dec): sets the IPU control's bit 23; output mode +0x87C 0: scratchpad buffers (+0x830 0x70003600, +0x5A0 /
// +0x5A4 0x70000000 / 0x70001800, +0x6E0 / +0x6E4 0x70001B00 / 0x70003300); 1: buffers inside dec as uncached addresses (+0x5A4
// +0x880, +0x6E4 +0xB80, +0x830 = dec + 0xE80, +0x5A0 / +0x6E0 = 0); both clear +0x820; another mode reports 0x6B0530 (0x2FDD70)
#include "decomp_d.h"

PS2X_DECOMP(0x2F8C40, SetupIpuOutput, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    g.st32(0x10002010u, (g.ld32(0x10002010u) & 0xFF7FFFFFu) | 0x800000u);
    const uint32_t mode = g.ld32(dec + 0x87C);
    if (mode == 0)
    {
        g.st32(dec + 0x830, 0x70003600u);
        g.st32(dec + 0x5A0, 0x70000000u);
        g.st32(dec + 0x5A4, 0x70001800u);
        g.st32(dec + 0x6E0, 0x70001B00u);
        g.st32(dec + 0x6E4, 0x70003300u);
        g.st32(dec + 0x820, 0);
        ret(ctx, 0x70003600u);
        return;
    }
    if (mode == 1)
    {
        const auto uncached = [](uint32_t a) { return (a & 0x0FFFFFFFu) | 0x30000000u; };
        g.st32(dec + 0x830, dec + 0xE80);
        g.st32(dec + 0x5A4, uncached(dec + 0x880));
        g.st32(dec + 0x6E4, uncached(dec + 0xB80));
        g.st32(dec + 0x820, 0);
        g.st32(dec + 0x5A0, 0);
        g.st32(dec + 0x6E0, 0);
        ret(ctx, dec + 0xE80);
        return;
    }
    setReg(ctx, 4, dec);
    setReg(ctx, 5, 0x6B0530u);
    setReg(ctx, 6, 0x800000u);
    setReg(ctx, 7, dec);
    tailJump(ctx, 0x2FDD70u);
}
