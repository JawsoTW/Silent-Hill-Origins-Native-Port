// 0x192870 Construct_192870(obj): base constructor Construct_13C168 (0x13C168), vtables 0x699928 (+0x3C) / 0x6998E0
// (+0x34), clears its 25 refs +0x74..+0x134 (ClearRef 0x1FEF98), the two blocks +0x140 / +0x154 (CallMemset_1943A8
// 0x1943A8) and sets the rest up (func_192990 (0x192990)(obj)). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x192870, Construct_192870, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x699928u);
    g.st32(obj + 0x34, 0x6998E0u);
    setReg(ctx, 3, 0x699928u);
    setReg(ctx, 2, 0x6998E0u);
    for (uint32_t ref = obj + 0x74; ref <= obj + 0x134; ref += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    call(rdram, ctx, runtime, 0x1943A8u, {obj + 0x140});
    call(rdram, ctx, runtime, 0x1943A8u, {obj + 0x154});
    call(rdram, ctx, runtime, 0x192990u, {obj});
    ret(ctx, obj);
}
