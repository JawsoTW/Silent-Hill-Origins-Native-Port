// 0x1732C8 Construct_1732C8(obj): the base Construct_176030 (0x176030)(obj), the vtables 0x695B00 (+0x3C) and
// 0x695B20 (+0x34), the ref +0x68 and the two rows of six refs at +0x70 and +0xA0 (8 bytes apart) cleared (ClearRef
// (0x1FEF98)), the 12 bytes at +0x5C zeroed (memset (0x3124F4)) and the child 0x15 of the object at 0x339168 turned on
// (SetChildOn_15C (0x1B28A0)). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1732C8, Construct_1732C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x60);
    call(rdram, ctx, runtime, 0x176030u);
    g.st32(obj + 0x3C, 0x695B00u);
    g.st32(obj + 0x34, 0x695B20u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x68});
    for (uint32_t i = 0; i < 6; ++i)
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x70 + i * 8});
    for (uint32_t i = 0; i < 6; ++i)
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xA0 + i * 8});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x5C, 0, 0xC});
    call(rdram, ctx, runtime, 0x1B28A0u, {g.ld32(0x339168u), 0x15});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
