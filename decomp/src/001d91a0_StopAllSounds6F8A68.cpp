// 0x1D91A0 StopAllSounds6F8A68(): 0x2DA708(handle, 0, 0) for each of the 64 handles at 0x6F8A68 (8 bytes apart, the
// word after each cleared), 0x2E0460(), 0x2DA708(handle, 0, 0) for the 15 handles at 0x6F8C68 (4 bytes apart); then,
// when the word at 0x3382F0 is set, clears the word at 0x3382F4 and releases the handle in the word at 0x6B4318 (unless
// it is the empty handle in the word at 0x701A70 or its first word is 0: 0x1FF460(&{handle, 0}) on the stack; 0x40-byte
// frame, return address at +0x10, s1 at +0x20, s0 at +0x30).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D91A0, StopAllSounds6F8A68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    for (uint32_t i = 0; i < 64; ++i)
    {
        const uint32_t p = 0x6F8A68u + i * 8u;
        setReg(ctx, 16, p);
        setReg(ctx, 17, i + 1);
        call(rdram, ctx, runtime, 0x2DA708u, {g.ld32(p), 0u, 0u});
        g.st32(p + 4u, 0);
    }
    setReg(ctx, 17, 0);
    call(rdram, ctx, runtime, 0x2E0460u);
    for (uint32_t i = 0; i < 15; ++i)
    {
        const uint32_t p = 0x6F8C68u + i * 4u;
        setReg(ctx, 16, p);
        setReg(ctx, 17, i + 1);
        setReg(ctx, 2, 0x700000u);
        call(rdram, ctx, runtime, 0x2DA708u, {g.ld32(p), 0u, 0u});
    }
    setReg(ctx, 2, 0x6B0000u);
    if (g.ld32(0x3382F0u) != 0)
    {
        const uint32_t handle = g.ld32(0x6B4318u);
        const uint32_t empty = g.ld32(0x701A70u);
        g.st32(0x3382F4u, 0);
        setReg(ctx, 2, empty);
        if (handle == empty)
        {
            std::memcpy(&ctx->r[16], s, 32);
            return retVoid(ctx);
        }
        const uint32_t first = g.ld32(handle);
        setReg(ctx, 2, first);
        if (first != 0)
        {
            g.st32(f.at(0), handle);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {f.at(0), handle});
        }
    }
    std::memcpy(&ctx->r[16], s, 32);
    retVoid(ctx);
}
