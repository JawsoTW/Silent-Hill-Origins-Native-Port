// 0x2D6C50 UpdateBoneMatrix (b): with the bone n = b->+0x10->+4 and its matrix out = b->+0x10->+8: out = the model's matrix n->+4 (64 bytes
// each in n->+0->+0x10->+0), then 0x24BCD0(out, &-pivot, 1, that source) with pivot = n->+8..+0x10 (on the stack) and
// 0x24B650(out); returns b
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2D6C50, UpdateBoneMatrix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t b64 = reg64(ctx, 4);
    const uint32_t link = g.ld32(static_cast<uint32_t>(b64) + 0x10);
    const uint32_t n = g.ld32(link + 4);
    Frame frame(ctx, 0x40);
    const uint32_t pivot = frame.at(0);
    g.stf(pivot + 0, neg_s(g.ldf(n + 8)));
    g.stf(pivot + 4, neg_s(g.ldf(n + 0xC)));
    ctx->f[0] = neg_s(g.ldf(n + 0x10));
    g.stf(pivot + 8, ctx->f[0]);
    const uint32_t out = g.ld32(link + 8);
    const uint32_t src = (g.ld32(n + 4) << 6) + g.ld32(g.ld32(g.ld32(n) + 0x10));
    for (uint32_t row = 0; row < 0x40; row += 0x10) // lq / sq: whole 16-byte rows (the low four address bits are ignored)
    {
        const uint32_t from = (src + row) & ~15u, to = (out + row) & ~15u;
        const uint64_t lo = g.ld64(from), hi = g.ld64(from + 8);
        g.st64(to, lo);
        g.st64(to + 8, hi);
    }
    jal(rdram, ctx, runtime, 0x24BCD0u, {out, pivot, 1u, src});
    jal(rdram, ctx, runtime, 0x24B650u, {out});
    setReg64(ctx, 2, b64);
    retVoid(ctx);
}
