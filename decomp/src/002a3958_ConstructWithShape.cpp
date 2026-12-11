// 0x2A3958 ConstructWithShape (obj, def): 0x29F020(obj, 0x313338(def)) (the base constructor), then obj->+0x58 = def, obj->+0x50 = the
// vtable 0x6AE1E8 and 0x29F378(obj, 0, 0); returns obj (the rest of the code is exception clean-up the normal path never reaches)
#include "decomp_d.h"

PS2X_DECOMP(0x2A3958, ConstructWithShape, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), def64 = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg64(ctx, 4, def64);
    jal(rdram, ctx, runtime, 0x313338u);
    setReg64(ctx, 5, reg64(ctx, 2));
    setReg64(ctx, 4, obj64);
    jal(rdram, ctx, runtime, 0x29F020u);
    g.st32(obj + 0x58, static_cast<uint32_t>(def64));
    g.st32(obj + 0x50, 0x6AE1E8u);
    setReg64(ctx, 4, obj64);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0);
    jal(rdram, ctx, runtime, 0x29F378u);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
