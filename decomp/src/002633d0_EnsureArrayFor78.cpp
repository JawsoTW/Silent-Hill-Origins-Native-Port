// 0x2633D0 EnsureArrayFor78(obj): makes sure the word array in obj's plugin data (obj plus the offset at gp-0x6EBC)
// holds as many entries as the halfword +4 of the object at obj +0x78. With no object at +0x78 it just clears the
// array pointer. Otherwise it (re)allocates with 0x264E90 ResizeWordArray when the array is missing or its count
// differs. Returns obj, or NULL when the array pointer is then NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2633D0, EnsureArrayFor78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    const uint32_t source = g.ld32(o + 0x78);
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x6EBCu);
    const uint32_t holder = o + offset;
    if (source == 0)
    {
        g.st32(holder, 0);
        setReg64(ctx, 2, obj);
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t array = g.ld32(holder);
    bool resize = array == 0;
    if (!resize)
    {
        const uint32_t wanted = g.ld16(source + 4);
        setReg(ctx, 3, wanted);
        resize = g.ld32(array) != wanted;
    }
    uint32_t result = holder;
    if (resize)
    {
        setReg(ctx, 5, offset);
        result = call(rdram, ctx, runtime, 0x264E90u, {holder, g.ld16(g.ld32(o + 0x78) + 4)});
    }
    if (g.ld32(result) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
