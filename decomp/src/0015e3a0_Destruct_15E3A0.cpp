// 0x15E3A0 Destruct_15E3A0(obj, flags): puts back the vtables 0x6932E0 (+0x34) and 0x6932C0 (+0x3C), the list +0x38
// leaves 0x6F8880, 0x6BF0C0 and 0x6BF0C8 (ReleaseRef (0x1FEC30)), the links 0x6BF0C0 and 0x6BF0C8 are unlinked
// (func_1FEB08 (0x1FEB08)); the game then walks its 20 members of 0x60 bytes (+0x60..+0x7E0) backwards without doing
// anything to them, and ends in Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15E3A0, Destruct_15E3A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole), links = obj + 0x38;
    const Frame frame(ctx, 0x60);
    g.st32(obj + 0x34, 0x6932E0u);
    g.st32(obj + 0x3C, 0x6932C0u);
    for (const uint32_t list : {0x6F8880u, 0x6BF0C0u, 0x6BF0C8u})
        call(rdram, ctx, runtime, 0x1FEC30u, {links, list});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BF0C0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BF0C8u});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
