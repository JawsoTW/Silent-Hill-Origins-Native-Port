// 0x17D5A8 Destruct_17D5A8(obj, flags): vtables +0x3C = 0x697468 and +0x34 = 0x697488; frees obj->+0x44
// (func_2022E0 (0x2022E0)); func_1FEC30 (0x1FEC30)(obj + 0x38, obj + 0x48); func_1FEB08 (0x1FEB08) on obj + 0x48 and
// the globals 0x6BF948 and 0x6BF950; destroys the member +0x48 (DeletingDtor (0x1FEFB0)(obj + 0x48, 2)); then the
// base func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17D5A8, Destruct_17D5A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x697468u);
    g.st32(obj + 0x34, 0x697488u);
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x44)});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x48});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x48});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BF948u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BF950u});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x48, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
