// 0x1A8860 SetTwoVec3sOrWarn(obj, v): if obj+0x10 is 0, 0x107A18(0x69B3C8) (a message); else copies the two vec3s at
// v (12 bytes each) to obj+0x30 and obj+0x40. v0 is left as the 8 bytes read last (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A8860, SetTwoVec3sOrWarn, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 1);
    if (g.ld32(obj + 0x10u) == 0)
    {
        call(rdram, ctx, runtime, 0x107A18u, {0x69B3C8u});
        return retVoid(ctx);
    }
    const uint64_t a = g.ldu64(v);
    const uint32_t aw = g.ld32(v + 8u);
    g.stu64(obj + 0x30u, a);
    g.st32(obj + 0x38u, aw);
    const uint64_t b = g.ldu64(v + 0xCu);
    const uint32_t bw = g.ld32(v + 0x14u);
    g.stu64(obj + 0x40u, b);
    g.st32(obj + 0x48u, bw);
    setReg64(ctx, 2, b);
    retVoid(ctx);
}
