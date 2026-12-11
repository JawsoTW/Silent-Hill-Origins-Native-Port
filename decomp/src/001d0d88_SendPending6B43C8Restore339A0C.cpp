// 0x1D0D88 SendPending6B43C8Restore339A0C(): an event handler. If the object at 0x6B43C8 is not the one at 0x701A70 and
// its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack; then it pushes the saved settings back:
// 0x17F790(word 0x339A0C), 0x17F7A0(word 0x339A10), 0x17F7B0(word 0x339A14), 0x17F6D0(float 0x339A18), 0x17F6F8(float
// 0x339A1C). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D0D88, SendPending6B43C8Restore339A0C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6B43C8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    setReg(ctx, 4, 0x700000u);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x17F790u, {g.ld32(0x339A0Cu)});
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x17F7A0u, {g.ld32(0x339A10u)});
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x17F7B0u, {g.ld32(0x339A14u)});
    setReg(ctx, 2, 0x340000u);
    ctx->f[12] = asFloat(g.ld32(0x339A18u));
    call(rdram, ctx, runtime, 0x17F6D0u);
    setReg(ctx, 2, 0x340000u);
    ctx->f[12] = asFloat(g.ld32(0x339A1Cu));
    call(rdram, ctx, runtime, 0x17F6F8u);
    ret(ctx, 1);
}
