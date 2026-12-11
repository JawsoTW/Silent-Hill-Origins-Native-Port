// 0x1C6CB0 InitSwitchObject_1C6CB0(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69F010, clears
// +0x260 .. +0x26C, +0x274, +0x290 .. +0x298, creates its part 0x1B6D10(0x2023C0(0x1C, 2)) into +0x260, clears 0x18
// bytes at +0x278 and 0x60 at +0x29C, and looks up the name under key 0x69EFE8 (0x206D58(name, 0)) into +0x268.
// Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C6CB0, InitSwitchObject_1C6CB0, ps2x_decomp::Calls)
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
    const uint32_t cleared[8] = {0x260u, 0x264u, 0x268u, 0x26Cu, 0x274u, 0x290u, 0x294u, 0x298u};
    for (const uint32_t off : cleared)
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x69F010u);
    g.st32(obj + 0x260u, call(rdram, ctx, runtime, 0x1B6D10u, {call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2})}));
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x278u, 0, 0x18u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x29Cu, 0, 0x60u});
    const uint32_t name = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69EFE8u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
        g.st32(obj + 0x268u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    ret(ctx, obj);
}
