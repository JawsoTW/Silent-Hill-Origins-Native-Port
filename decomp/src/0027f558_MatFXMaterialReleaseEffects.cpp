// 0x27F558 MatFXMaterialReleaseEffects(effects): a material's MatFX data (two 0x40-byte effect slots, each with a type
// at +0x20, switch through the table at 0x6ACC20): bump map (1) destroys the textures at +4 and +8 (0x22ADD0
// RwTextureDestroy, when set), environment map (2) the one at +4, dual (4) the one at +0, UV transform (5) just
// clears +0 / +4; types 0, 3 and 6 up do nothing. Then the whole 0x90 bytes are zeroed (memset 0x3124F4).
// Returns effects.
// a1 holds the slot's offset (index * 0x40) at each destroy call, as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27F558, MatFXMaterialReleaseEffects, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kTextureDestroy = 0x22ADD0u, kMemset = 0x3124F4u;
    const uint32_t slots = arg(ctx, 0);
    auto destroy = [&](uint32_t texture) {
        if (texture != 0)
            call(rdram, ctx, runtime, kTextureDestroy, {texture});
    };
    for (uint32_t index = 0; index < 2u; ++index)
    {
        const uint32_t offset = index << 6, slot = slots + offset;
        setReg(ctx, 5, offset);
        switch (g.ld32(slot + 0x20u))
        {
        case 1:
            destroy(g.ld32(slot + 4u));
            destroy(g.ld32(slot + 8u));
            break;
        case 2:
            destroy(g.ld32(slot + 4u));
            break;
        case 4:
            destroy(g.ld32(slot));
            break;
        case 5:
            g.st32(slot + 4u, 0);
            g.st32(slot, 0);
            break;
        default:
            break;
        }
    }
    call(rdram, ctx, runtime, kMemset, {slots, 0, 0x90u});
    return ret(ctx, slots);
}
