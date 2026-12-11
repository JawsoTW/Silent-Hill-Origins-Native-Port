// 0x226810 RwFrameSetIdentity(frame) (RenderWare): the frame's modelling matrix (frame+0x10) becomes the identity,
// stored in the game's order, and its flags get rwMATRIXTYPEORTHONORMAL (3) and rwMATRIXINTERNALIDENTITY (0x20000);
// then 0x2264B8 RwFrameUpdateObjects(frame). Returns frame. f0 / f1 are left 0.0 / 1.0 as the game leaves them.
#include "ps2x_decomp.h"

namespace
{
    // RwMatrix: right +0, flags +0xC, up +0x10, at +0x20, pos +0x30
    enum : uint32_t
    {
        kRight = 0x0, kFlags = 0xC, kUp = 0x10, kAt = 0x20, kPos = 0x30
    };
}

PS2X_DECOMP(0x226810, RwFrameSetIdentity, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t frame = arg(ctx, 0);
    const uint32_t m = frame + 0x10; // frame->modelling
    g.stf(m + kAt + 8, 1.0f);
    g.stf(m + kUp + 4, 1.0f);
    g.stf(m + kRight + 0, 1.0f);
    g.stf(m + kUp + 0, 0.0f);
    g.stf(m + kRight + 8, 0.0f);
    g.stf(m + kRight + 4, 0.0f);
    g.stf(m + kAt + 4, 0.0f);
    g.stf(m + kAt + 0, 0.0f);
    g.stf(m + kUp + 8, 0.0f);
    g.stf(m + kPos + 4, 0.0f);
    g.stf(m + kPos + 8, 0.0f);
    g.stf(m + kPos + 0, 0.0f);
    g.st32(m + kFlags, g.ld32(m + kFlags) | 0x20003u);
    ctx->f[0] = 0.0f;
    ctx->f[1] = 1.0f;
    call(rdram, ctx, runtime, 0x2264B8u, {frame});
    ret(ctx, frame);
}
