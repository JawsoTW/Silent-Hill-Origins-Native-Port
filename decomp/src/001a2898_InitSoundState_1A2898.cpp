// 0x1A2898 InitSoundState_1A2898(state): +0 = 1, +4 = the table 0x69B128, +8 = 0, clears +0xC .. +0x2C and the
// 0x440 bytes at +0x30, +0x470 and +0x474; registers four sound names (0x1FE690 on 0x6B4668, 0x6B4608, 0x6F8180,
// 0x6F8188 with the strings at 0x69AFF8 .. 0x69B048), adds five sounds to the state (0x1FF260(state, sound, 0,
// 0xFFFF for 0x6F8880, else 0x8000)) and resets two pools (0x1AA030(0x1A9F10()), 0x1AA650(0x1AA4A0())). Returns
// the state. The function list runs this entry on into the next functions; only this first function is written
// here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A2898, InitSoundState_1A2898, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = arg(ctx, 0);
    Frame f(ctx, 0x50);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x40u, 0x30u, 0x20u, 0x10u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    g.st32(state + 8u, 0);
    g.st32(state, 1);
    g.st32(state + 4u, 0x69B128u);
    call(rdram, ctx, runtime, 0x3124F4u, {state + 0xCu, 0, 0x20u});
    g.st32(state + 0x2Cu, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {state + 0x30u, 0, 0x440u});
    g.st32(state + 0x470u, 0);
    g.st32(state + 0x474u, 0);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B4668u, 0x69AFF8u, 0x69B018u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B4608u, 0x69B020u, 0});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F8180u, 0x69B030u, 0});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F8188u, 0x69B048u, 0});
    call(rdram, ctx, runtime, 0x1FF260u, {state, 0x6F8880u, 0, 0xFFFFu});
    const uint32_t sounds[4] = {0x6B4668u, 0x6B4608u, 0x6F8180u, 0x6BF880u};
    for (const uint32_t sound : sounds)
        call(rdram, ctx, runtime, 0x1FF260u, {state, sound, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1AA030u, {call(rdram, ctx, runtime, 0x1A9F10u, {})});
    call(rdram, ctx, runtime, 0x1AA650u, {call(rdram, ctx, runtime, 0x1AA4A0u, {})});
    ret(ctx, state);
}
