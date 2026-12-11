// 0x12BD08 AttachBody_12BD08(obj): a method (vtables 0x68B884, 0x68CC14, 0x68D224; funcs2 starts it 2 words early, a
// dead tail): attaches the body +0x40 (Attach_126C58) and sets the item flag 3 on its model +0xC40
// (CallCall2B7CE8IdThenSetItemFlag2ACEE0_1472B8) when it has one.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12BD08, AttachBody_12BD08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t body = arg(ctx, 0) + 0x40;
    const Frame frame(ctx, 0x20);
    call(rdram, ctx, runtime, 0x126C58u, {body});
    const uint32_t model = g.ld32(body + 0xC00);
    if (model != 0)
        call(rdram, ctx, runtime, 0x1472B8u, {model, 3});
    retVoid(ctx);
}
