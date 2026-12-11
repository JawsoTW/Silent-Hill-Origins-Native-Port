// 0x171AD8 ConstructWithVtables_171AD8(obj): func_170410 (0x170410)(obj) (the base class), then obj->+0x3C =
// 0x6956E0 and obj->+0x34 = 0x695700 (its two vtables); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x171AD8, ConstructWithVtables_171AD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x170410u);
    setReg(ctx, 3, 0x6956E0u);
    setReg(ctx, 4, 0x695700u);
    g.st32(static_cast<uint32_t>(obj) + 0x3C, 0x6956E0u);
    g.st32(static_cast<uint32_t>(obj) + 0x34, 0x695700u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
