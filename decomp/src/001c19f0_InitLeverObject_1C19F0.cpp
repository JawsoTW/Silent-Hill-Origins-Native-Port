// 0x1C19F0 InitLeverObject_1C19F0(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69DE18, clears
// +0x264 .. +0x278 (not +0x270) and +0x298 .. +0x2B8, clears 0x1C bytes at +0x27C and 8 at +0x2BC, +0x2C4, +0x2D0
// and +0x2D8, sets +0x2CC = 3.0303 (0x4041F07C), reads the values under keys 0x69DD98 / 0x69DDB0 into +0x274 /
// +0x278 (0x197BA0) and the ids of the texts under 0x69DDC0, 0x69DDD0, 0x69DDE0 and 0x69DDE8 (0x197100(text, -1))
// into +0x29C, +0x2A0, +0x2AC and +0x2B0. Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C19F0, InitLeverObject_1C19F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0xB0);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0xA0u), q[0]);
        g.st64(f.at(0xA8u), q[1]);
        g.st64(f.at(0x90u), q[2]);
        g.st64(f.at(0x98u), q[3]);
        g.st64(f.at(0x80u), reg64(ctx, 31));
    }
    call(rdram, ctx, runtime, 0x1AE5A0u, {obj, cfg});
    for (const uint32_t off : {0x264u, 0x268u, 0x26Cu, 0x274u, 0x278u})
        g.st32(obj + off, 0);
    for (uint32_t off = 0x298u; off <= 0x2B8u; off += 4)
        g.st32(obj + off, 0);
    g.st32(obj + 0x2CCu, 0);
    g.st32(obj + 0x258u, 0x69DE18u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x27Cu, 0, 0x1Cu});
    for (const uint32_t off : {0x2BCu, 0x2C4u, 0x2D0u, 0x2D8u})
        call(rdram, ctx, runtime, 0x3124F4u, {obj + off, 0, 8});
    g.st32(obj + 0x2CCu, 0x4041F07Cu); // 3.0303f
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69DD98u, obj + 0x274u});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69DDB0u, obj + 0x278u});
    const uint32_t text = f.at(0);
    const uint32_t keys[4] = {0x69DDC0u, 0x69DDD0u, 0x69DDE0u, 0x69DDE8u};
    const uint32_t fields[4] = {0x29Cu, 0x2A0u, 0x2ACu, 0x2B0u};
    for (uint32_t k = 0; k < 4; ++k)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {text, 0, 0x80u});
        call(rdram, ctx, runtime, 0x197CB0u, {cfg, keys[k], text, 0x80u});
        if (static_cast<int8_t>(g.ld8(text)) != 0)
            g.st32(obj + fields[k], call(rdram, ctx, runtime, 0x197100u, {text, 0xFFFFFFFFu}));
    }
    ret(ctx, obj);
}
