// 0x1D5DE8 SetupTexDictName(obj, name): 0x1D65A8(obj, 0x6A0FF8), 0x1D65B8(obj, 0x6A1018), formats 0x6A0FD8 with name
// into a 0x400-byte buffer on the stack (0x313F10; 0x430-byte frame, return address at +0x400, s1 at +0x410, s0 at
// +0x420), then sets five entries with 0x1D6180(obj, kind, text, 0, 0, 0): 1 = name, 3 and 4 = the buffer, 0x14 =
// 0x6A1038, 0x12 = name.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D5DE8, SetupTexDictName, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), name = reg64(ctx, 5);
    Frame f(ctx, 0x430);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x420), s[0]);
    g.st64(f.at(0x428), s[1]);
    g.st64(f.at(0x410), s[2]);
    g.st64(f.at(0x418), s[3]);
    g.st64(f.at(0x400), reg64(ctx, 31));
    setReg64(ctx, 16, obj);
    setReg64(ctx, 17, name);
    setReg64(ctx, 4, obj);
    setReg(ctx, 5, 0x6A0FF8u);
    call(rdram, ctx, runtime, 0x1D65A8u);
    setReg64(ctx, 4, obj);
    setReg(ctx, 5, 0x6A1018u);
    call(rdram, ctx, runtime, 0x1D65B8u);
    setReg(ctx, 4, f.at(0));
    setReg(ctx, 5, 0x6A0FD8u);
    setReg64(ctx, 6, name);
    call(rdram, ctx, runtime, 0x313F10u);
    // One entry: 0x1D6180(obj, kind, text, 0, 0, 0).
    const auto entry = [&](uint32_t kind, uint64_t text)
    {
        setReg64(ctx, 4, obj);
        setReg(ctx, 5, kind);
        setReg64(ctx, 6, text);
        setReg(ctx, 7, 0);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, 0);
        call(rdram, ctx, runtime, 0x1D6180u);
    };
    entry(1, name);
    entry(3, f.at(0));
    entry(4, f.at(0));
    entry(0x14u, 0x6A1038u);
    entry(0x12u, name);
    std::memcpy(&ctx->r[16], s, 32);
    retVoid(ctx);
}
