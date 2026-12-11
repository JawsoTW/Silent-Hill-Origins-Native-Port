// 0x19DF38 NewKeyObject_19DF38(unused, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168 (0x2015C8)(it), vtable +0x3C = 0x69AB58, +0x18 = func_2751E0 (0x2751E0)(x); unless that one's
// type (->+0->+0) is 0x1101 or 0x1102 it also gets func_1E2AC8 (0x1E2AC8)(it) first; returns the new object
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19DF38, NewKeyObject_19DF38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 7);
    call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    const uint64_t objWhole = reg64(ctx, 2);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x2015C8u);
    g.st32(obj + 0x3C, 0x69AB58u);
    setReg64(ctx, 4, x);
    call(rdram, ctx, runtime, 0x2751E0u);
    const uint64_t value = reg64(ctx, 2);
    const uint32_t type = g.ld32(g.ld32(static_cast<uint32_t>(value)));
    if (type - 0x1101u >= 2u)
    {
        setReg64(ctx, 4, value);
        call(rdram, ctx, runtime, 0x1E2AC8u);
    }
    g.st32(obj + 0x18, static_cast<uint32_t>(value));
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
