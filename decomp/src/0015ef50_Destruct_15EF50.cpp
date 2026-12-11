// 0x15EF50 Destruct_15EF50(obj, flags): puts back the vtables 0x693400 (+0x3C) and 0x693420 (+0x34), leaves 0x6F8880
// and releases the links +0x90 and +0x98 from the list +0x38 (ReleaseRef (0x1FEC30), func_1FEB08 (0x1FEB08)), calls
// Nothing_1E4918 (0x1E4918)(0) and SetGlobal33E72C (0x1E48B8)(0), destroys the links (DeletingDtor_1FEFB0 (0x1FEFB0)
// (ref, 2), +0x98 first) and the member +0x44 (DeletingDtor_1E4930 (0x1E4930)(member, 0)), and ends in Destroy_13C210
// (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15EF50, Destruct_15EF50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x60);
    const uint32_t links = obj + 0x38, first = obj + 0x90, second = obj + 0x98;
    g.st32(obj + 0x3C, 0x693400u);
    g.st32(obj + 0x34, 0x693420u);
    call(rdram, ctx, runtime, 0x1FEC30u, {links, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, first});
    call(rdram, ctx, runtime, 0x1FEB08u, {first});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, second});
    call(rdram, ctx, runtime, 0x1FEB08u, {second});
    call(rdram, ctx, runtime, 0x1E4918u, {0});
    call(rdram, ctx, runtime, 0x1E48B8u, {0});
    call(rdram, ctx, runtime, 0x1FEFB0u, {second, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {first, 2});
    call(rdram, ctx, runtime, 0x1E4930u, {obj + 0x44, 0});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
