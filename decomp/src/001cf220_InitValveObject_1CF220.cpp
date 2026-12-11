// 0x1CF220 InitValveObject_1CF220(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x6A0610, clears
// +0x260 .. +0x274, +0x27C, +0x280, +0x288, sets +0x28C = 0xE, creates its part 0x1B6D10(0x2023C0(0x1C, 2)) into
// +0x260 and looks up the names under keys 0x6A05F0 and 0x6A0600 (0x206D58(name, 0)) into +0x268 and +0x26C.
// Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CF220, InitValveObject_1CF220, ps2x_decomp::Calls)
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
    const uint32_t cleared[9] = {0x260u, 0x264u, 0x268u, 0x26Cu, 0x270u, 0x274u, 0x27Cu, 0x280u, 0x288u};
    for (const uint32_t off : cleared)
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x6A0610u);
    g.st32(obj + 0x28Cu, 0xEu);
    g.st32(obj + 0x260u, call(rdram, ctx, runtime, 0x1B6D10u, {call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2})}));
    const uint32_t name = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x6A05F0u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
        g.st32(obj + 0x268u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x6A0600u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
        g.st32(obj + 0x26Cu, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    ret(ctx, obj);
}
