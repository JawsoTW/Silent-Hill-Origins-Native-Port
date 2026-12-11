// 0x1D0B40 SendPending6B43B8Then1AFB78_1D0B40(): an event handler. If the object at 0x6B43B8 is not the one at 0x701A70
// and its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack; then 0x1AFB78(word at 0x339168,
// 1, 1). Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D0B40, SendPending6B43B8Then1AFB78_1D0B40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6B43B8u);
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
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 1u, 1u});
    ret(ctx, 0);
}
