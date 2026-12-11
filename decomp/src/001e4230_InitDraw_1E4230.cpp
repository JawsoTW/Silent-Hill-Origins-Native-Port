// 0x1E4230 InitDraw_1E4230(width, height): makes the 64x32 work texture 0x2286C0(0x40, 0x20, 0x20, 0x505) into
// *0x33E730 (0x247148(tex, 1), 0x22AD40(tex), its address from 0x247788(tex, &a, &b), kept as b & 0x3FFF), runs
// 0x1E3FA8(), then builds the draw parts 0x1E59C8 / 0x1E61E8 / 0x1E6450 / 0x1E61C8 (with the address) / 0x1E5E00
// (each in a new 0x202160 block of 0x18 / 0x10 / 0x2C / 0x28 / 0xC bytes) into 0x33E718..0x33E728, and once the
// part 0x1E7CA0 into *0x33E780 with its +8 = the address.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E4230, InitDraw_1E4230, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t width = arg(ctx, 0), height = arg(ctx, 1);
    Frame f(ctx, 0xB0);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x247788 sees next to its out-values
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(&q[16], &ctx->r[30], 16);
        const uint32_t at[9] = {0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s7, fp
        for (uint32_t k = 0; k < 9; ++k)
        {
            g.st64(f.at(at[k]), q[k * 2]);
            g.st64(f.at(at[k] + 8u), q[k * 2 + 1]);
        }
    }
    const uint32_t kTex = 0x33E730u;
    const uint32_t tex = call(rdram, ctx, runtime, 0x2286C0u, {0x40u, 0x20u, 0x20u, 0x505u});
    g.st32(kTex, tex);
    call(rdram, ctx, runtime, 0x247148u, {tex, 1});
    call(rdram, ctx, runtime, 0x22AD40u, {g.ld32(kTex)});
    call(rdram, ctx, runtime, 0x247788u, {g.ld32(kTex), f.at(0), f.at(4u)});
    const uint32_t addr = g.ld32(f.at(4u)) & 0x3FFFu;
    call(rdram, ctx, runtime, 0x1E3FA8u, {});
    struct Part { uint32_t size, init, slot; };
    static const Part kParts[] = {{0x18u, 0x1E59C8u, 0x33E718u}, {0x10u, 0x1E61E8u, 0x33E71Cu}, {0x2Cu, 0x1E6450u, 0x33E720u},
                                  {0x28u, 0x1E61C8u, 0x33E724u}, {0xCu, 0x1E5E00u, 0x33E728u}};
    uint32_t part = 0;
    for (const Part &p : kParts)
    {
        const uint32_t mem = call(rdram, ctx, runtime, 0x202160u, {p.size});
        part = p.init == 0x1E61C8u ? call(rdram, ctx, runtime, p.init, {mem, width, height, addr})
                                   : call(rdram, ctx, runtime, p.init, {mem, width, height});
        g.st32(p.slot, part);
    }
    const uint32_t kOnce = 0x33E780u;
    if (g.ld32(kOnce) != 0)
    {
        setReg(ctx, 3, g.ld32(kOnce));
        ret(ctx, part);
        return;
    }
    const uint32_t mem = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    part = call(rdram, ctx, runtime, 0x1E7CA0u, {mem, width, height});
    g.st32(kOnce, part);
    g.st32(part + 8u, addr);
    ret(ctx, part);
}
