// 0x1E9F70 NewKeyTable(count): allocates 0x80 + count * 0x50 bytes through the allocator whose function is the first
// word of what 0x24CB50() gives (called with (size, 0)); returns 0 when that fails. Clears +0..+8, +0x50..+0x68, sets
// +0x6C = count (a negative count counts as 0) and +0x70 = the entries right after the 0x80-byte header (0 when there
// are none), clearing +0..+0xC of each 0x50-byte entry. Returns the table. 0x20-byte frame: return address at +0, s0
// at +0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E9F70, NewKeyTable, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int64_t n64 = static_cast<int64_t>(reg64(ctx, 4));
    const uint64_t count64 = n64 > -1 ? static_cast<uint64_t>(n64) : 0u;
    const int32_t count = static_cast<int32_t>(count64);
    Frame f(ctx, 0x20);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x10), s0[0]);
    g.st64(f.at(0x18), s0[1]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 16, count64);
    setReg(ctx, 2, n64 > -1 ? 1u : 0u);
    call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t alloc = g.ld32(reg(ctx, 2));
    setReg(ctx, 2, alloc);
    call(rdram, ctx, runtime, alloc, {static_cast<uint32_t>(count) * 0x50u + 0x80u, 0u});
    const uint64_t t64 = reg64(ctx, 2);
    const uint32_t t = static_cast<uint32_t>(t64);
    setReg64(ctx, 5, t64);
    if (t64 != 0)
    {
        for (const uint32_t off : {0u, 4u, 8u, 0x54u, 0x58u, 0x5Cu, 0x60u, 0x64u, 0x68u})
            g.st32(t + off, 0);
        g.st32(t + 0x6Cu, static_cast<uint32_t>(count));
        g.st32(t + 0x50u, 0);
        if (count > 0)
        {
            g.st32(t + 0x70u, t + 0x80u);
            setReg(ctx, 2, t + 0x80u);
            uint32_t at = 0;
            for (int32_t left = count; left != 0; --left, at += 0x50u)
            {
                g.st32(at + g.ld32(t + 0x70u) + 4u, 0);
                g.st32(at + g.ld32(t + 0x70u), 0);
                g.st32(at + g.ld32(t + 0x70u) + 0xCu, 0);
                const uint32_t e = at + g.ld32(t + 0x70u);
                g.st32(e + 8u, 0);
                setReg(ctx, 2, e);
                setReg(ctx, 3, at + g.ld32(t + 0x70u));
            }
            setReg(ctx, 4, 0);
            setReg(ctx, 6, at);
        }
        else
            g.st32(t + 0x70u, 0);
    }
    std::memcpy(&ctx->r[16], s0, 16);
    setReg64(ctx, 2, t64);
    retVoid(ctx);
}
