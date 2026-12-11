// 0x25E7F8 AddChild(owner, obj): obj + (the offset at gp-0x79FC) = owner; then obj (links at +0x34 next / +0x38 back)
// goes at the front of the owner list at +0x3C when the byte at obj+1 is not negative, else (after 0x2264B8
// RwFrameUpdateObjects(frame) when that is set) at the front of the one at +0x34. Returns owner.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25E7F8, AddChild, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), obj = arg(ctx, 1);
    g.st32(obj + g.ld32(reg(ctx, 28) - 0x79FCu), owner);
    uint32_t list = owner + 0x3C;
    if (static_cast<int8_t>(g.ld8(obj + 1)) < 0)
    {
        if (const uint32_t o = g.ld32(obj + 4); o != 0)
            call(rdram, ctx, runtime, 0x2264B8u, {o});
        list = owner + 0x34;
    }
    const uint32_t head = g.ld32(list);
    g.st32(obj + 0x38, list);
    g.st32(obj + 0x34, head);
    g.st32(g.ld32(list) + 4, obj + 0x34);
    g.st32(list, obj + 0x34);
    ret(ctx, owner);
}
