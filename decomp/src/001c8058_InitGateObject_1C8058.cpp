// 0x1C8058 InitGateObject_1C8058(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69F5C0, clears
// +0x260 .. +0x28C and +0x294, creates its part 0x1B6D10(0x2023C0(0x1C, 2)) into +0x260 and looks up the names
// under keys 0x69F588 and 0x69F598 (0x206D58(name, 0)) into +0x28C and +0x294. Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C8058, InitGateObject_1C8058, ps2x_decomp::Calls)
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
    const uint32_t cleared[13] = {0x260u, 0x264u, 0x268u, 0x26Cu, 0x270u, 0x274u, 0x278u, 0x27Cu, 0x280u, 0x284u, 0x288u, 0x28Cu, 0x294u};
    for (const uint32_t off : cleared)
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x69F5C0u);
    g.st32(obj + 0x260u, call(rdram, ctx, runtime, 0x1B6D10u, {call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2})}));
    const uint32_t name = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69F588u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
        g.st32(obj + 0x28Cu, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69F598u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
        g.st32(obj + 0x294u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    ret(ctx, obj);
}
