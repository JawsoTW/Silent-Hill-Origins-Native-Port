// 0x1D69C0 SendPending6B46C8(): if the object at 0x6B46C8 is not the one at 0x701A70 and its first word is set,
// 0x1FF460(&{obj, &flag}, obj) with flag = 1 (both on the stack: 0x30-byte frame, the record at +0, flag at +0x10,
// return address at +0x20). Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D69C0, SendPending6B46C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    const uint32_t obj = g.ld32(0x6B46C8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 4, 1);
    setReg(ctx, 2, none);
    g.st64(f.at(0x20), reg64(ctx, 31));
    setReg(ctx, 3, f.at(0x10));
    g.st32(f.at(0x10), 1);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), f.at(0x10));
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    ret(ctx, 0);
}
