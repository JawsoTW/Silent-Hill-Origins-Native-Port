// 0x1F8560 GetStatic_701A30(): the first call (guard word 0x701A40 still 0) sets the guard to 1, clears the 0x10
// bytes at 0x701A30 (memset, 0x3124F4) and sets its +4 to 0x701A48. Returns 0x701A30.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F8560, GetStatic_701A30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = 0x701A30u;
    setReg(ctx, 3, 0x700000u);
    if (ld32(rdram, 0x701A40u) != 0)
    {
        ret(ctx, obj);
        return;
    }
    st32(rdram, 0x701A40u, 1);
    call(rdram, ctx, runtime, 0x3124F4u, {obj, 0u, 0x10u});
    st32(rdram, obj + 4u, 0x701A48u);
    setReg(ctx, 3, 0x701A48u);
    ret(ctx, obj);
}
