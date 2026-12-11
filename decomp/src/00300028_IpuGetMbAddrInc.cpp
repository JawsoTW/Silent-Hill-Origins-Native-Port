// 0x300028 IpuGetMbAddrInc (dec): the macroblock address increment by IPU VDEC (0x30000000) and 0x300308, summed over escapes
// (code 0x23 adds 0x21; stuffing 0x22 adds nothing) until an ordinary code; IPU_TOP's word and the bits left in it are
// kept (+0x848 / +0x84C) and +0x12C = "VDEC gave 0"; for 0 an 11-bit peek (0x300570): 0xF (stuffing) is skipped
// (0x3006D0(dec, 11)) when +0x858 is set, else the error 0x2FDDC8(dec, 0x6B08E0, 0) and 1
#include "decomp_d.h"

PS2X_DECOMP(0x300028, IpuGetMbAddrInc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    uint32_t total = 0;
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x300698u, {dec});
        g.st32(0x10002000u, 0x30000000u);
        g.st32(dec + 0x82C, 0x30000000u);
        g.st32(dec + 0x828, 0);
        jal(rdram, ctx, runtime, 0x300308u, {dec});
        const uint64_t result = reg64(ctx, 2);
        const uint32_t bp = g.ld32(0x10002020u);
        const uint64_t top = g.ld64(0x10002030u);
        setReg(ctx, 5, bp);
        setReg64(ctx, 6, result);
        g.st32(dec + 0x848, static_cast<uint32_t>(top));
        // PS2RECOMP-QUIRK: bgez / bgezl on this 64-bit register test only its low 32 bits here; the real EE tests all 64
        if (static_cast<int32_t>(top) >= 0)
            g.st32(dec + 0x84C, 0x20);
        else
            g.st32(dec + 0x84C, (0x20 - (bp & 0x1F)) & 0x1F);
        const int32_t code = static_cast<int16_t>(result & 0xFFFF);
        g.st32(dec + 0x12C, static_cast<uint32_t>(result) == 0);
        if (code == 0x22)
            continue;
        if (code == 0x23)
        {
            total += 0x21;
            continue;
        }
        if (code != 0)
        {
            ret(ctx, total + code);
            return;
        }
        jal(rdram, ctx, runtime, 0x300570u, {dec, 0xB});
        const uint64_t peek = reg64(ctx, 2);
        if (g.ld32(dec + 0x858) != 0 && peek == 0xF)
        {
            jal(rdram, ctx, runtime, 0x3006D0u, {dec, 0xB});
            continue;
        }
        jal(rdram, ctx, runtime, 0x2FDDC8u, {dec, 0x6B08E0u, 0});
        g.st32(dec + 0x12C, 1);
        ret(ctx, 1);
        return;
    }
}
