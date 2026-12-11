// 0x17AE08 StaticRefs_17AE08(init, key): the static-ref helper for key 0xFFFF (any other key: v0 = 0xFFFF). With
// init set it clears the eleven refs 0x6BF880..0x6BF8D0 (ClearRef (0x1FEF98)); with init 0 it destroys them from
// the last (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17AE08, StaticRefs_17AE08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    if (reg64(ctx, 5) != 0xFFFFu)
        return ret(ctx, 0xFFFFu);
    constexpr uint32_t kRefs = 0x6BF880u, kCount = 11;
    if (reg64(ctx, 4) != 0)
        for (uint32_t k = 0; k < kCount; ++k)
            call(rdram, ctx, runtime, 0x1FEF98u, {kRefs + k * 8});
    else
        for (uint32_t k = kCount; k-- > 0;)
            call(rdram, ctx, runtime, 0x1FEFB0u, {kRefs + k * 8, 2});
    retVoid(ctx);
}
