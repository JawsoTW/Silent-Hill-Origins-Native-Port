// 0x25E758 ForAllInPluginArray(obj, callBack, data): obj's plugin data (offset at gp-0x7A08) holds an array of
// pointers (+0) and its count (+8); calls callBack(entry, data) for each, stopping when it returns NULL. Returns
// obj (the whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25E758, ForAllInPluginArray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    const uint32_t plugin = static_cast<uint32_t>(obj) + g.ld32(reg(ctx, 28) - 0x7A08u);
    uint32_t count = g.ld32(plugin + 8u);
    uint32_t entry = g.ld32(plugin);
    while (count != 0)
    {
        setReg(ctx, 4, g.ld32(entry));
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        --count;
        if (reg64(ctx, 2) == 0)
            break;
        entry += 4;
    }
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
