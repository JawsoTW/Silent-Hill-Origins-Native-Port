// 0x28F2C0 SetObjectTexture(obj, texture): sets or clears flag 2 of obj->flags (+0x64) for whether there is a
// texture, takes a reference on the new one (refCount +0x54), destroys the old one (+0x68, 0x22ADD0
// RwTextureDestroy) when set and stores the new one. Returns obj (the whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28F2C0, SetObjectTexture, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), texture = arg(ctx, 1);
    if (reg64(ctx, 5) != 0)
    {
        g.st32(o + 0x64u, g.ld32(o + 0x64u) | 2u);
        const uint32_t refs = g.ld32(texture + 0x54u) + 1u;
        setReg(ctx, 3, refs);
        g.st32(texture + 0x54u, refs);
    }
    else
    {
        setReg(ctx, 3, 0xFFFFFFFDu);
        g.st32(o + 0x64u, g.ld32(o + 0x64u) & ~2u);
    }
    setReg(ctx, 2, g.ld32(o + 0x64u));
    const uint32_t old = g.ld32(o + 0x68u);
    setReg(ctx, 4, old);
    if (old != 0)
        call(rdram, ctx, runtime, 0x22ADD0u);
    g.st32(o + 0x68u, texture);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
