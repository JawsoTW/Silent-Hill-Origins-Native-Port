// 0x2A3B88 FlushStream (obj): -1 when 0x2A2E98(obj, start, end - start) fails (start / end at +0x10 / +0x14); 0 when bit 3 of
// obj->+0 is set; else -1 when 0x313228(obj->+0x58) (fflush) fails, 0 when it works
#include "decomp_d.h"

PS2X_DECOMP(0x2A3B88, FlushStream, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t start = g.ld32(obj + 0x10);
    jal(rdram, ctx, runtime, 0x2A2E98u, {obj, start, g.ld32(obj + 0x14) - start});
    if (reg64(ctx, 2) != 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if (g.ld32(obj) & 8u)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x313228u, {g.ld32(obj + 0x58)});
    ret(ctx, reg64(ctx, 2) != 0 ? 0xFFFFFFFFu : 0u);
}
