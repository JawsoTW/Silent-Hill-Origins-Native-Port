// 0x302060 ReadPictureHeader (dec): MPEG picture header (0x300488 reads n bits): temporal reference (10), type (3, +0x160), vbv delay (16); for P and B
// pictures full_pel / f_code forward (+0x164, +0x168), for B backward (+0x16C, +0x170); skips the extra information
// (0x302800(dec, 8) while a 1 bit comes), then the extensions (0x3025F8); the picture's frame number +0x1BC = +0x85C +
// the reference (+0x400 when the reference is negative and +0x864 was 0 for a non-B picture; +0x864 cleared for a non-B
// picture with a reference), and the highest one so far (+0x860) is kept and returned
#include "decomp_d.h"

PS2X_DECOMP(0x302060, ReadPictureHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t dec = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x300488u, {dec, 10u});
    const uint64_t ref = reg64(ctx, 2);
    g.st32(dec + 0x160, jal(rdram, ctx, runtime, 0x300488u, {dec, 3u}));
    jal(rdram, ctx, runtime, 0x300488u, {dec, 16u});
    uint32_t type = g.ld32(dec + 0x160);
    if (type - 2 < 2)
    {
        g.st32(dec + 0x164, jal(rdram, ctx, runtime, 0x300488u, {dec, 1u}));
        g.st32(dec + 0x168, jal(rdram, ctx, runtime, 0x300488u, {dec, 3u}));
        type = g.ld32(dec + 0x160);
    }
    if (type == 3)
    {
        g.st32(dec + 0x16C, jal(rdram, ctx, runtime, 0x300488u, {dec, 1u}));
        g.st32(dec + 0x170, jal(rdram, ctx, runtime, 0x300488u, {dec, 3u}));
    }
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x300488u, {dec, 1u});
        if (reg64(ctx, 2) == 0)
            break;
        jal(rdram, ctx, runtime, 0x302800u, {dec, 8u});
    }
    jal(rdram, ctx, runtime, 0x3025F8u, {dec});
    bool wrapped = false;
    if (g.ld32(dec + 0x160) != 3 && ref != 0)
    {
        // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(ref) >= 0)
            g.st32(dec + 0x864, 0);
        else
        {
            wrapped = g.ld32(dec + 0x864) == 0;
            g.st32(dec + 0x864, 0);
        }
    }
    const uint32_t frameNo = g.ld32(dec + 0x85C) + static_cast<uint32_t>(ref);
    g.st32(dec + 0x1BC, frameNo);
    if (wrapped)
        g.st32(dec + 0x1BC, frameNo + 0x400);
    uint32_t highest = g.ld32(dec + 0x860);
    const uint32_t now = g.ld32(dec + 0x1BC);
    if (static_cast<int32_t>(highest) < static_cast<int32_t>(now))
        highest = now;
    g.st32(dec + 0x860, highest);
    ret(ctx, highest);
}
