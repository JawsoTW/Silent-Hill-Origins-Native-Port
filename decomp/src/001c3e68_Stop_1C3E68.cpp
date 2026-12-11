// 0x1C3E68 Stop_1C3E68(obj): calls the virtual at slot +0x40/+0x44 of the vtable at +0x258 (this adjusted by the
// halfword at +0x40), then the base 0x1AF170(obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C3E68, Stop_1C3E68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t vtable = g.ld32(obj + 0x258u);
    const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x40u));
    const uint32_t method = g.ld32(vtable + 0x44u);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + static_cast<uint32_t>(adjust)});
    call(rdram, ctx, runtime, 0x1AF170u, {obj});
    retVoid(ctx);
}
