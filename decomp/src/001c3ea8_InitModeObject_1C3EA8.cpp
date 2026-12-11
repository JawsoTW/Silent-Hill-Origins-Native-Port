// 0x1C3EA8 InitModeObject_1C3EA8(obj, cfg): base setup 0x1B5448(obj, cfg), type table +0x258 = 0x69E460, clears
// +0x2D0 .. +0x2F8 with mode +0x2E8 = 3. The text under key 0x69E400 picks the mode: the index of the matching one
// of the two names at 0x339830 (0x31287C compare == 0), last match wins. Then the ids of the texts under 0x69E410
// and 0x69E440 (0x197100(text, -1)) go into +0x2E0 and +0x2F4, and the values under 0x69E420 / 0x69E430 are read
// into +0x2EC / +0x2F0 (0x197BA0(cfg, key, out)). Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C3EA8, InitModeObject_1C3EA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0x110);
    {
        uint64_t q[16];
        std::memcpy(q, &ctx->r[16], 128);
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(0x100u - k * 0x10u), q[2 * k]);
            g.st64(f.at(0x108u - k * 0x10u), q[2 * k + 1]);
        }
        g.st64(f.at(0x80u), reg64(ctx, 31));
    }
    call(rdram, ctx, runtime, 0x1B5448u, {obj, cfg});
    for (const uint32_t off : {0x2D0u, 0x2D4u, 0x2D8u, 0x2DCu, 0x2E0u, 0x2E4u, 0x2ECu, 0x2F0u, 0x2F4u, 0x2F8u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x2E8u, 3);
    g.st32(obj + 0x258u, 0x69E460u);
    const uint32_t text = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {text, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69E400u, text, 0x80u});
    if (static_cast<int8_t>(g.ld8(text)) != 0)
    {
        for (uint32_t mode = 0; mode < 2; ++mode)
            if (call(rdram, ctx, runtime, 0x31287Cu, {g.ld32(0x339830u + mode * 4u), text}) == 0)
                g.st32(obj + 0x2E8u, mode);
    }
    call(rdram, ctx, runtime, 0x3124F4u, {text, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69E410u, text, 0x80u});
    if (static_cast<int8_t>(g.ld8(text)) != 0)
        g.st32(obj + 0x2E0u, call(rdram, ctx, runtime, 0x197100u, {text, 0xFFFFFFFFu}));
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69E420u, obj + 0x2ECu});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69E430u, obj + 0x2F0u});
    call(rdram, ctx, runtime, 0x3124F4u, {text, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69E440u, text, 0x80u});
    if (static_cast<int8_t>(g.ld8(text)) != 0)
        g.st32(obj + 0x2F4u, call(rdram, ctx, runtime, 0x197100u, {text, 0xFFFFFFFFu}));
    ret(ctx, obj);
}
