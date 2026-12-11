// 0x1D6900 Dtor6A13C0(obj, flags): destructor: obj+0x7C = 0x6A13C0, obj+0x74 = 0x6A13E0, obj+0x30 = 0x6A1428 (its
// tables); 0x188438(obj, flags, 0x6A1428); if obj+0x84 is set, 0x202350(it) (frees it); 0x13C210(obj+0x40, 0); then
// 0x188358(obj, flags) (the base class).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D6900, Dtor6A13C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg(ctx, 2, 0x6A13C0u);
    setReg(ctx, 3, 0x6A13E0u);
    setReg(ctx, 6, 0x6A1428u);
    g.st32(obj + 0x7Cu, 0x6A13C0u);
    g.st32(obj + 0x74u, 0x6A13E0u);
    g.st32(obj + 0x30u, 0x6A1428u);
    call(rdram, ctx, runtime, 0x188438u);
    const uint32_t buf = g.ld32(obj + 0x84u);
    setReg(ctx, 4, buf);
    if (buf != 0)
        call(rdram, ctx, runtime, 0x202350u);
    call(rdram, ctx, runtime, 0x13C210u, {obj + 0x40u, 0u});
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x188358u);
    retVoid(ctx);
}
