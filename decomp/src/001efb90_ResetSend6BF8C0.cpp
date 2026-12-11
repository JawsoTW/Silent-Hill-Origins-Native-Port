// 0x1EFB90 ResetSend6BF8C0(obj): if obj+0x48 is set: when the object at 0x6BF8C0 is not the one at 0x701A70 and its
// first word is set, 0x1FF460(&{it, 0}, it) with the record on the stack (0x30-byte frame: return address at +0x10,
// s0 at +0x20); obj+0x48 = 0. Then obj+0x4C = 1, the float at obj+0x1C = 1.0, obj+0x10 = 0. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EFB90, ResetSend6BF8C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x30);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x20), s0[0]);
    g.st64(f.at(0x28), s0[1]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t pending = g.ld32(obj + 0x48u);
    setReg(ctx, 2, pending);
    if (pending != 0)
    {
        const uint32_t target = g.ld32(0x6BF8C0u);
        const uint32_t none = g.ld32(0x701A70u);
        setReg(ctx, 5, target);
        setReg(ctx, 3, none);
        setReg(ctx, 4, 0x700000u);
        if (target != none)
        {
            const uint32_t first = g.ld32(target);
            setReg(ctx, 2, first);
            setReg(ctx, 4, f.at(0));
            if (first != 0)
            {
                g.st32(f.at(0), target);
                g.st32(f.at(4), 0);
                call(rdram, ctx, runtime, 0x1FF460u);
            }
        }
        g.st32(obj + 0x48u, 0);
    }
    ctx->f[0] = 1.0f;
    setReg(ctx, 1, 0x3F800000u);
    g.st32(obj + 0x4Cu, 1);
    g.st32(obj + 0x1Cu, 0x3F800000u);
    g.st32(obj + 0x10u, 0);
    ret(ctx, 1);
}
