// 0x2E3468 ReadBuffer4C (obj, desc, offset, dst): copies desc->+8 bytes from obj->+0x4C + offset to dst (memcpy 0x1D7F70); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2E3468, ReadBuffer4C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t size = g.ld32(arg(ctx, 1) + 8);
    jal(rdram, ctx, runtime, 0x1D7F70u, {arg(ctx, 3), g.ld32(obj + 0x4C) + arg(ctx, 2), size});
    ret(ctx, obj);
}
