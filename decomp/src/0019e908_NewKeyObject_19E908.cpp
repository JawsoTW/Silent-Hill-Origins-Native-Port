// 0x19E908 NewKeyObject_19E908(src, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168 (0x2015C8)(it), vtable +0x3C = 0x69A7E8, +0x18 = func_196E60 (0x196E60)(x, src->+8); returns it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19E908, NewKeyObject_19E908, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 7);
    call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    const uint64_t objWhole = reg64(ctx, 2);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t key = g.ld32(src + 8);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x2015C8u);
    g.st32(obj + 0x3C, 0x69A7E8u);
    setReg64(ctx, 4, x);
    setReg(ctx, 5, key);
    g.st32(obj + 0x18, call(rdram, ctx, runtime, 0x196E60u));
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
