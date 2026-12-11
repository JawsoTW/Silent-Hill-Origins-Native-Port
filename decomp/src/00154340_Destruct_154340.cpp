// 0x154340 Destruct_154340(obj, flags): puts back the vtables 0x6927D0 (+0x3C) and 0x6927F0 (+0x34); obj's list +0x38
// lets go of the links 0x6BF050 and 0x6BF020 (ReleaseRef (0x1FEC30), func_1FEB08 (0x1FEB08)) and leaves 0x6BFA18,
// 0x6BFA20, 0x6F8918 and 0x6F8880 (ReleaseRef); ends in Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x154340, Destruct_154340, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole), links = obj + 0x38;
    const Frame frame(ctx, 0x50);
    g.st32(obj + 0x3C, 0x6927D0u);
    g.st32(obj + 0x34, 0x6927F0u);
    for (const uint32_t link : {0x6BF050u, 0x6BF020u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {links, link});
        call(rdram, ctx, runtime, 0x1FEB08u, {link});
    }
    for (const uint32_t list : {0x6BFA18u, 0x6BFA20u, 0x6F8918u, 0x6F8880u})
        call(rdram, ctx, runtime, 0x1FEC30u, {links, list});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
