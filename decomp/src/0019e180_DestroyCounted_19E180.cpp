// 0x19E180 DestroyCounted_19E180(obj, flags): a destructor: vtable +0x3C = 0x69AA68; takes obj->+0x24 (its
// size) off the count at obj->+0x38 +0xC and off the total at 0x5C0160; func_22ABB0 (0x22ABB0)(obj->+0x18); then the
// base destructor func_201658 (0x201658)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19E180, DestroyCounted_19E180, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x69AA68u);
    const uint32_t owner = g.ld32(o + 0x38), size = g.ld32(o + 0x24);
    g.st32(owner + 0xC, g.ld32(owner + 0xC) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 7, 0x5C0000u);
    setReg(ctx, 6, owner);
    call(rdram, ctx, runtime, 0x22ABB0u, {g.ld32(o + 0x18)});
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x201658u);
    retVoid(ctx);
}
