// 0x15D4E0 Construct_15D4E0(obj): the base Construct_13C168 (0x13C168)(obj), the vtables 0x693178 (+0x3C) and 0x693198
// (+0x34), the global 0x338638 = obj, obj's list +0x38 joins 0x6F8880 (Call1FECD8IfNot701A70 (0x1FF260)(obj + 0x38,
// 0x6F8880, 0, 0x8000)); the three words +0x22C..+0x234 are zeroed (memset (0x3124F4) and a store each); then the 20
// 0x18-byte slots from +0x44 are zeroed and pushed on the free list +0x224 (+0x228 = 0). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15D4E0, Construct_15D4E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x693178u);
    g.st32(obj + 0x34, 0x693198u);
    g.st32(0x338638u, obj);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    for (uint32_t word = obj + 0x22C; word != obj + 0x238; word += 4)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {word, 0, 4});
        g.st32(word, 0);
    }
    g.st32(obj + 0x224, 0);
    g.st32(obj + 0x228, 0);
    for (uint32_t i = 0, slot = obj + 0x44; i < 20; ++i, slot += 0x18)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {slot, 0, 0x18});
        g.st32(slot, g.ld32(obj + 0x224));
        g.st32(obj + 0x224, slot);
    }
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
