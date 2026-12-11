// 0x11D9D8 Construct_11D9D8(obj, x): a constructor: the base constructor func_111890 (0x111890)(obj, x, 1),
// vtables +0x3C = 0x68B548 and +0x34 = 0x68B568, the parts at +0x8C, +0xA4, +0xBC set up (func_11E9D8 (0x11E9D8)),
// +0xD4, +0xD8, +0xDC, +0x118, +0x11C, +0x128 = 0, then the messages 0x6B44F0, 0x6B44F8, 0x6B44E8, 0x6B4500,
// 0x6B4508 registered on obj + 0x38 (func_1FF260 (0x1FF260)(.., 0, 0x8000)); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11D9D8, Construct_11D9D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    call(rdram, ctx, runtime, 0x111890u, {o, arg(ctx, 1), 1});
    g.st32(o + 0x3C, 0x68B548u);
    g.st32(o + 0x34, 0x68B568u);
    for (const uint32_t at : {0x8Cu, 0xA4u, 0xBCu})
        call(rdram, ctx, runtime, 0x11E9D8u, {o + at});
    for (const uint32_t at : {0xD8u, 0xD4u, 0xDCu, 0x118u, 0x11Cu, 0x128u})
        g.st32(o + at, 0);
    for (const uint32_t msg : {0x6B44F0u, 0x6B44F8u, 0x6B44E8u, 0x6B4500u, 0x6B4508u})
        call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, msg, 0, 0x8000});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
