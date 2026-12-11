// 0x263338 EnsureArrayForSkin(obj): like 0x2632B0, for the object at obj +0x18: when that object's +0x54 object
// is set and its count +0x18 is at least 2, makes sure the word array in obj's plugin data (offset at gp-0x6EB8)
// has as many entries as halfword +4 of the +0x54 object (0x264E90 ResizeWordArray when missing or different) and
// returns obj, or NULL when the array pointer is then NULL. Otherwise clears the array pointer and returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x263338, EnsureArrayForSkin, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    const uint32_t inner = g.ld32(o + 0x18);
    const uint32_t source = g.ld32(inner + 0x54);
    setReg(ctx, 4, inner);
    if (source == 0 || static_cast<int32_t>(g.ld32(inner + 0x18)) < 2)
    {
        g.st32(o + g.ld32(reg(ctx, 28) - 0x6EB8u), 0);
        setReg(ctx, 3, source);
        setReg64(ctx, 2, obj);
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x6EB8u);
    const uint32_t holder = o + offset;
    setReg(ctx, 5, holder);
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
        setReg(ctx, 6, offset);
        result = call(rdram, ctx, runtime, 0x264E90u, {holder, g.ld16(g.ld32(inner + 0x54) + 4)});
    }
    if (g.ld32(result) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
