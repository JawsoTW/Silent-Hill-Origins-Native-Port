// 0x19C030 Destruct_19C030(obj, flags): vtable +0x34 = 0x69A1F0; func_1D97A8 (0x1D97A8)(obj->+0x40); +0x38 = 0;
// func_1DA7C8 (0x1DA7C8)(obj->+0x3C) when set; func_1FC470 (0x1FC470)(obj + 4, 0); frees obj (func_2022E0
// (0x2022E0)) when flags bit 0 is set
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19C030, Destruct_19C030, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t flags = arg(ctx, 1);
    g.st32(obj + 0x34, 0x69A1F0u);
    call(rdram, ctx, runtime, 0x1D97A8u, {g.ld32(obj + 0x40)});
    const uint32_t child = g.ld32(obj + 0x3C);
    g.st32(obj + 0x38, 0);
    if (child != 0)
        call(rdram, ctx, runtime, 0x1DA7C8u, {child});
    call(rdram, ctx, runtime, 0x1FC470u, {obj + 4, 0});
    setReg(ctx, 2, flags & 1u);
    if (flags & 1u)
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x2022E0u);
    }
    retVoid(ctx);
}
