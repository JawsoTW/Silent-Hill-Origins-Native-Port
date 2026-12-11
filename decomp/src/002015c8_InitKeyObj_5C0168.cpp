// 0x2015C8 InitKeyObj_5C0168(obj): clears the fields, obj+0x3C = 0x6A3A00, obj+0xC = obj+0x28 & 0x3F; pushes obj on
// the front of the list at 0x5C0168 (obj+0 = old head, old head+4 = obj); 0x201770(obj); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2015C8, InitKeyObj_5C0168, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4);
    const uint32_t o = arg(ctx, 0);
    g.st32(o + 0x28u, 0);
    g.st32(o + 0x3Cu, 0x6A3A00u);
    g.st32(o, 0);
    g.st32(o + 4u, 0);
    g.st32(o + 0x10u, 0);
    g.st32(o + 0x14u, 0);
    g.st32(o + 0x20u, 0);
    g.st32(o + 0x34u, 0);
    g.st32(o + 0x2Cu, 0);
    g.st32(o + 0x30u, 0);
    g.st32(o + 0xCu, g.ld32(o + 0x28u) & 0x3Fu);
    const uint32_t head = g.ld32(0x5C0168u);
    if (head != 0)
    {
        g.st32(o, head);
        g.st32(g.ld32(0x5C0168u) + 4u, o);
    }
    g.st32(0x5C0168u, o);
    setReg64(ctx, 4, a0);
    call(rdram, ctx, runtime, 0x201770u);
    setReg64(ctx, 2, a0);
    retVoid(ctx);
}
