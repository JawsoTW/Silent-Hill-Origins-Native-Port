// 0x1D5C00 InitTexDict6A12B0(obj): 0x1D2C70(obj) (the base class), +8 = 0x6A12B0 (its table); 0x2F0DC8(0x40),
// +0xC = 0x3211B0(0x321210(), 0x41); clears +0x10, +0x14, +0x18, +0x88, +0x8C and the words at 0x6F8838, 0x6F8834;
// +0x84 = a cleared 0x2600-byte block (0x202490(0x2600, 2), 0x3124F4); 0x1D6368(obj); +0x50, +0x54, +0x58 =
// 0xDEADF00D, clears 0x34 bytes at +0x1C, the words at 0x6F8828..0x6F8830 and +0x94..+0x9C. Returns obj (whole
// register). 0x20-byte frame: return address at +0, s0 at +0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D5C00, InitTexDict6A12B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x20);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x10), s0[0]);
    g.st64(f.at(0x18), s0[1]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 16, obj64);
    call(rdram, ctx, runtime, 0x1D2C70u);
    g.st32(obj + 8u, 0x6A12B0u);
    setReg(ctx, 3, 0x6A12B0u);
    call(rdram, ctx, runtime, 0x2F0DC8u, {0x40u});
    call(rdram, ctx, runtime, 0x321210u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0x41u);
    call(rdram, ctx, runtime, 0x3211B0u);
    g.st32(obj + 0xCu, reg(ctx, 2));
    g.st32(obj + 0x10u, 0);
    g.st32(0x6F8838u, 0);
    g.st32(0x6F8834u, 0);
    for (const uint32_t off : {0x88u, 0x8Cu, 0x14u, 0x18u})
        g.st32(obj + off, 0);
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 3, 0x700000u);
    call(rdram, ctx, runtime, 0x202490u, {0x2600u, 2u});
    const uint32_t block = reg(ctx, 2);
    g.st32(obj + 0x84u, block);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x2600u);
    call(rdram, ctx, runtime, 0x3124F4u);
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, 0x1D6368u);
    g.st32(obj + 0x58u, 0xDEADF00Du);
    g.st32(obj + 0x50u, 0xDEADF00Du);
    g.st32(obj + 0x54u, 0xDEADF00Du);
    setReg(ctx, 2, 0xDEADF00Du);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x1Cu, 0u, 0x34u});
    g.st32(0x6F882Cu, 0);
    g.st32(0x6F8828u, 0);
    g.st32(0x6F8830u, 0);
    for (const uint32_t off : {0x94u, 0x98u, 0x9Cu})
        g.st32(obj + off, 0);
    std::memcpy(&ctx->r[16], s0, 16);
    setReg(ctx, 3, 0x700000u);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
