// 0x264E90 NewPointerArray(holder, n): replaces the array at *holder: an old one is destroyed (0x264DD8(old)) and
// *holder cleared; a new one {n, n zeroed words} comes from the engine's malloc (0x730FC8+0x108)(n*4+4, 0x3050D) and is
// stored at *holder (0 when that fails). Returns holder. 0x30-byte frame: ra at +0, s1 at +0x10, s0 at +0x20.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x264E90, NewPointerArray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t holder64 = reg64(ctx, 4), n64 = reg64(ctx, 5);
    const uint32_t holder = static_cast<uint32_t>(holder64), n = static_cast<uint32_t>(n64);
    Frame f(ctx, 0x30);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], sizeof s);
    g.st64(f.at(0x20), s[0]);
    g.st64(f.at(0x28), s[1]);
    g.st64(f.at(0x10), s[2]);
    g.st64(f.at(0x18), s[3]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    setReg64(ctx, 16, holder64);
    setReg64(ctx, 17, n64);
    const uint32_t old = g.ld32(holder);
    setReg(ctx, 4, old);
    if (old != 0)
        call(rdram, ctx, runtime, 0x264DD8u);
    g.st32(holder, 0);
    const uint32_t alloc = g.ld32(0x7310D0u);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, alloc);
    call(rdram, ctx, runtime, alloc, {(n << 2) + 4u, 0x3050Du});
    const uint32_t array = reg(ctx, 2);
    g.st32(holder, array);
    if (array != 0)
    {
        g.st32(array, n);
        call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(holder) + 4u, 0u, n << 2});
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, ra);
    setReg64(ctx, 2, holder64);
    retVoid(ctx);
}
