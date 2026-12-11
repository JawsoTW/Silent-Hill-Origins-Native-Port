// 0x11C0A0 Construct_11C0A0(obj, a1): func_111890 (0x111890)(obj, a1, 1) (the base class), then obj->+0x3C
// = 0x68B170 and obj->+0x34 = 0x68B190 (its two vtables); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11C0A0, Construct_11C0A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x111890u);
    setReg(ctx, 3, 0x68B170u);
    setReg(ctx, 4, 0x68B190u);
    g.st32(static_cast<uint32_t>(obj) + 0x3C, 0x68B170u);
    g.st32(static_cast<uint32_t>(obj) + 0x34, 0x68B190u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
