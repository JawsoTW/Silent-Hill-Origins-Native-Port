// 0x15A488 Destruct_15A488(obj, flags): puts back the vtables 0x692CE0 (+0x84), 0x692E40 (+0x3C), 0x692D20 (+0x48) and
// 0x692E60 (+0x34); the list +0x38 leaves 0x6F8880 and lets go of the link +0xD8 (ReleaseRef (0x1FEC30), func_1FEB08
// (0x1FEB08)); frees the block +0x27C (FreeBlockAndData (0x24A4C8)) and the arrays +0x35C and +0x364
// (OperatorDeleteArray (0x202350)) where set, destroys the link (DeletingDtor_1FEFB0 (0x1FEFB0)(link, 2)) and ends in
// Destroy_13B858 (0x13B858)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15A488, Destruct_15A488, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole), links = obj + 0x38, link = obj + 0xD8;
    const Frame frame(ctx, 0x50);
    g.st32(obj + 0x84, 0x692CE0u);
    g.st32(obj + 0x3C, 0x692E40u);
    g.st32(obj + 0x48, 0x692D20u);
    g.st32(obj + 0x34, 0x692E60u);
    call(rdram, ctx, runtime, 0x1FEC30u, {links, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, link});
    call(rdram, ctx, runtime, 0x1FEB08u, {link});
    if (const uint32_t block = g.ld32(obj + 0x27C); block != 0)
        call(rdram, ctx, runtime, 0x24A4C8u, {block});
    for (const uint32_t off : {0x35Cu, 0x364u})
        if (const uint32_t array = g.ld32(obj + off); array != 0)
            call(rdram, ctx, runtime, 0x202350u, {array});
    call(rdram, ctx, runtime, 0x1FEFB0u, {link, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13B858u);
    retVoid(ctx);
}
