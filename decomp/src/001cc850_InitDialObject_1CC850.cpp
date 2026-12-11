// 0x1CC850 InitDialObject_1CC850(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69FF38, clears
// +0x260 .. +0x29C, creates its part 0x1B6D10(0x2023C0(0x1C, 2)) into +0x260, fills 0x10 bytes at +0x2AC with 9,
// reads the values under keys 0x69FEC0, 0x69FED0 and 0x69FEE0 into +0x298, +0x2A0 and +0x2A4 (0x197BA0) and looks
// up the names under keys 0x69FEF0, 0x69FF00, 0x69FF10 and 0x69FF28 (0x206D58(name, 0)) into +0x268 .. +0x274.
// Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CC850, InitDialObject_1CC850, ps2x_decomp::Calls)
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
    for (uint32_t off = 0x260u; off <= 0x29Cu; off += 4)
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x69FF38u);
    g.st32(obj + 0x260u, call(rdram, ctx, runtime, 0x1B6D10u, {call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2})}));
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2ACu, 9, 0x10u});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69FEC0u, obj + 0x298u});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69FED0u, obj + 0x2A0u});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69FEE0u, obj + 0x2A4u});
    const uint32_t name = f.at(0);
    const uint32_t keys[4] = {0x69FEF0u, 0x69FF00u, 0x69FF10u, 0x69FF28u};
    for (uint32_t k = 0; k < 4; ++k)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
        call(rdram, ctx, runtime, 0x197CB0u, {cfg, keys[k], name, 0x80u});
        if (static_cast<int8_t>(g.ld8(name)) != 0)
            g.st32(obj + 0x268u + k * 4u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    }
    ret(ctx, obj);
}
