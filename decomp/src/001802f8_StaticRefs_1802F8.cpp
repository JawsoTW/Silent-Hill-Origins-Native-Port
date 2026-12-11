// 0x1802F8 StaticRefs_1802F8(init, key): the static-object helper for key 0xFFFF (any other key: v0 = 0xFFFF).
// With init set it clears the eight refs 0x6BF9E8..0x6BFA20 (ClearRef (0x1FEF98)), keeps InternString (0x1FC9A8)
// (0x697DC0) in 0x6BFA28 and builds the table 0x6BFA30 (NewNodeAndInsert (0x1FE1A8)(0x6BFA30, 0x697DC0, 0x180450,
// 0x48)); with init 0 it tears the table down (func_1FD730 (0x1FD730)(0x6BFA30, 2)) and destroys the eight refs
// from the last (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1802F8, StaticRefs_1802F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    if (reg64(ctx, 5) != 0xFFFFu)
        return ret(ctx, 0xFFFFu);
    constexpr uint32_t kRefs = 0x6BF9E8u, kName = 0x697DC0u, kTable = 0x6BFA30u;
    if (reg64(ctx, 4) != 0)
    {
        for (uint32_t k = 0; k < 8; ++k)
            call(rdram, ctx, runtime, 0x1FEF98u, {kRefs + k * 8});
        g.st32(0x6BFA28u, call(rdram, ctx, runtime, 0x1FC9A8u, {kName}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {kTable, kName, 0x180450u, 0x48});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {kTable, 2});
        for (uint32_t k = 8; k-- > 0;)
            call(rdram, ctx, runtime, 0x1FEFB0u, {kRefs + k * 8, 2});
    }
    retVoid(ctx);
}
