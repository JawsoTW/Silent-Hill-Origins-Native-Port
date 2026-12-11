// 0x305E00 NewPair (obj, unused, &head): p = 0x3033E8(8); *head = p when it was 0; p = {obj, obj->+8}; returns obj->+8
#include "decomp_d.h"

PS2X_DECOMP(0x305E00, NewPair, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), head = arg(ctx, 2);
    const uint32_t p = jal(rdram, ctx, runtime, 0x3033E8u, {8u});
    if (g.ld32(head) == 0)
        g.st32(head, p);
    g.st32(p, obj);
    const uint32_t second = g.ld32(obj + 8);
    g.st32(p + 4, second);
    ret(ctx, second);
}
