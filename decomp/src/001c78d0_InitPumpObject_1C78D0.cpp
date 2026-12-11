// 0x1C78D0 InitPumpObject_1C78D0(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69F2D8, clears
// +0x260 .. +0x274 and +0x298 .. +0x2B8, creates its part 0x1B6D10(0x2023C0(0x1C, 2)) into +0x260, copies the 32
// default bytes at 0x69F410 into +0x278, and looks up the names under keys 0x69F2A0 and 0x69F2B0 (0x206D58(name,
// 0)) into +0x268 and +0x26C. Returns obj. The function list runs this entry on into the next functions; only this
// first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C78D0, InitPumpObject_1C78D0, ps2x_decomp::Calls)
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
    for (uint32_t off = 0x260u; off <= 0x274u; off += 4u)
        g.st32(obj + off, 0);
    for (uint32_t off = 0x298u; off <= 0x2B8u; off += 4u)
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x69F2D8u);
    g.st32(obj + 0x260u, call(rdram, ctx, runtime, 0x1B6D10u, {call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2})}));
    const uint32_t defaults = 0x69F410u;
    uint64_t chunk[4];
    for (uint32_t k = 0; k < 4; ++k)
    {
        chunk[k] = g.ld64(defaults + k * 8u);
        g.st64(obj + 0x278u + k * 8u, chunk[k]);
    }
    const uint32_t name = f.at(0);
    setReg64(ctx, 7, chunk[1]); // left in a3, t0 and t1 by the copy
    setReg64(ctx, 8, chunk[2]);
    setReg(ctx, 9, defaults);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69F2A0u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
        g.st32(obj + 0x268u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69F2B0u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
        g.st32(obj + 0x26Cu, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    ret(ctx, obj);
}
