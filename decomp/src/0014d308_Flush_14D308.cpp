// 0x14D308 Flush_14D308(obj): unless the object at *0x339168 has +0x150 == 0x1B (then the 24 bytes at
// obj + 8 are copied to obj + 0x38), func_14C950 (0x14C950)(obj, obj + 8); either way the 0x18 bytes at obj + 8 are
// cleared (memset 0x3124F4)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14D308, Flush_14D308, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(g.ld32(0x339168u) + 0x150) != 0x1B)
        call(rdram, ctx, runtime, 0x14C950u, {obj, obj + 8});
    else
    {
        const uint64_t a = g.ldu64(obj + 8), b = g.ldu64(obj + 0x10), c = g.ldu64(obj + 0x18);
        g.stu64(obj + 0x38, a);
        g.stu64(obj + 0x40, b);
        g.stu64(obj + 0x48, c);
    }
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 8, 0, 0x18});
    retVoid(ctx);
}
