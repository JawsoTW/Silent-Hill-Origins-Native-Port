// 0x2AD2E0 IfBitSetCall2B7C48 (obj, item, r): if bit item->+0x20 (16-bit) is set in the bit array obj->+0x68:
// 0x2B7C48(obj->+0, that number) and returns r; else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2AD2E0, IfBitSetCall2B7C48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1), r = arg(ctx, 2);
    const uint32_t id = g.ld16(item + 0x20);
    if ((g.ld32((id >> 5) * 4 + g.ld32(obj + 0x68)) & (1u << (id & 31))) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2B7C48u, {g.ld32(obj), g.ld16(item + 0x20)});
    ret(ctx, r);
}
