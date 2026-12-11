// 0x1B42C0 Load_1B42C0(_, name): e = 0x203EA8(0x204530(), name); without it 0. Otherwise the pair {e+0x18, e+0x1C}
// opens s = 0x24DAB8(3, 1, pair), d = 0x206A58(s), r = 0x2286C0(d+4, d+8, d+0xC, 0x504), then 0x2287C8(r, 0, 1),
// 0x228198(r, d), 0x2282C0(r), 0x24D9A8(s, 0), 0x226E58(d). Returns r.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B42C0, Load_1B42C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 1);
    Frame f(ctx, 0x50);
    uint64_t q[6];
    std::memcpy(q, &ctx->r[16], 48);
    g.st64(f.at(0x40u), q[0]); // the prologue's saves, which 0x24DAB8 sees next to the pair
    g.st64(f.at(0x48u), q[1]);
    g.st64(f.at(0x30u), q[2]);
    g.st64(f.at(0x38u), q[3]);
    g.st64(f.at(0x20u), q[4]);
    g.st64(f.at(0x28u), q[5]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    const uint32_t set = call(rdram, ctx, runtime, 0x204530u, {});
    const uint32_t e = call(rdram, ctx, runtime, 0x203EA8u, {set, name});
    setReg(ctx, 6, f.at(0));
    if (e == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 3, g.ld32(e + 0x1Cu));
    g.st32(f.at(4u), g.ld32(e + 0x1Cu));
    g.st32(f.at(0), g.ld32(e + 0x18u));
    const uint32_t s = call(rdram, ctx, runtime, 0x24DAB8u, {3, 1, f.at(0)});
    const uint32_t d = call(rdram, ctx, runtime, 0x206A58u, {s});
    const uint32_t r = call(rdram, ctx, runtime, 0x2286C0u, {g.ld32(d + 4u), g.ld32(d + 8u), g.ld32(d + 0xCu), 0x504u});
    call(rdram, ctx, runtime, 0x2287C8u, {r, 0, 1});
    call(rdram, ctx, runtime, 0x228198u, {r, d});
    call(rdram, ctx, runtime, 0x2282C0u, {r});
    call(rdram, ctx, runtime, 0x24D9A8u, {s, 0});
    call(rdram, ctx, runtime, 0x226E58u, {d});
    ret(ctx, r);
}
