// 0x1E59C8 TimeSetup1E59C8(rec, a, b): rec = {a, b, 0, ...}; times three steps with the clock 0x1E73E8(0) (and
// 0x1E7280(0) after each): rec+0xC = time before 0x1E4958(a, b); rec+0x10 = time before 0x1E4AC0(a, b) and 0x1E4CC0(a,
// b) (a and b read back from rec); rec+0x14 = time before 0x1E5000(a, b). Returns rec (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E59C8, TimeSetup1E59C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t rec64 = reg64(ctx, 4), a = reg64(ctx, 5), b = reg64(ctx, 6);
    const uint32_t rec = static_cast<uint32_t>(rec64);
    g.st32(rec + 4u, static_cast<uint32_t>(b));
    g.st32(rec, static_cast<uint32_t>(a));
    g.st32(rec + 8u, 0);
    call(rdram, ctx, runtime, 0x1E73E8u, {0u});
    uint32_t t = reg(ctx, 2);
    setReg(ctx, 5, g.ld32(rec + 4u));
    setReg(ctx, 4, g.ld32(rec));
    g.st32(rec + 0xCu, t);
    call(rdram, ctx, runtime, 0x1E4958u);
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    call(rdram, ctx, runtime, 0x1E73E8u, {0u});
    t = reg(ctx, 2);
    setReg(ctx, 4, g.ld32(rec));
    setReg(ctx, 5, g.ld32(rec + 4u));
    g.st32(rec + 0x10u, t);
    call(rdram, ctx, runtime, 0x1E4AC0u);
    setReg(ctx, 5, g.ld32(rec + 4u));
    setReg(ctx, 4, g.ld32(rec));
    call(rdram, ctx, runtime, 0x1E4CC0u);
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    call(rdram, ctx, runtime, 0x1E73E8u, {0u});
    g.st32(rec + 0x14u, reg(ctx, 2));
    setReg64(ctx, 4, a);
    setReg64(ctx, 5, b);
    call(rdram, ctx, runtime, 0x1E5000u);
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    setReg64(ctx, 2, rec64);
    retVoid(ctx);
}
