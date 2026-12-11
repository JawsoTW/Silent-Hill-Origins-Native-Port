// 0x2381E0 ResetGsDrawState2381E0(): resets the cached draw state (gp-0x7B54 3, gp-0x7B58 2, 0x6B4140 2,
// 0x6B3F24 1, the 64-bit copies gp-0x7B78 0x60 / gp-0x7B70 the word at 0x5C0D38 / gp-0x7B60 8 / gp-0x7B80 0,
// 0x6B4134 / 0x6B4138 / 0x6B413C 0), makes room in the GS packet (0x22EF58(0x80000000, 7)) and writes an A+D GIFtag
// with six registers: 0x42 (ALPHA_1) the 0x5C0D38 word, 8 (TEX1_1) 0, 0x49 0, 0x3B 0x8000000000, 0x44 and 0x46 1;
// then 0x230338(6, 1) and 0x230338(8, 1). Gives back what the last call leaves in v0.
#include "ps2x_decomp.h"
#include <cstring>

namespace
{
void sq(const ps2x_decomp::Guest &g, uint32_t addr, uint64_t lo, uint64_t hi) // sq: the low 4 address bits are ignored
{
    addr &= ~15u;
    g.st64(addr, lo);
    g.st64(addr + 8u, hi);
}
} // namespace

PS2X_DECOMP(0x2381E0, ResetGsDrawState2381E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint64_t test = sext(g.ld32(0x5C0D38u));
    const uint64_t big = 0x6071243571603524ull;
    {
        Frame frame(ctx, 0x80);
        const int saved[] = {19, 22, 16, 18, 17, 20, 21};
        const uint32_t at[] = {0x40, 0x10, 0x70, 0x50, 0x60, 0x30, 0x20};
        for (int i = 0; i < 7; ++i)
            std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
        st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
        g.st32(gp - 0x7B54u, 3);
        g.st64(gp - 0x7B78u, 0x60);
        g.st32(0x6B4140u, 2);
        g.st32(0x6B3F24u, 1);
        g.st32(gp - 0x7B58u, 2);
        g.st64(gp - 0x7B70u, test);
        g.st64(gp - 0x7B60u, 8);
        g.st32(0x6B413Cu, 0);
        g.st32(0x6B4134u, 0);
        g.st32(0x6B4138u, 0);
        g.st64(gp - 0x7B80u, 0);
        setReg64(ctx, 8, test); // what the setup leaves in t0 / t1 for the call
        setReg64(ctx, 9, big);
        setReg(ctx, 2, 1);
        setReg(ctx, 3, 1);
        call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 7u, 2u, 8u});
    }
    uint32_t at = g.ld32(0x6B412Cu);
    sq(g, at, 0x1000000000008006ull, 0xE); // NLOOP 6, EOP, 1 register: A+D
    at += 0x10u;
    g.st32(0x6B412Cu, at);
    const uint64_t data[6][2] = {{test, 0x42}, {0, 8}, {0, 0x49}, {0x8000000000ull, 0x3B}, {big, 0x44}, {1, 0x46}};
    for (uint32_t i = 0; i < 6; ++i)
    {
        sq(g, at + 0x10u * i, data[i][0], data[i][1]);
        g.st32(0x6B412Cu, at + 0x10u * (i + 1));
    }
    call(rdram, ctx, runtime, 0x230338u, {6u, 1u});
    call(rdram, ctx, runtime, 0x230338u, {8u, 1u});
    retVoid(ctx); // v0: what 0x230338 left
}
