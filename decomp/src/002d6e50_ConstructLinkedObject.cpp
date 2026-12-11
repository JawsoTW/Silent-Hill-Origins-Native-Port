// 0x2D6E50 ConstructLinkedObject (obj, owner): obj->vtable = 0x684038, base setup 0x2ABA90(obj, 1, 0), SetRef4 (0x2D6EF8)(obj, owner), then
// the halfword +0xC = 1, +8 = 11, +0x30 = 0 and *obj->+0x10 = owner->+0x4C; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2D6E50, ConstructLinkedObject, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), owner = arg(ctx, 1);
    g.st32(obj, 0x684038u);
    jal(rdram, ctx, runtime, 0x2ABA90u, {obj, 1u, 0u});
    jal(rdram, ctx, runtime, 0x2D6EF8u, {obj, owner});
    g.st16(obj + 0xC, 1);
    const uint32_t value = g.ld32(owner + 0x4C);
    const uint32_t target = g.ld32(obj + 0x10);
    g.st32(obj + 8, 11);
    g.st32(obj + 0x30, 0);
    g.st32(target, value);
    ret(ctx, obj);
}
