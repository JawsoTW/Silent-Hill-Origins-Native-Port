// 0x1F7E60 SoftDoubleRepack_1F7E60(a): unpacks a (64-bit, kept on the stack) with 0x1F7328 into {w0, w1, w2, ?,
// m (64-bit at +0x10)}, then returns 0x1F8120(w0, w1, w2, (m << 2) >> 32 (arithmetic), with bit 0 set when the low
// 30 bits of m are not all 0). (0x40-byte frame: a at +0x20, return address +0x30.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F7E60, SoftDoubleRepack_1F7E60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x40);
    g.st64(f.at(0x20), reg64(ctx, 4));
    g.st64(f.at(0x30), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x1F7328u, {f.at(0x20), f.at(0)});
    const uint64_t m = g.ld64(f.at(0x10));
    const uint64_t hi = static_cast<uint64_t>(static_cast<int64_t>(m << 2) >> 32);
    const uint32_t w0 = g.ld32(f.at(0)), w1 = g.ld32(f.at(4)), w2 = g.ld32(f.at(8));
    setReg(ctx, 4, w0);
    setReg(ctx, 5, w1);
    setReg(ctx, 6, w2);
    setReg64(ctx, 7, (m & 0x3FFFFFFFull) != 0 ? (hi | 1u) : hi);
    setReg64(ctx, 8, hi); // t0 (the 5th argument register) still holds it, as in the game
    call(rdram, ctx, runtime, 0x1F8120u);
    retVoid(ctx);
}
