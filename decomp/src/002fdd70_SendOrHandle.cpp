// 0x2FDD70 SendOrHandle (obj, x): when obj->+0x868 is set, obj != 0 and obj->+0xC is set: 0x2F99A8(that, &msg) with msg = {0, x}
// at the bottom of a 0x20-byte stack frame; else 0x2FDBF8(x)
#include "decomp_d.h"

PS2X_DECOMP(0x2FDD70, SendOrHandle, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t target = g.ld32(obj + 0x868);
    if (target != 0 && reg64(ctx, 4) != 0 && g.ld32(obj + 0xC) != 0)
    {
        g.st32(frame.at(4), x);
        g.st32(frame.at(0), 0);
        jal(rdram, ctx, runtime, 0x2F99A8u, {target, frame.at(0)});
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2FDBF8u, {x});
    retVoid(ctx);
}
