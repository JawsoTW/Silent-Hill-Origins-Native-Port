// 0x174070 Construct_174070(obj, src): the base Construct_176030 (0x176030)(obj), the vtables 0x695DD8 (+0x34) and
// 0x695DB8 (+0x3C), 20 bytes at +0x5C zeroed (memset (0x3124F4)), the child 0x19 of the object at 0x339168 turned on
// (SetChildOn_15C (0x1B28A0)) and +0xE8 = 0. Then five 0x18-byte slots from +0x70 each get the part
// func_1FE428 (0x1FE428)(src, 0x695D58, i) (+0) and its data + 0x10 (+4); the first part's data also goes to
// FindChildFrames_174148 (0x174148)(obj, data, 0). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x174070, Construct_174070, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), src = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x60);
    call(rdram, ctx, runtime, 0x176030u);
    g.st32(obj + 0x34, 0x695DD8u);
    g.st32(obj + 0x3C, 0x695DB8u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x5C, 0, 0x14});
    call(rdram, ctx, runtime, 0x1B28A0u, {g.ld32(0x339168u), 0x19});
    g.st32(obj + 0xE8, 0);
    for (uint32_t i = 0, slot = obj + 0x70; i < 5; ++i, slot += 0x18)
    {
        setReg64(ctx, 4, src);
        setReg(ctx, 5, 0x695D58u);
        setReg(ctx, 6, i);
        call(rdram, ctx, runtime, 0x1FE428u);
        const uint32_t part = reg(ctx, 2), data = g.ld32(part + 4);
        g.st32(slot, part);
        g.st32(slot + 4, data + 0x10);
        if (i == 0)
        {
            setReg64(ctx, 4, objWhole);
            setReg(ctx, 5, data);
            setReg(ctx, 6, 0);
            call(rdram, ctx, runtime, 0x174148u);
        }
    }
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
