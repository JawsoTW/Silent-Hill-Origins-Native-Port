// 0x19E650 NewKeyObject_19E650(unused, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168 (0x2015C8)(it), vtable +0x3C = 0x69A8D8; v = func_2EE498 (0x2EE498)(0x686290, x), then
// SetField14_RetObj (0x2EE888)(0x686290, v); +0x18 = v; returns the new object
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19E650, NewKeyObject_19E650, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 7);
    call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    const uint64_t objWhole = reg64(ctx, 2);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x2015C8u);
    g.st32(obj + 0x3C, 0x69A8D8u);
    setReg(ctx, 4, 0x686290u);
    setReg64(ctx, 5, x);
    call(rdram, ctx, runtime, 0x2EE498u);
    const uint64_t value = reg64(ctx, 2);
    setReg(ctx, 4, 0x686290u);
    setReg64(ctx, 5, value);
    call(rdram, ctx, runtime, 0x2EE888u);
    g.st32(obj + 0x18, static_cast<uint32_t>(value));
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
