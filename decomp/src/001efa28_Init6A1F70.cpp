// 0x1EFA28 Init6A1F70(obj, owner): obj+4 = 0x6A1F70 (its table); 0x1FEC30(obj, 0x6F8918); 0x1FEB08(0x6BF8B8);
// 0x1FEB08(0x6BF8C0); 0x1E4930(obj+8, 0); then 0x1FF188(obj, owner).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EFA28, Init6A1F70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), owner = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg(ctx, 2, 0x6A1F70u);
    g.st32(obj + 4u, 0x6A1F70u);
    setReg(ctx, 5, 0x6F8918u);
    call(rdram, ctx, runtime, 0x1FEC30u);
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BF8B8u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BF8C0u});
    call(rdram, ctx, runtime, 0x1E4930u, {obj + 8u, 0u});
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
