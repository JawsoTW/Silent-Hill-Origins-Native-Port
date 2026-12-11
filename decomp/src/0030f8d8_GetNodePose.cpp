// 0x30F8D8 GetNodePose (obj, rot, pos): node = obj->+0x40; brings it up to date first (0x30FE90) unless its flags +0x94 have bit 1;
// copies its 28 bytes at +0x74 to rot and 12 bytes at +0x68 to pos (any alignment); f0 = node+0x60
#include "decomp_d.h"

PS2X_DECOMP(0x30F8D8, GetNodePose, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = g.ld32(arg(ctx, 0) + 0x40), rot = arg(ctx, 1), pos = arg(ctx, 2);
    if ((g.ld32(node + 0x94) & 2) == 0)
        jal(rdram, ctx, runtime, 0x30FE90u, {node});
    const uint64_t r0 = g.ldu64(node + 0x74), r1 = g.ldu64(node + 0x7C), r2 = g.ldu64(node + 0x84);
    const uint32_t r3 = g.ld32(node + 0x8C);
    g.stu64(rot, r0);
    g.stu64(rot + 8, r1);
    g.stu64(rot + 0x10, r2);
    g.st32(rot + 0x18, r3);
    const uint64_t p0 = g.ldu64(node + 0x68);
    const uint32_t p1 = g.ld32(node + 0x70);
    g.stu64(pos, p0);
    g.st32(pos + 8, p1);
    ctx->f[0] = g.ldf(node + 0x60);
    // the registers the copy went through, as the game leaves them
    setReg64(ctx, 2, p0);
    setReg(ctx, 3, p1);
    setReg64(ctx, 4, r2);
    setReg(ctx, 5, r3);
    retVoid(ctx);
}
