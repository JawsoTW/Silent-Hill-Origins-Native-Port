// 0x189C48 Destruct_189C48(obj, flags): puts back the vtables 0x698D18 (+0x7C), 0x698D38 (+0x74) and 0x698D80
// (+0x30), releases the two links +0xC4 and +0xD0 from the list +0x78 (ReleaseRef (0x1FEC30), func_1FEB08 (0x1FEB08)),
// destroys the 12-byte members +0xCC and +0xC0 from the back (DeletingDtor_1FEFB0 (0x1FEFB0)(member + 4, 2)) and ends in func_189208 (0x189208)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x189C48, Destruct_189C48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x50);
    g.st32(obj + 0x7C, 0x698D18u);
    g.st32(obj + 0x74, 0x698D38u);
    g.st32(obj + 0x30, 0x698D80u);
    for (uint32_t link = obj + 0xC4, i = 0; i < 2; ++i, link += 0xC)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x78, link});
        call(rdram, ctx, runtime, 0x1FEB08u, {link});
    }
    // The member array starts at obj + 0xC0; the game skips it when that address is 0.
    if (obj + 0xC0 != 0)
    {
        for (uint32_t member = obj + 0xCC; member != obj + 0xB4; member -= 0xC)
            call(rdram, ctx, runtime, 0x1FEFB0u, {member + 4, 2});
    }
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x189208u);
    retVoid(ctx);
}
