// 0x1D3270 OnEvent13Or14(obj, event): only for event kinds 13 and 14 (word at event+0; others return 0): calls the
// handler in the word at 0x339B78 (when set) with (obj, event) and returns what it gave (0 without one); for kind 13
// it also adds 1 to setting 5: 0x17E440(5, (float)((int)0x17E428(5) + 1)).
#include "upper_fpu.h"

PS2X_DECOMP(0x1D3270, OnEvent13Or14, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t event = arg(ctx, 1);
    if (g.ld32(event) - 0xDu >= 2u)
    {
        ret(ctx, 0);
        return;
    }
    uint64_t result = 0;
    const uint32_t fn = g.ld32(0x339B78u);
    setReg(ctx, 2, fn);
    if (fn != 0)
    {
        call(rdram, ctx, runtime, fn);
        result = reg64(ctx, 2);
    }
    const uint32_t kind = g.ld32(event);
    setReg(ctx, 3, kind);
    if (kind == 0xDu)
    {
        call(rdram, ctx, runtime, 0x17E428u, {5u});
        const int32_t level = cvtws(ctx->f[0]);
        ctx->f[1] = asFloat(static_cast<uint32_t>(level));
        setReg(ctx, 2, static_cast<uint32_t>(level + 1));
        ctx->f[12] = cvtsw(level + 1);
        call(rdram, ctx, runtime, 0x17E440u, {5u});
    }
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
