// 0x263458 EnsureMatchingInstance(atomic): geometry = atomic+0x18, wanted = geometry's +0x54 (NULL -> return 1).
// The instance slot is in the geometry (plugin offset *0x6B41B0) when geometry+0x18 == 1, else in the atomic
// (plugin offset at gp-0x6EB8). When the slot holds an instance whose first word equals wanted's +4 halfword it
// returns 1; otherwise it builds one (0x264E90(slot, that halfword, wanted, ...)) and returns 1 when the result's
// first word is set, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x263458, EnsureMatchingInstance263458, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t atomic = arg(ctx, 0);
    const uint32_t geometry = g.ld32(atomic + 0x18u);
    const uint32_t wanted = g.ld32(geometry + 0x54u);
    if (wanted == 0)
        return ret(ctx, 1);
    uint32_t built;
    if (g.ld32(geometry + 0x18u) == 1) {
        const uint32_t offset = g.ld32(0x6B41B0u);
        const uint32_t slot = geometry + offset;
        const uint32_t instance = g.ld32(slot);
        if (instance != 0 && g.ld32(instance) == g.ld16(wanted + 4u))
            return ret(ctx, 1);
        const uint32_t again = g.ld32(geometry + 0x54u);
        built = call(rdram, ctx, runtime, 0x264E90u, {slot, g.ld16(again + 4u), wanted, offset});
    } else {
        const uint32_t offset = g.ld32(reg(ctx, 28) - 0x6EB8u);
        const uint32_t slot = atomic + offset;
        const uint32_t instance = g.ld32(slot);
        if (instance != 0 && g.ld32(instance) == g.ld16(wanted + 4u))
            return ret(ctx, 1);
        const uint32_t again = g.ld32(geometry + 0x54u);
        built = call(rdram, ctx, runtime, 0x264E90u, {slot, g.ld16(again + 4u), wanted, slot, offset});
    }
    return ret(ctx, g.ld32(built) != 0 ? 1 : 0);
}
