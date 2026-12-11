// 0x18A2A8 PickTwo_18A2A8(obj, out, name): goes through the list obj->+0x3C {entry, next} and writes up to two
// entries to out[]: without a name the ones QueryValue_1898D8 (0x1898D8)(entry) says yes to, with a name the ones
// whose name entry->+0x44 is the same ignoring case (StrEqualNoCase (0x1971A0)). Returns 1 when it found two.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18A2A8, PickTwo_18A2A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t out = arg(ctx, 1);
    const uint64_t name = reg64(ctx, 6);
    const Frame frame(ctx, 0x60);
    uint32_t found = 0;
    for (uint32_t link = g.ld32(obj + 0x3C); link != 0; link = g.ld32(link + 4))
    {
        const uint32_t entry = g.ld32(link);
        if (name == 0)
        {
            call(rdram, ctx, runtime, 0x1898D8u, {entry});
        }
        else
        {
            setReg64(ctx, 4, name);
            setReg(ctx, 5, g.ld32(entry + 0x44));
            call(rdram, ctx, runtime, 0x1971A0u);
        }
        if (reg64(ctx, 2) != 0 && found < 2)
        {
            g.st32(out, entry);
            ++found;
            out += 4;
        }
    }
    ret(ctx, found == 2 ? 1u : 0u);
}
