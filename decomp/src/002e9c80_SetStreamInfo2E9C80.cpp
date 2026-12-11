// 0x2E9C80 SetStreamInfo2E9C80 (obj, src): no src: returns 0x2EDC80(obj + 0x2C0, 0). Else copies src's +4 +0x14 +0x18 +0x1C +0x20 into
// obj + 0x40 + the same, src->+0 into obj + 0x64 when src->+4 == 1 (strcpy), src->+0xC's 16 bytes into obj + 0x1E4
// (the +0xC pointer then = obj->+0x1040 + 0x1A4, or 0), src->+0x10's string into obj + 0x164 (pointer = obj->+0x1040
// + 0x124, or 0), then 0x2EDC80(obj + 0x2C0, src) and obj->+0x2C8 = obj->+0x1040, which it returns
#include "decomp_d.h"

PS2X_DECOMP(0x2E9C80, SetStreamInfo2E9C80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 1);
    if (src == 0)
    {
        jal(rdram, ctx, runtime, 0x2EDC80u, {obj + 0x2C0, 0u});
        retVoid(ctx);
        return;
    }
    const uint32_t d = obj + 0x40;
    g.st32(d + 4, g.ld32(src + 4));
    for (uint32_t o : {0x14u, 0x18u, 0x1Cu, 0x20u})
        g.st32(d + o, g.ld32(src + o));
    if (g.ld32(src + 4) == 1)
        jal(rdram, ctx, runtime, 0x3129C8u, {obj + 0x64, g.ld32(src)});
    if (const uint32_t id = g.ld32(src + 0xC))
    {
        const uint64_t lo = g.ldu64(id), hi = g.ldu64(id + 8);
        g.stu64(obj + 0x1E4, lo);
        g.stu64(obj + 0x1EC, hi);
        g.st32(d + 0xC, g.ld32(obj + 0x1040) + 0x1A4);
    }
    else
        g.st32(d + 0xC, 0);
    if (const uint32_t name = g.ld32(src + 0x10))
    {
        jal(rdram, ctx, runtime, 0x3129C8u, {d + 0x124, name});
        g.st32(d + 0x10, g.ld32(obj + 0x1040) + 0x124);
    }
    else
        g.st32(d + 0x10, 0);
    jal(rdram, ctx, runtime, 0x2EDC80u, {obj + 0x2C0, src});
    const uint32_t r = g.ld32(obj + 0x1040);
    g.st32(obj + 0x2C8, r);
    ret(ctx, r);
}
