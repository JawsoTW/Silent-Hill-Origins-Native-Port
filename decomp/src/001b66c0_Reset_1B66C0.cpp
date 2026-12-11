// 0x1B66C0 Reset_1B66C0(obj): UpdateFlag14From17E428(obj); +0x260 = 0, +0x29C = 0.0; AddPick_1B6260(obj);
// +0x2A0 = +0x2A4 = 0, +0x268 = 2. Then Call1807D8On6BFA38(name, 1) with the name 0x69C9E8 / 0x69C9F0 / 0x69C9F8 for
// the first of the floats 11, 10, 12 (GetFloat6BF9A0) above 0, or 0 when none is.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B66C0, Reset_1B66C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const float savedF20 = ctx->f[20];
    ctx->f[20] = 0.0f; // the game keeps its 0.0 in f20 while its callees run
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEF80u);
    g.st32(obj + 0x260u, 0);
    g.stf(obj + 0x29Cu, 0.0f);
    call(rdram, ctx, runtime, 0x1B6260u, {obj});
    g.st32(obj + 0x2A0u, 0);
    g.st32(obj + 0x2A4u, 0);
    g.st32(obj + 0x268u, 2);
    uint32_t name = 0;
    static const struct { uint32_t index, name; } kChoices[] = {{11, 0x69C9E8u}, {10, 0x69C9F0u}, {12, 0x69C9F8u}};
    for (const auto &c : kChoices)
    {
        call(rdram, ctx, runtime, 0x17E428u, {c.index});
        if (0.0f < ctx->f[0])
        {
            name = c.name;
            break;
        }
    }
    call(rdram, ctx, runtime, 0x180DF8u, {name, 1u});
    ctx->f[20] = savedF20;
    retVoid(ctx);
}
