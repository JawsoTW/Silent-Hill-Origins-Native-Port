// 0x30FA28 GetNearestVertex (obj, a1, out): idx = the halfword 0x310030(obj->+0x40, a1, 0, &idx) leaves (f12 = the float at 0x6B3DE4; a
// 0x40-byte stack frame), then copies the 12-byte vertex idx of obj->+0x40->+4 to out; returns out
#include "decomp_d.h"

PS2X_DECOMP(0x30FA28, GetNearestVertex, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    const uint64_t out64 = reg64(ctx, 6);
    ctx->f[12] = g.ldf(0x6B3DE4u);
    jal(rdram, ctx, runtime, 0x310030u, {g.ld32(obj + 0x40), arg(ctx, 1), 0u, frame.at(0)});
    const uint32_t index = g.ld16(frame.at(0));
    const uint32_t vertex = index * 12 + g.ld32(g.ld32(obj + 0x40) + 4);
    const uint64_t xy = g.ldu64(vertex);
    const uint32_t z = g.ld32(vertex + 8);
    g.stu64(out, xy);
    g.st32(out + 8, z);
    setReg64(ctx, 2, out64);
    retVoid(ctx);
}
