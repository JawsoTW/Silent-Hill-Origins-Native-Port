// 0x1BBEC0 Open_1BBEC0(obj): sound *0x6B43B8 plays (0x1FF460 on {sound, 0}) unless it is the current one (*0x701A70)
// or its first word is 0; w = 0x1B2650(obj+0x44, 0x69D5B8) gets method 0xCC (vtable at +0x258) with the first word
// of entry +0x320 in the list at obj+0x2DC (next at +4), or the word at 0 when there is no such entry; then
// 0x1AE9B0(obj, 8, 1.0f).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BBEC0, Open_1BBEC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x30);
    uint64_t q[2];
    std::memcpy(q, &ctx->r[16], 16);
    g.st64(f.at(0x20u), q[0]); // the prologue's saves, which 0x1FF460 sees next to {sound, 0}
    g.st64(f.at(0x28u), q[1]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    const uint32_t sound = g.ld32(0x6B43B8u);
    setReg(ctx, 5, sound);
    setReg(ctx, 2, g.ld32(0x701A70u));
    setReg(ctx, 3, 0x700000u);
    if (sound != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(sound));
        if (g.ld32(sound) != 0)
        {
            g.st32(f.at(0), sound);
            g.st32(f.at(4u), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
        }
    }
    const uint32_t w = call(rdram, ctx, runtime, 0x1B2650u, {g.ld32(obj + 0x44u), 0x69D5B8u});
    const uint32_t vt = g.ld32(w + 0x258u);
    const uint32_t self = w + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xC8u))));
    uint32_t node = g.ld32(g.ld32(obj + 0x2DCu) + 4u);
    uint32_t index = 0;
    setReg(ctx, 3, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xC8u)))));
    if (node != 0)
    {
        const uint32_t want = g.ld32(obj + 0x320u);
        setReg(ctx, 3, want);
        while (index != want)
        {
            node = g.ld32(node + 4u);
            ++index;
            if (node == 0)
                break;
        }
    }
    setReg(ctx, 6, index);
    setReg(ctx, 7, vt + 0xC8u);
    const uint32_t fn = g.ld32(vt + 0xCCu);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {self, g.ld32(node)});
    ctx->f[12] = 1.0f;
    call(rdram, ctx, runtime, 0x1AE9B0u, {obj, 8});
    retVoid(ctx);
}
