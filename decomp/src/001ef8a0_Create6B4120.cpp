// 0x1EF8A0 Create6B4120(): obj = 0x1EF948(0x2023C0(0x50, 2)) (allocates 0x50 bytes and builds the object), stored
// at 0x6B4120; then 0x1F0B88().
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EF8A0, Create6B4120, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x2023C0u, {0x50u, 2u});
    setReg64(ctx, 4, reg64(ctx, 2));
    const uint32_t obj = call(rdram, ctx, runtime, 0x1EF948u);
    g.st32(0x6B4120u, obj);
    call(rdram, ctx, runtime, 0x1F0B88u);
    retVoid(ctx);
}
