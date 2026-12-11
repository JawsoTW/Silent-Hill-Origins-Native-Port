// 0x1586E8 Destruct_1586E8(obj, flags): puts back the vtable 0x692C30 (+4), leaves the lists 0x6B46A0 and 0x6B46A8
// (ReleaseRef (0x1FEC30)(obj, list)) and unlinks them (func_1FEB08 (0x1FEB08)); the game then walks its member arrays
// (+0x710..+0x850 by 0x50 and +0x10..+0x710 by 0x70) backwards without doing anything, and ends in func_1FF188
// (0x1FF188)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1586E8, Destruct_1586E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x50);
    g.st32(obj + 4, 0x692C30u);
    for (const uint32_t list : {0x6B46A0u, 0x6B46A8u})
    {
        setReg64(ctx, 4, objWhole);
        setReg(ctx, 5, list);
        call(rdram, ctx, runtime, 0x1FEC30u);
    }
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6B46A0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6B46A8u});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
