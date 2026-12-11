// 0x1D2CC0 EnsureObject339B5C(): if there is no object at 0x339B5C, it becomes 0x1D5C00(0x2023C0(0xA0, 2)) (allocates
// 0xA0 bytes and builds one); then the word at 0x339B60 = 0. v0 is left as 0x340000 (as the game's code leaves it).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D2CC0, EnsureObject339B5C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x339B5Cu) == 0)
    {
        call(rdram, ctx, runtime, 0x2023C0u, {0xA0u, 2u});
        setReg64(ctx, 4, reg64(ctx, 2));
        const uint32_t obj = call(rdram, ctx, runtime, 0x1D5C00u);
        g.st32(0x339B5Cu, obj);
    }
    g.st32(0x339B60u, 0);
    ret(ctx, 0x340000u);
}
