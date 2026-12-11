// 0x1D0F78 Resume1AFB78AndSend6B43B8(): 0x1AFB78(word at 0x339168, 1, 1); then if the object at 0x6B43B8 is not the
// one at 0x701A70 and its first word is set, 0x1FF460(&{obj, 0}, ...) with the record on the stack (0x20-byte frame,
// return address at +0x10); then 0x1D1018(...). Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D0F78, Resume1AFB78AndSend6B43B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 1u, 1u});
    const uint32_t obj = g.ld32(0x6B43B8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 3, obj);
    setReg(ctx, 2, none);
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
    call(rdram, ctx, runtime, 0x1D1018u);
    ret(ctx, 0);
}
