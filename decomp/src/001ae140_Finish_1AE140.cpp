// 0x1AE140 Finish_1AE140(obj, run): only in states 1 and 2 (+0x10). With run: +0x1C = +0x10 = 0 and, while +0xBC is
// set, the sound of entry +0xC0 (0x1C-byte entries at +0x54) plays (0x1FF460 on {sound, 0}) unless it is the
// current one or empty. Without: the callback at +0xC4 runs with +0xC0 (when it and +0xBC are set) and the state
// becomes 3.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AE140, Finish_1AE140, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x30);
    uint64_t q[2];
    std::memcpy(q, &ctx->r[16], 16);
    g.st64(f.at(0x20u), q[0]); // the prologue's saves, which 0x1FF460 sees next to {sound, 0}
    g.st64(f.at(0x28u), q[1]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    const uint32_t okState = g.ld32(obj + 0x10u) - 1u < 2u ? 1u : 0u;
    setReg(ctx, 2, okState);
    if (!okState)
    {
        retVoid(ctx);
        return;
    }
    if (reg64(ctx, 5) == 0)
    {
        const uint32_t cb = g.ld32(obj + 0xC4u);
        setReg(ctx, 3, cb);
        if (cb != 0 && g.ld32(obj + 0xBCu) != 0)
            call(rdram, ctx, runtime, cb, {g.ld32(obj + 0xC0u)});
        g.st32(obj + 0x10u, 3);
        ret(ctx, 3);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0xBCu));
    g.st32(obj + 0x1Cu, 0);
    g.st32(obj + 0x10u, 0);
    if (g.ld32(obj + 0xBCu) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t entry = g.ld32(g.ld32(obj + 0xC0u) * 0x1Cu + obj + 0x54u);
    setReg(ctx, 2, entry);
    setReg(ctx, 3, 0x700000u);
    if (entry == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t sound = g.ld32(entry);
    setReg(ctx, 4, sound);
    setReg(ctx, 2, g.ld32(0x701A70u));
    if (sound == g.ld32(0x701A70u))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(sound));
    if (g.ld32(sound) == 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(f.at(0), sound);
    g.st32(f.at(4u), 0);
    call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
    retVoid(ctx);
}
