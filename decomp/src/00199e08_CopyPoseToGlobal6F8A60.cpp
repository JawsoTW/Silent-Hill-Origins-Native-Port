// 0x199E08 CopyPoseToGlobal6F8A60(unused, p): nothing when p->+4 is 0 (returns 0); else s =
// 0x226528((((p->+4)->+0xC)->+4);
// then, each time through Global6F8A60 (0x1D9918) (a0 left as the game leaves it): its +0x40 = s->+0x30 (12 bytes),
// its +0x88 |= 1, +0x58 = s->+0x10, +0x64 = s->+0x20, +0x70 = s->+0, and +0x88 |= 0xC; returns the last
// Global6F8A60
#include "ps2x_decomp.h"

PS2X_DECOMP(0x199E08, CopyPoseToGlobal6F8A60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1);
    const uint32_t owner = g.ld32(p + 4);
    if (owner == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t s = call(rdram, ctx, runtime, 0x226528u, {g.ld32(g.ld32(owner + 0xC) + 4)});
    auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t xy = g.ldu64(from);
        const uint32_t z = g.ld32(from + 8);
        setReg(ctx, 4, z); // a0 holds the last word copied, as the game leaves it
        g.stu64(to, xy);
        g.st32(to + 8, z);
    };
    uint32_t gl = call(rdram, ctx, runtime, 0x1D9918u);
    copy12(gl + 0x40, s + 0x30);
    gl = call(rdram, ctx, runtime, 0x1D9918u);
    g.st32(gl + 0x88, g.ld32(gl + 0x88) | 1u);
    gl = call(rdram, ctx, runtime, 0x1D9918u);
    copy12(gl + 0x58, s + 0x10);
    gl = call(rdram, ctx, runtime, 0x1D9918u);
    copy12(gl + 0x64, s + 0x20);
    gl = call(rdram, ctx, runtime, 0x1D9918u);
    copy12(gl + 0x70, s + 0);
    gl = call(rdram, ctx, runtime, 0x1D9918u);
    g.st32(gl + 0x88, g.ld32(gl + 0x88) | 0xCu);
    retVoid(ctx);
}
