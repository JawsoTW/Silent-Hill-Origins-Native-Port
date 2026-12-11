// 0x1B7160 InitBridgeObject_1B7160(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69CC48, clears
// +0x260 .. +0x2B4 (with +0x27C = 0x69CD58), +0x2C8 and +0x2DC, clears 8 bytes at +0x2B8, +0x2C0, +0x2CC and
// +0x2D4, sets +0x2C8 = 3.0303 (0x4041F07C), reads the value under key 0x69CBC8 into +0x260 (0x197A90) and the ids
// of the texts under 0x69CBD8, 0x69CBE8, 0x69CBF8 and 0x69CC08 (0x197100(text, -1)) into +0x28C .. +0x298, and
// clears the word at 0x3392A0. Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B7160, InitBridgeObject_1B7160, ps2x_decomp::Calls)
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
    g.st32(obj + 0x258u, 0x69CC48u);
    for (uint32_t off = 0x260u; off <= 0x2B4u; off += 4)
        g.st32(obj + off, 0);
    g.st32(obj + 0x27Cu, 0x69CD58u);
    g.st32(obj + 0x2C8u, 0);
    g.st32(obj + 0x2DCu, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2B8u, 0, 8, 0x69CD58u}); // a3 still holds the +0x27C value
    for (const uint32_t off : {0x2C0u, 0x2CCu, 0x2D4u})
        call(rdram, ctx, runtime, 0x3124F4u, {obj + off, 0, 8});
    g.st32(obj + 0x2C8u, 0x4041F07Cu); // 3.0303f
    call(rdram, ctx, runtime, 0x197A90u, {cfg, 0x69CBC8u, obj + 0x260u});
    const uint32_t text = f.at(0);
    const uint32_t keys[4] = {0x69CBD8u, 0x69CBE8u, 0x69CBF8u, 0x69CC08u};
    for (uint32_t k = 0; k < 4; ++k)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {text, 0, 0x80u});
        call(rdram, ctx, runtime, 0x197CB0u, {cfg, keys[k], text, 0x80u});
        if (static_cast<int8_t>(g.ld8(text)) != 0)
            g.st32(obj + 0x28Cu + k * 4u, call(rdram, ctx, runtime, 0x197100u, {text, 0xFFFFFFFFu}));
    }
    g.st32(0x3392A0u, 0);
    ret(ctx, obj);
}
