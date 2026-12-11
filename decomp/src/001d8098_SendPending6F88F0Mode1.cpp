// 0x1D8098 SendPending6F88F0Mode1(): if the object at 0x6F88F0 is not the one at 0x701A70 and its first word is set,
// 0x1FF460(&{obj, 0}, obj) with the record on the stack (0x20-byte frame, return address at +0x10); then 0x339D8C =
// 1, 0x1D8718(1) and 0x1D7608(1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8098, SendPending6F88F0Mode1, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6F88F0u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 3, none);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            setReg(ctx, 4, f.at(0));
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    g.st32(0x339D8Cu, 1u);
    call(rdram, ctx, runtime, 0x1D8718u, {1u});
    call(rdram, ctx, runtime, 0x1D7608u, {1u});
    retVoid(ctx);
}
