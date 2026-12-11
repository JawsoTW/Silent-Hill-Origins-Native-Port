// 0x189208 Destruct_189208(obj, flags): puts back the vtables 0x698BA0 (+0x7C), 0x698BC0 (+0x74) and 0x698C08 (+0x30),
// frees the blocks +0x9C, +0xA8 and +0xB0 (OperatorDelete (0x2022E0)), unlinks the links +0x84, +0x8C and +0x94
// (func_1FEB08 (0x1FEB08)) and destroys them from the back (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)), destroys the
// member +0x40 (Destroy_13C210 (0x13C210)(member, 0)) and ends in Destroy_188358 (0x188358)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x189208, Destruct_189208, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x60);
    g.st32(obj + 0x7C, 0x698BA0u);
    const uint32_t first = g.ld32(obj + 0x9C);
    g.st32(obj + 0x74, 0x698BC0u);
    g.st32(obj + 0x30, 0x698C08u);
    call(rdram, ctx, runtime, 0x2022E0u, {first});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0xA8)});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0xB0)});
    for (const uint32_t link : {obj + 0x84, obj + 0x8C, obj + 0x94})
        call(rdram, ctx, runtime, 0x1FEB08u, {link});
    for (const uint32_t link : {obj + 0x94, obj + 0x8C, obj + 0x84})
        call(rdram, ctx, runtime, 0x1FEFB0u, {link, 2});
    call(rdram, ctx, runtime, 0x13C210u, {obj + 0x40, 0});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x188358u);
    retVoid(ctx);
}
