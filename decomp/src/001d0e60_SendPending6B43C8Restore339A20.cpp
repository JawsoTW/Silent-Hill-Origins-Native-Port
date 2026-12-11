// 0x1D0E60 SendPending6B43C8Restore339A20(): an event handler. If the object at 0x6B43C8 is not the one at 0x701A70 and
// its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack; then it pushes the saved settings back:
// 0x17F7C0, 0x17F7D0, 0x17F820, 0x17F840 and 0x17F878 with the words at 0x339A20..0x339A30. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D0E60, SendPending6B43C8Restore339A20, ps2x_decomp::Calls)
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
    static const uint32_t setters[5] = {0x17F7C0u, 0x17F7D0u, 0x17F820u, 0x17F840u, 0x17F878u};
    for (uint32_t i = 0; i < 5; ++i)
    {
        setReg(ctx, 2, 0x340000u);
        call(rdram, ctx, runtime, setters[i], {g.ld32(0x339A20u + i * 4u)});
    }
    ret(ctx, 1);
}
