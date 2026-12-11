// 0x1D68A8 Ctor6A13C0(obj, ...): constructor: 0x1882E8(obj, ...) (the base class), 0x13C168(obj + 0x40); then the
// tables obj+0x7C = 0x6A13C0, obj+0x74 = 0x6A13E0, obj+0x30 = 0x6A1428, and obj+0x84 = 0. Returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D68A8, Ctor6A13C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    call(rdram, ctx, runtime, 0x1882E8u);
    call(rdram, ctx, runtime, 0x13C168u, {obj + 0x40u});
    g.st32(obj + 0x7Cu, 0x6A13C0u);
    g.st32(obj + 0x74u, 0x6A13E0u);
    g.st32(obj + 0x30u, 0x6A1428u);
    g.st32(obj + 0x84u, 0);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
