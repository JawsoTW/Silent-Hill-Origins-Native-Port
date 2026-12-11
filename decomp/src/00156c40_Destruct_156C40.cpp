// 0x156C40 Destruct_156C40(obj, flags): puts back the vtables 0x692AC8 (+0x34) and 0x692AA8 (+0x3C), clears the
// global 0x338608 if it points at obj, releases the links +0xA8 and +0xB0 from the list +0x38 (ReleaseRef (0x1FEC30),
// func_1FEB08 (0x1FEB08)), destroys them (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2), +0xB0 first) and the member +0x44
// (DeletingDtor_1E4930 (0x1E4930)(member, 0)), and ends in Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x156C40, Destruct_156C40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x60);
    g.st32(obj + 0x34, 0x692AC8u);
    g.st32(obj + 0x3C, 0x692AA8u);
    if (sext(g.ld32(0x338608u)) == objWhole)
        g.st32(0x338608u, 0);
    const uint32_t links = obj + 0x38, first = obj + 0xA8, second = obj + 0xB0;
    call(rdram, ctx, runtime, 0x1FEC30u, {links, first});
    call(rdram, ctx, runtime, 0x1FEB08u, {first});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, second});
    call(rdram, ctx, runtime, 0x1FEB08u, {second});
    call(rdram, ctx, runtime, 0x1FEFB0u, {second, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {first, 2});
    call(rdram, ctx, runtime, 0x1E4930u, {obj + 0x44, 0});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
