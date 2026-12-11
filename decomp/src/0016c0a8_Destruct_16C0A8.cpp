// 0x16C0A8 Destruct_16C0A8(obj, flags): vtables +0x3C = 0x6948D8 and +0x34 = 0x6948F8; func_1FEC30 (0x1FEC30)(obj +
// 0x38, obj + 0x44) and func_1FEB08 (0x1FEB08)(obj + 0x44); frees obj->+0x4C when set (func_2022E0 (0x2022E0)) and
// clears it; destroys the member +0x44 (DeletingDtor (0x1FEFB0)(obj + 0x44, 2)); then the base func_13C210
// (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16C0A8, Destruct_16C0A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x6948D8u);
    g.st32(obj + 0x34, 0x6948F8u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    if (const uint32_t buffer = g.ld32(obj + 0x4C); buffer != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {buffer});
        g.st32(obj + 0x4C, 0);
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x44, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
