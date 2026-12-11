// 0x1DC028 PickDrawFn33E664(obj): when obj+0x18 (a mesh) is set, counts into obj's slot (obj + word at 0x33E664)
// with 0x256598(mesh, test, &count): +0xC by 0x1DCCD8 and +0x10 by 0x1DCD18. Then picks obj's draw function
// (+0x48): with no +0x10 count, 0x1DC350 when +0xC > 0 else 0x1DC240; with a +0x10 count > 0, 0x1DC470 when it is
// 0x10000 or more else 0x1DCC80; a negative +0x10 count changes nothing. 0x40-byte frame: return address at +0, s2..s0
// at +0x10..+0x30. v0 = the function picked (or the slot address).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DC028, PickDrawFn33E664, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x40);
    uint64_t s[6];
    std::memcpy(s, &ctx->r[16], 48);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), s[4]);
    g.st64(f.at(0x18), s[5]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 16, obj64);
    setReg(ctx, 18, 0x340000u);
    const uint32_t mesh = g.ld32(obj + 0x18u);
    setReg(ctx, 17, mesh);
    if (mesh != 0)
    {
        call(rdram, ctx, runtime, 0x256598u, {mesh, 0x1DCCD8u, obj + g.ld32(0x33E664u) + 0xCu});
        call(rdram, ctx, runtime, 0x256598u, {mesh, 0x1DCD18u, obj + g.ld32(0x33E664u) + 0x10u});
    }
    const uint32_t slot = obj + g.ld32(0x33E664u);
    const int32_t second = static_cast<int32_t>(g.ld32(slot + 0x10u));
    setReg(ctx, 3, static_cast<uint32_t>(second));
    setReg(ctx, 2, slot);
    uint32_t fn;
    if (second == 0)
        fn = static_cast<int32_t>(g.ld32(slot + 0xCu)) <= 0 ? 0x1DC240u : 0x1DC350u;
    else if (second <= 0)
    {
        std::memcpy(&ctx->r[16], s, 48);
        return retVoid(ctx);
    }
    else
        fn = (static_cast<uint32_t>(second) & 0xFFFF0000u) != 0 ? 0x1DC470u : 0x1DCC80u;
    g.st32(obj + 0x48u, fn);
    setReg(ctx, 2, fn);
    std::memcpy(&ctx->r[16], s, 48);
    retVoid(ctx);
}
