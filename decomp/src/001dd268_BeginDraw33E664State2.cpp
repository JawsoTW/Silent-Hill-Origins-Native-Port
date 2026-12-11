// 0x1DD268 BeginDraw33E664State2(obj): sets render states (10, 5) and (11, 2) through the function in the word at
// 0x730FE8 (RwEngineInstance); saves setting 2 (0x2314C0(2, &old), old on the stack: 0x40-byte frame, return address
// at +0x10, s1 at +0x20, s0 at +0x30) and sets it to the word at 0x33E678 (0x2312A8); if obj is set, calls the hook in
// the word at 0x33E670 with obj and sets the word at +0x1C of its slot (obj + word at 0x33E664) to 1; then puts
// setting 2 back (0x2312A8(2, old)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD268, BeginDraw33E664State2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    uint32_t fn = g.ld32(0x730FE8u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0xAu, 5u});
    fn = g.ld32(0x730FE8u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0xBu, 2u});
    call(rdram, ctx, runtime, 0x2314C0u, {2u, f.at(0)});
    setReg(ctx, 3, 0x340000u);
    call(rdram, ctx, runtime, 0x2312A8u, {2u, g.ld32(0x33E678u)});
    setReg(ctx, 2, 0x340000u);
    if (obj64 != 0)
    {
        const uint32_t slot = obj + g.ld32(0x33E664u);
        setReg(ctx, 3, 0x340000u);
        const uint32_t hook = g.ld32(0x33E670u);
        setReg(ctx, 2, hook);
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, hook);
        g.st32(slot + 0x1Cu, 1);
        setReg(ctx, 2, 1);
    }
    call(rdram, ctx, runtime, 0x2312A8u, {2u, g.ld32(f.at(0))});
    retVoid(ctx);
}
