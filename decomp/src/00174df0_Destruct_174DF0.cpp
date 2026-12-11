// 0x174DF0 Destruct_174DF0(obj, flags): puts back the vtables 0x695F68 (+0x3C), 0x695F50 (+0x60) and 0x695F88 (+0x34),
// frees the six arrays +0x64..+0x78 and the one at +0x7C (OperatorDeleteArray (0x202350), clearing each freed slot),
// turns the child 0x13 of the object at 0x339168 off (SetChildOff_15C (0x1B28E0)), destroys the member +0x5C
// (Destroy_10F158 (0x10F158)(member, 0)) and ends in Destruct_176088 (0x176088)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x174DF0, Destruct_174DF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x50);
    g.st32(obj + 0x3C, 0x695F68u);
    g.st32(obj + 0x60, 0x695F50u);
    g.st32(obj + 0x34, 0x695F88u);
    for (uint32_t slot = obj + 0x64; slot != obj + 0x7C; slot += 4)
    {
        if (const uint32_t array = g.ld32(slot); array != 0)
        {
            call(rdram, ctx, runtime, 0x202350u, {array});
            g.st32(slot, 0);
        }
    }
    if (const uint32_t array = g.ld32(obj + 0x7C); array != 0)
    {
        call(rdram, ctx, runtime, 0x202350u, {array});
        g.st32(obj + 0x7C, 0);
    }
    call(rdram, ctx, runtime, 0x1B28E0u, {g.ld32(0x339168u), 0x13});
    call(rdram, ctx, runtime, 0x10F158u, {obj + 0x5C, 0});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x176088u);
    retVoid(ctx);
}
