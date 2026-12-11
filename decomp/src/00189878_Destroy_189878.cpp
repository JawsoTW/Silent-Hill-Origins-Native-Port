// 0x189878 Destroy_189878(obj, flags): a destructor: vtables +0x3C = 0x698C88 and +0x34 = 0x698CA8,
// func_18A0A0 (0x18A0A0)(the object at 0x338ACC, obj), then the base destructor func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x189878, Destroy_189878, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x698C88u);
    g.st32(o + 0x34, 0x698CA8u);
    call(rdram, ctx, runtime, 0x18A0A0u, {g.ld32(0x338ACCu), o});
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
