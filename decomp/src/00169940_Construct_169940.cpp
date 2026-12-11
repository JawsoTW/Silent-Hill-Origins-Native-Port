// 0x169940 Construct_169940(obj): the base Construct_13C168 (0x13C168)(obj), the vtables 0x694338 (+0x3C) and 0x694358
// (+0x34), the refs +0x44, +0x4C, +0xEC and +0xF4 cleared (ClearRef (0x1FEF98)) with +0xE8 = 1; obj's list +0x38 joins
// 0x6F8880 and the list 0x6B46C8 (set up first by func_1FE690 (0x1FE690)(0x6B46C8, 0x6942E0, 0x6942F8)) through
// Call1FECD8IfNot701A70 (0x1FF260)(obj + 0x38, list, 0, 0x8000); +0xE4 = 1. Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x169940, Construct_169940, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x694338u);
    g.st32(obj + 0x34, 0x694358u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x4C});
    g.st32(obj + 0xE8, 1);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xEC});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xF4});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B46C8u, 0x6942E0u, 0x6942F8u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6B46C8u, 0, 0x8000});
    g.st32(obj + 0xE4, 1);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
