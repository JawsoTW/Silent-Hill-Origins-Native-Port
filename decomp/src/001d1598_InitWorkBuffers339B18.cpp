// 0x1D1598 InitWorkBuffers339B18(): once (while the word at 0x339B18 is 0): 0x339B18 = a cleared 0xBB8-byte block
// (0x202220, 0x3124F4), 0x339B1C = 0, 0x339B20 = a 0x40-byte block; copies the name in the word at 0x339B4C
// (0x206D58(name, 0)) and, when it has a '*', puts 'n' there and after it '4' or 'w' (0x1B22E8() 0 or not); then
// 0x339B10 = 0x1B42C0(word +0x148 of the object in the word at 0x339168, copy) and frees the copy (0x202350) when it
// is set. 0x30-byte frame: return address at +0, s1 at +0x10, s0 at +0x20.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D1598, InitWorkBuffers339B18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x20), s[0]);
    g.st64(f.at(0x28), s[1]);
    g.st64(f.at(0x10), s[2]);
    g.st64(f.at(0x18), s[3]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg(ctx, 17, 0x340000u);
    const uint32_t done = g.ld32(0x339B18u);
    setReg(ctx, 2, done);
    if (done == 0)
    {
        setReg(ctx, 16, 0x340000u);
        call(rdram, ctx, runtime, 0x202220u, {0xBB8u});
        const uint32_t work = reg(ctx, 2);
        g.st32(0x339B18u, work);
        call(rdram, ctx, runtime, 0x3124F4u, {work, 0u, 0xBB8u});
        g.st32(0x339B1Cu, 0);
        setReg(ctx, 3, 0x340000u);
        call(rdram, ctx, runtime, 0x202220u, {0x40u});
        g.st32(0x339B20u, reg(ctx, 2));
        setReg(ctx, 3, 0x340000u);
        call(rdram, ctx, runtime, 0x206D58u, {g.ld32(0x339B4Cu), 0u});
        const uint64_t copy = reg64(ctx, 2);
        setReg64(ctx, 16, copy);
        setReg64(ctx, 4, copy);
        setReg(ctx, 5, 0x2Au);
        call(rdram, ctx, runtime, 0x3126DCu);
        const uint32_t star = reg(ctx, 2);
        setReg(ctx, 3, 0x6Eu);
        if (reg64(ctx, 2) != 0)
        {
            setReg(ctx, 17, star + 1);
            g.st8(star, 0x6Eu);
            call(rdram, ctx, runtime, 0x1B22E8u);
            const uint8_t c = reg64(ctx, 2) == 0 ? 0x34u : 0x77u;
            setReg(ctx, 3, c);
            g.st8(star + 1, c);
        }
        const uint32_t owner = g.ld32(0x339168u);
        setReg(ctx, 2, 0x340000u);
        setReg(ctx, 3, owner);
        setReg64(ctx, 5, copy);
        setReg(ctx, 4, g.ld32(owner + 0x148u));
        call(rdram, ctx, runtime, 0x1B42C0u);
        g.st32(0x339B10u, reg(ctx, 2));
        setReg(ctx, 3, 0x340000u);
        if (copy != 0)
        {
            setReg64(ctx, 4, copy);
            call(rdram, ctx, runtime, 0x202350u);
        }
    }
    std::memcpy(&ctx->r[16], s, 32);
    retVoid(ctx);
}
