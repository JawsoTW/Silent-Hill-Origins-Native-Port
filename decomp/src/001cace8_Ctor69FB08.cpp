// 0x1CACE8 Ctor69FB08(obj, data): constructor: 0x1AE5A0(obj, data) (the base class); obj+0x260, +0x264, +0x270..
// +0x27C = 0, +0x258 = 0x69FB08 (its table), +0x26C = +0x268 = 1, +0x280 = 5; obj+0x260 = 0x1B6D10(0x2023C0(0x1C, 2))
// (a new part); reads the string parameter 0x69FAF8 of data into a cleared 0x80-byte buffer on the stack
// (0x197CB0(data, name, buf, 0x80); 0xB0-byte frame, return address at +0x80, s1 at +0x90, s0 at +0xA0) and, when it is
// not empty, obj+0x274 = 0x206D58(buf, 0). Returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CACE8, Ctor69FB08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), data = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0xB0);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0xA0), s[0]);
    g.st64(f.at(0xA8), s[1]);
    g.st64(f.at(0x90), s[2]);
    g.st64(f.at(0x98), s[3]);
    g.st64(f.at(0x80), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x1AE5A0u);
    for (const uint32_t off : {0x260u, 0x264u, 0x270u, 0x274u, 0x278u, 0x27Cu})
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x69FB08u);
    g.st32(obj + 0x26Cu, 1);
    g.st32(obj + 0x268u, 1);
    g.st32(obj + 0x280u, 5);
    setReg(ctx, 2, 5);
    setReg(ctx, 3, 0x69FB08u);
    call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2u, 1u});
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1B6D10u);
    g.st32(obj + 0x260u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x3124F4u, {f.at(0), 0u, 0x80u});
    setReg64(ctx, 4, data);
    setReg(ctx, 5, 0x69FAF8u);
    setReg(ctx, 6, f.at(0));
    setReg(ctx, 7, 0x80u);
    call(rdram, ctx, runtime, 0x197CB0u);
    if (g.ld8(f.at(0)) != 0)
    {
        call(rdram, ctx, runtime, 0x206D58u, {f.at(0), 0u});
        g.st32(obj + 0x274u, reg(ctx, 2));
    }
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
