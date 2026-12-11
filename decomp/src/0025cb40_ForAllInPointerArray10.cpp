// 0x25CB40 ForAllInPointerArray10(object, callBack, data): calls callBack(entry, data) for each entry of the
// object's pointer array (array +0x10, count +0x14) in order, stopping when it returns NULL (the count is read
// once, the array pointer again for each entry). Returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25CB40, ForAllInPointerArray10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    const uint32_t entries = static_cast<uint32_t>(object) + 0x10u;
    const int32_t count = static_cast<int32_t>(g.ld32(static_cast<uint32_t>(object) + 0x14u));
    for (int32_t i = 0; i < count; ++i)
    {
        setReg(ctx, 4, g.ld32(g.ld32(entries) + 4u * static_cast<uint32_t>(i)));
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        if (reg64(ctx, 2) == 0)
            break;
    }
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
