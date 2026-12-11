// 0x2EE1B0 SplitBitsCall2EE1F0 (obj, p): n = obj->+8 (byte), w = *p: returns 0x2EE1F0(obj, w & low n bits, w >> n with those
// bits cleared, 0) (shift counts use the low 5 bits, as the EE's sllv / srlv)
#include "decomp_d.h"

PS2X_DECOMP(0x2EE1B0, SplitBitsCall2EE1F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t n = g.ld8(obj + 8), w = g.ld32(p);
    const uint32_t mask = (1u << (n & 31)) - 1u;
    jal(rdram, ctx, runtime, 0x2EE1F0u, {obj, w & mask, (w & ~mask) >> (n & 31), 0u});
    retVoid(ctx);
}
