// 0x1DD3D0 BeginDraw33E664Alpha(obj): saves settings 2 and 3 (0x2314C0(n, &old), both on the stack: 0x50-byte frame,
// return address at +0x10, s2..s0 at +0x20..+0x40), sets 2 to (obj's slot word << 23 & 0xFF000000) | 0x68 and 3 to
// 0x80B (0x2312A8); when obj is set calls the hook in the word at 0x33E670 with obj and sets +0x1C of its slot (obj +
// word at 0x33E664) to 1; then puts both settings back.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD3D0, BeginDraw33E664Alpha, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x50);
    uint64_t s[6];
    std::memcpy(s, &ctx->r[16], 48);
    g.st64(f.at(0x40), s[0]);
    g.st64(f.at(0x48), s[1]);
    g.st64(f.at(0x30), s[2]);
    g.st64(f.at(0x38), s[3]);
    g.st64(f.at(0x20), s[4]);
    g.st64(f.at(0x28), s[5]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg(ctx, 18, 0x340000u);
    setReg64(ctx, 17, obj64);
    const uint32_t alpha = (g.ld32(obj + g.ld32(0x33E664u)) << 23 & 0xFF000000u) | 0x68u;
    setReg(ctx, 16, alpha);
    setReg(ctx, 3, 0xFF000000u);
    call(rdram, ctx, runtime, 0x2314C0u, {2u, f.at(0)});
    call(rdram, ctx, runtime, 0x2314C0u, {3u, f.at(4)});
    call(rdram, ctx, runtime, 0x2312A8u, {2u, alpha});
    call(rdram, ctx, runtime, 0x2312A8u, {3u, 0x80Bu});
    setReg(ctx, 2, g.ld32(0x33E664u));
    if (obj64 != 0)
    {
        const uint32_t slot = obj + g.ld32(0x33E664u);
        setReg(ctx, 16, slot);
        setReg(ctx, 3, 0x340000u);
        const uint32_t hook = g.ld32(0x33E670u);
        setReg(ctx, 2, hook);
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, hook);
        g.st32(slot + 0x1Cu, 1);
        setReg(ctx, 2, 1);
    }
    call(rdram, ctx, runtime, 0x2312A8u, {2u, g.ld32(f.at(0))});
    call(rdram, ctx, runtime, 0x2312A8u, {3u, g.ld32(f.at(4))});
    std::memcpy(&ctx->r[16], s, 48);
    retVoid(ctx);
}
