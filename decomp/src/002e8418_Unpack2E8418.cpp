// 0x2E8418 Unpack2E8418 (fmt, src, dst): blocks = fmt->+8 / (channels * 0x24), channels = the byte at fmt+0xD (a 0 count
// divides by zero: break 7); 1 channel: 0x2E8550(src, dst, blocks), 2 channels: 0x2E7C18(src, dst, blocks), their
// result returned; any other count returns 2
#include "decomp_d.h"

PS2X_DECOMP(0x2E8418, Unpack2E8418, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fmt = arg(ctx, 0), src = arg(ctx, 1), dst = arg(ctx, 2);
    const uint32_t ch = g.ld8(fmt + 0xD);
    const uint32_t blocks = divuLo(ctx, g.ld32(fmt + 8), ch * 0x24u);
    if (ch == 0)
        divZeroBreak(rdram, ctx, runtime);
    if (ch == 1)
    {
        jal(rdram, ctx, runtime, 0x2E8550u, {src, dst, blocks});
        retVoid(ctx);
        return;
    }
    if (ch == 2)
    {
        jal(rdram, ctx, runtime, 0x2E7C18u, {src, dst, blocks});
        retVoid(ctx);
        return;
    }
    ret(ctx, 2);
}
