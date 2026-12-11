// 0x2BDEC0 CountDrawPasses (obj, x): from the material flags m = obj->+0x4C->+0x3C: one pass each for bits 3, 4, 5 and 0, one more when bits
// 1-2 are 1 or 2 and two when 3; plus 0x2BD540(obj) and 0x2BD918(obj, x)
#include "decomp_d.h"

PS2X_DECOMP(0x2BDEC0, CountDrawPasses, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), x = reg64(ctx, 5);
    const uint32_t m = g.ld32(g.ld32(static_cast<uint32_t>(obj64) + 0x4C) + 0x3C);
    uint32_t n = (m & 8) != 0 ? 1u : 0u;
    if ((m & 0x10) != 0)
        ++n;
    if ((m & 0x20) != 0)
        ++n;
    n += m & 1;
    const uint32_t blend = m & 6;
    if (blend == 2 || blend == 4)
        n += 1;
    else if (blend == 6)
        n += 2;
    // the game leaves a1 = m & 0x20 and a2 = m & 6 in the argument registers
    setReg64(ctx, 4, obj64);
    setReg(ctx, 5, m & 0x20);
    setReg(ctx, 6, blend);
    n += jal(rdram, ctx, runtime, 0x2BD540u);
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, x);
    n += jal(rdram, ctx, runtime, 0x2BD918u);
    ret(ctx, n);
}
