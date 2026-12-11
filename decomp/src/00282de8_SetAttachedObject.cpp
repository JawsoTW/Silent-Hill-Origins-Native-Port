// 0x282DE8 SetAttachedObject(object, attached): the object keeps a pointer at the plugin offset in 0x67E6E8. If
// it already holds attached (all 64 bits, word sign-extended), returns object. Otherwise releases the old one
// (0x283940(object, attached)) if any, stores attached and, if that is not NULL, sets it up with 0x283380(object):
// returns object, or NULL if that fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x282DE8, SetAttachedObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kPluginOffset = 0x67E6E0u + 8u;
    const uint64_t object = reg64(ctx, 4), attached = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(object);
    const uint32_t old = g.ld32(o + g.ld32(kPluginOffset));
    setReg(ctx, 2, old);
    if (attached == reg64(ctx, 2))
    {
        setReg64(ctx, 2, object);
        ctx->pc = reg(ctx, 31);
        return;
    }
    if (old != 0)
        call(rdram, ctx, runtime, 0x283940u);
    g.st32(o + g.ld32(kPluginOffset), static_cast<uint32_t>(attached));
    if (attached == 0)
    {
        setReg64(ctx, 2, object);
        ctx->pc = reg(ctx, 31);
        return;
    }
    setReg64(ctx, 4, object);
    call(rdram, ctx, runtime, 0x283380u);
    setReg64(ctx, 3, reg64(ctx, 2));
    setReg64(ctx, 2, reg64(ctx, 2) == 0 ? 0 : object);
    ctx->pc = reg(ctx, 31);
}
