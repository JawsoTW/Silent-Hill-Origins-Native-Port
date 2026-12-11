// 0x2428D0 UploadTwoMatrices2428D0(a0, a1, first, second): when 0x2423F8(a0, 1, a1) agrees, adds to the packet at
// 0x6B412C a DMA tag (0x1000000A with its VIF words), a VIF unpack header, the two 4x4 matrices first and second
// and the quadword at 0x5C0FE0, keeps the end at [gp-0x6F44] and runs 0x242380. Returns 0 when 0x2423F8 says no,
// else what 0x242380 gives. (lq / sq ignore the low 4 address bits, as on the EE.)
#include "ps2x_decomp.h"
#include <cstring>

namespace
{
void copyQword(uint8_t *rdram, uint32_t to, uint32_t from) // lq + sq
{
    std::memmove(ps2x_decomp::mem(rdram, to & ~15u), ps2x_decomp::mem(rdram, from & ~15u), 16);
}
void sq(const ps2x_decomp::Guest &g, uint32_t addr, uint64_t lo, uint64_t hi)
{
    addr &= ~15u;
    g.st64(addr, lo);
    g.st64(addr + 8u, hi);
}
} // namespace

PS2X_DECOMP(0x2428D0, UploadTwoMatrices2428D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t first = arg(ctx, 2), second = arg(ctx, 3), gp = reg(ctx, 28);
    Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    if (call(rdram, ctx, runtime, 0x2423F8u, {arg(ctx, 0), 1u, arg(ctx, 1)}) == 0)
        return ret(ctx, 0);
    uint32_t at = g.ld32(0x6B412Cu);
    sq(g, at, 0x1000000Aull, 0x0100040404000001ull); // DMA cnt tag, 10 quadwords
    at += 0x10u;
    g.st32(0x6B412Cu, at);
    sq(g, at, 0xC000C00020000000ull, 0x7C08800000000000ull);
    for (uint32_t i = 0; i < 9; ++i)
    {
        g.st32(0x6B412Cu, at + 0x10u * (i + 1));
        const uint32_t from = i < 4 ? first + 0x10u * i : i < 8 ? second + 0x10u * (i - 4) : 0x5C0FE0u;
        copyQword(rdram, at + 0x10u * (i + 1), from);
    }
    g.st32(gp - 0x6F44u, at + 0xA0u);
    std::memcpy(&ctx->r[2], mem(rdram, 0x5C0FE0u), 16); // v0 / v1 as the copies leave them
    setReg(ctx, 3, at + 0x90u);
    call(rdram, ctx, runtime, 0x242380u, {at, 0x5C0FE0u});
    retVoid(ctx);
}
