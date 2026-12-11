// 0x2DDE98 SetBothFields (obj, a, value): 0 when 0x2DF588(obj, a) fails, else 0x2DF538(obj, value) and returns obj, or 0 when
// that fails
#include "decomp_d.h"

PS2X_DECOMP(0x2DDE98, SetBothFields, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 2);
    jal(rdram, ctx, runtime, 0x2DF588u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DF538u, {obj, value});
    ret(ctx, reg64(ctx, 2) == 0 ? 0u : obj);
}
