// 0x1D6858 New1D68A8Plus44(arg): obj = 0x1D68A8(0x2023C0(0x90, 2), arg) (allocates 0x90 bytes and builds the
// object); returns obj + 0x44, or 0 when obj is 0 (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D6858, New1D68A8Plus44, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t a = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x2023C0u, {0x90u, 2u});
    setReg64(ctx, 5, a);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1D68A8u);
    const uint64_t obj = reg64(ctx, 2);
    setReg64(ctx, 2, obj == 0 ? 0u : sext(static_cast<uint32_t>(obj) + 0x44u));
    retVoid(ctx);
}
