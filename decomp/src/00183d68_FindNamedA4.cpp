// 0x183D68 FindNamedA4(obj, key): found = FindByKey16 (0x2018F0)(key, buf, 0, buf + 4) with buf on the
// stack; 0 when not found or StrEqual (0x197160)(0x697FB8, buf->+0) is 0 (all 64 bits); else obj->+0xA4 =
// found->+0x18 and returns it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x183D68, FindNamedA4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), key = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t found = call(rdram, ctx, runtime, 0x2018F0u, {key, frame.at(0), 0, frame.at(4)});
    const uint32_t name = g.ld32(frame.at(0));
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x197160u, {0x697FB8u, name});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t v = g.ld32(found + 0x18);
    g.st32(obj + 0xA4, v);
    ret(ctx, v);
}
