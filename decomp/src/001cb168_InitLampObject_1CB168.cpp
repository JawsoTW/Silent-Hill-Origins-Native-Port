// 0x1CB168 InitLampObject_1CB168(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69FCD8, clears
// +0x260 .. +0x270 (+0x26C = 1) and +0x288 .. +0x2C0, creates its part 0x1B6D10(0x2023C0(0x1C, 2)) into +0x260,
// clears 0x14 bytes at +0x274 and 0x8C at +0x2C4 and +0x350, and looks up the names under keys 0x69FC90,
// 0x69FCA8 and 0x69FCC0 (0x206D58(name, 0)) into +0x2AC, +0x2B0 and +0x2B4. Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CB168, InitLampObject_1CB168, ps2x_decomp::Calls)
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
    for (const uint32_t off : {0x260u, 0x264u, 0x268u, 0x270u})
        g.st32(obj + off, 0);
    for (uint32_t off = 0x288u; off <= 0x2C0u; off += 4)
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x69FCD8u);
    g.st32(obj + 0x26Cu, 1);
    g.st32(obj + 0x260u, call(rdram, ctx, runtime, 0x1B6D10u, {call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2})}));
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x274u, 0, 0x14u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2C4u, 0, 0x8Cu});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x350u, 0, 0x8Cu});
    const uint32_t name = f.at(0);
    const uint32_t keys[3] = {0x69FC90u, 0x69FCA8u, 0x69FCC0u};
    for (uint32_t k = 0; k < 3; ++k)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
        call(rdram, ctx, runtime, 0x197CB0u, {cfg, keys[k], name, 0x80u});
        if (static_cast<int8_t>(g.ld8(name)) != 0)
            g.st32(obj + 0x2ACu + k * 4u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    }
    ret(ctx, obj);
}
