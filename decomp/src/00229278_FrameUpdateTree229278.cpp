// 0x229278 FrameUpdateTree229278(frame, flags) (RenderWare frame hierarchy update): for the frame and its siblings
// (+0x9C): flags |= the frame's dirty bits (+3); with bit 4 the world matrix (+0x50) is remade from the modelling
// matrix (+0x10) and the parent's world matrix (parent +4, +0x50; 0x24B670); each object on the frame's ring
// (+0x90, links 8 bytes into the object) has its sync callback (object +0x10) run; the dirty bits 0xC are cleared
// and the children (+0x98) are updated the same way with the flags.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x229278, FrameUpdateTree229278, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    const uint32_t flagsIn = arg(ctx, 1);
    for (uint32_t f = arg(ctx, 0); f != 0; f = g.ld32(f + 0x9Cu))
    {
        const uint32_t flags = flagsIn | g.ld8(f + 3u);
        if ((flags & 4u) != 0)
            call(rdram, ctx, runtime, 0x24B670u, {f + 0x50u, f + 0x10u, g.ld32(f + 4u) + 0x50u});
        const uint32_t ring = f + 0x90u;
        for (uint32_t link = g.ld32(ring); link != ring; link = g.ld32(link))
            call(rdram, ctx, runtime, g.ld32(link - 8u + 0x10u), {link - 8u});
        const uint32_t cleared = g.ld8(f + 3u) & 0xF3u;
        g.st8(f + 3u, static_cast<uint8_t>(cleared));
        setReg(ctx, 2, cleared); // a NULL child returns this v0 untouched
        call(rdram, ctx, runtime, 0x229278u, {g.ld32(f + 0x98u), flags});
    }
    ctx->pc = reg(ctx, 31);
}
