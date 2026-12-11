// 0x1CD870 Ctor6A00B0(obj, data): constructor: 0x1AE5A0(obj, data) (the base class); obj+0x260..+0x270 and
// +0x290..+0x298 = 0, +0x258 = 0x6A00B0 (its table), +0x274 = 11; obj+0x260 = 0x1B6D10(0x2023C0(0x1C, 2)) (a new
// part); fills the 0x18 bytes at +0x278 with 11; reads the string parameter 0x6A00A0 of data into a cleared 0x80-byte
// buffer on the stack (0x197CB0(data, name, buf, 0x80); 0xB0-byte frame, return address at +0x80, s1 at +0x90, s0 at
// +0xA0) and, when it is not empty, obj+0x268 = 0x206D58(buf, 0). Returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CD870, Ctor6A00B0, ps2x_decomp::Calls)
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
    setReg64(ctx, 16, data);
    setReg64(ctx, 17, obj64);
    call(rdram, ctx, runtime, 0x1AE5A0u);
    for (const uint32_t off : {0x260u, 0x264u, 0x268u, 0x26Cu, 0x270u, 0x290u, 0x294u, 0x298u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x6A00B0u);
    g.st32(obj + 0x274u, 0xBu);
    setReg(ctx, 2, 0xBu);
    setReg(ctx, 3, 0x6A00B0u);
    call(rdram, ctx, runtime, 0x2023C0u, {0x1Cu, 2u});
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1B6D10u);
    g.st32(obj + 0x260u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x278u, 0xBu, 0x18u});
    call(rdram, ctx, runtime, 0x3124F4u, {f.at(0), 0u, 0x80u});
    setReg64(ctx, 4, data);
    setReg(ctx, 5, 0x6A00A0u);
    setReg(ctx, 6, f.at(0));
    setReg(ctx, 7, 0x80u);
    call(rdram, ctx, runtime, 0x197CB0u);
    const uint32_t first = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(f.at(0)))));
    setReg(ctx, 3, first);
    setReg(ctx, 4, f.at(0));
    if (first != 0)
    {
        call(rdram, ctx, runtime, 0x206D58u, {f.at(0), 0u});
        g.st32(obj + 0x268u, reg(ctx, 2));
    }
    std::memcpy(&ctx->r[16], s, 32);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
