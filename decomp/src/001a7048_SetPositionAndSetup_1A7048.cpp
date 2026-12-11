// 0x1A7048 SetPositionAndSetup_1A7048(self, a1, pos): copies the 12-byte position pos to self+0x70 (an unaligned
// 8-byte copy and a word) and goes on to Setup_1A91B0 with the same arguments.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A7048, SetPositionAndSetup_1A7048, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0), pos = arg(ctx, 2);
    setReg64(ctx, 3, reg64(ctx, 4));
    setReg64(ctx, 2, reg64(ctx, 6));
    const uint64_t xy = g.ldu64(pos);
    const uint32_t z = g.ld32(pos + 8u);
    setReg64(ctx, 7, xy);
    setReg(ctx, 8, z);
    g.stu64(self + 0x70u, xy);
    g.st32(self + 0x78u, z);
    call(rdram, ctx, runtime, 0x1A91B0u, {}); // Setup_1A91B0(self, a1, pos)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
