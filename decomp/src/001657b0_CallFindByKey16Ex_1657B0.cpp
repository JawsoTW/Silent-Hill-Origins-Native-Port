// 0x1657B0 CallFindByKey16Ex_1657B0(obj): FindByKey16 (0x2018F0)(*obj, buf, 0, buf + 4), then returns buf->+4
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1657B0, CallFindByKey16Ex_1657B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    const Frame frame(ctx, 0x20); // its stack frame (buffers the callees fill)
    call(rdram, ctx, runtime, 0x2018F0u, {g.ld32(obj), frame.at(0), 0, frame.at(4)});
    ret(ctx, g.ld32(frame.at(4)));
}
