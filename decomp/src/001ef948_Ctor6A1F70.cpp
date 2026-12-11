// 0x1EF948 Ctor6A1F70(obj): +0 = 1, +4 = 0x6A35D0, 0x1E4928(obj+8) (a member), then +4 = 0x6A1F70 (its table),
// +0x1C = 1.0f, +0x20 = 0x200, +0x24 = 0x1C0, +0x48 = +0x4C = 1, +0x10, +0x14, +0x18, +0x28, +0x2C, +0x30 = 0;
// 0x1FF260(obj, 0x6F8918, 0, halfword at 0x33E834); 0x1FE690(0x6BF8B8, 0x6A1F40, 0) and 0x1FE690(0x6BF8C0, 0x6A1F58,
// 0). Returns obj (whole register). 0x30-byte frame: return address at +0, s1 at +0x10, s0 at +0x20.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EF948, Ctor6A1F70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x30);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x20), s[0]);
    g.st64(f.at(0x28), s[1]);
    g.st64(f.at(0x10), s[2]);
    g.st64(f.at(0x18), s[3]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 16, obj64);
    setReg(ctx, 17, 1);
    g.st32(obj, 1);
    g.st32(obj + 4u, 0x6A35D0u);
    setReg(ctx, 2, 0x6A35D0u);
    call(rdram, ctx, runtime, 0x1E4928u, {obj + 8u});
    ctx->f[0] = 1.0f;
    g.stf(obj + 0x1Cu, 1.0f);
    g.st32(obj + 0x20u, 0x200u);
    g.st32(obj + 4u, 0x6A1F70u);
    g.st32(obj + 0x4Cu, 1);
    g.st32(obj + 0x24u, 0x1C0u);
    g.st32(obj + 0x48u, 1);
    for (const uint32_t off : {0x10u, 0x14u, 0x18u, 0x28u, 0x2Cu, 0x30u})
        g.st32(obj + off, 0);
    setReg(ctx, 1, 0x3F800000u);
    setReg(ctx, 2, 0x200u);
    setReg(ctx, 3, 0x340000u);
    setReg64(ctx, 4, obj64);
    setReg(ctx, 5, 0x6F8918u);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, g.ld16(0x33E834u));
    call(rdram, ctx, runtime, 0x1FF260u);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BF8B8u, 0x6A1F40u, 0u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BF8C0u, 0x6A1F58u, 0u});
    std::memcpy(&ctx->r[16], s, 32);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
