// 0x2E21A0 SetVector7C (obj, unused, v): copies the 12-byte vector v to obj + 0x7C; when obj->+0x48 is set, 0x2D9BE8(it, 1, 1, v);
// returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2E21A0, SetVector7C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 2);
    const uint64_t xy = g.ldu64(v);
    const uint32_t z = g.ld32(v + 8);
    g.stu64(obj + 0x7C, xy);
    g.st32(obj + 0x84, z);
    const uint32_t target = g.ld32(obj + 0x48);
    if (target != 0)
        jal(rdram, ctx, runtime, 0x2D9BE8u, {target, 1u, 1u, v});
    ret(ctx, obj);
}
