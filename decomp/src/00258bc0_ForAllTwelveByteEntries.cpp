// 0x258BC0 ForAllTwelveByteEntries(object, callBack, data): the object holds count (halfword +4) entries of 12 bytes
// starting at object + 0x10 + the offset in +0xC. Calls callBack(entry, object, data) for each in order, stopping
// when it returns NULL. Returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x258BC0, ForAllTwelveByteEntries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    const uint32_t o = static_cast<uint32_t>(object);
    const uint32_t count = g.ld16(o + 4u);
    uint32_t entry = o + g.ld32(o + 0xCu) + 0x10u;
    setReg(ctx, 2, g.ld32(o + 0xCu) + 0x10u);
    setReg(ctx, 3, count);
    for (uint32_t i = 0; i < count; ++i, entry += 0xCu)
    {
        setReg(ctx, 4, entry);
        setReg64(ctx, 5, object);
        setReg64(ctx, 6, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        if (reg64(ctx, 2) == 0)
            break;
    }
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
