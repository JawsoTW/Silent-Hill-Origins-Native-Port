// 0x256C20 RpGeometryDestroy(geometry) (RenderWare): while other references are left (refCount at +0xE, a signed
// halfword, above 1) just drops one and returns 1. On the last one: destroys the geometry's +0x58 object when set
// (0x24CD58), drops the count and frees the geometry (0x255FF8), returning what that returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x256C20, RpGeometryDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t geometry = arg(ctx, 0);
    const int32_t left = static_cast<int16_t>(g.ld16(geometry + 0xEu)) - 1;
    if (left > 0)
    {
        g.st16(geometry + 0xEu, static_cast<uint16_t>(g.ld16(geometry + 0xEu) - 1u));
        setReg(ctx, 4, 1);
        return ret(ctx, 1);
    }
    const uint32_t extra = g.ld32(geometry + 0x58u);
    setReg(ctx, 4, extra);
    if (extra != 0)
        call(rdram, ctx, runtime, 0x24CD58u);
    g.st16(geometry + 0xEu, static_cast<uint16_t>(g.ld16(geometry + 0xEu) - 1u));
    call(rdram, ctx, runtime, 0x255FF8u, {geometry});
    setReg64(ctx, 4, reg64(ctx, 2));
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
