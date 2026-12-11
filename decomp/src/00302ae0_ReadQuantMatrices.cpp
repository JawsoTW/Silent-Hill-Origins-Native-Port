// 0x302AE0 ReadQuantMatrices (dec): the number of matrices: with +0x14C set, 1 unless +0x194 is set (then 3 when +0x188 is set, else 2); without,
// 1 unless the mode (+0x184) is 3 (then 3 when +0x194 is set, else 2); for each: +0x19C[i] = 16 bits, 1 marker bit,
// +0x1A8[i] = 16 bits, 1 marker bit (0x300488 reads n bits)
#include "decomp_d.h"

PS2X_DECOMP(0x302AE0, ReadQuantMatrices, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t dec = arg(ctx, 0);
    int32_t count;
    if (g.ld32(dec + 0x14C) != 0)
        count = g.ld32(dec + 0x194) == 0 ? 1 : (g.ld32(dec + 0x188) != 0 ? 3 : 2);
    else
    {
        const uint32_t mode = g.ld32(dec + 0x184);
        count = mode != 3 ? 1 : (g.ld32(dec + 0x194) != 0 ? 3 : 2);
    }
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t a = jal(rdram, ctx, runtime, 0x300488u, {dec, 16u});
        g.st32(dec + 0x19C + static_cast<uint32_t>(i) * 4, a);
        jal(rdram, ctx, runtime, 0x300488u, {dec, 1u});
        const uint32_t b = jal(rdram, ctx, runtime, 0x300488u, {dec, 16u});
        g.st32(dec + 0x1A8 + static_cast<uint32_t>(i) * 4, b);
        jal(rdram, ctx, runtime, 0x300488u, {dec, 1u});
    }
    retVoid(ctx);
}
