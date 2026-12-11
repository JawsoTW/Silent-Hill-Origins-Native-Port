// 0x1DB0B0 CollectDrawn_1DB0B0(scene, out): for each object of the scene's list (+0x18: array +0x20, count
// +0x24): those 0x1E0468 accepts (not negative) go to out's array +0x2C while out+4 allows; those with a model
// (0x2EF700(obj, 0)) go to out's array +0x20 while out+0 allows, and by their kind (0x280B80: 5 = one, 6 = two
// matrices, capped by the model's +0x2C) get 0x1E02A8(obj) in +0x24 and its second matrix in +0x28.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DB0B0, CollectDrawn_1DB0B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scene = arg(ctx, 0), out = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t list = g.ld32(scene + 0x18u);
    if (list == 0)
    {
        retVoid(ctx);
        return;
    }
    const int32_t n = static_cast<int32_t>(g.ld32(list + 0x24u));
    if (n <= 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t drawn = 0, used = 0;
    for (int32_t i = 0; i < n; ++i)
    {
        const uint32_t obj = g.ld32(g.ld32(list + 0x20u) + static_cast<uint32_t>(i) * 4u);
        if (obj == 0)
            continue;
        if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x1E0468u, {obj})) >= 0 && static_cast<int32_t>(g.ld32(out + 4u)) > 0)
        {
            g.st32(g.ld32(out + 0x2Cu) + drawn * 4u, obj);
            ++drawn;
        }
        const uint32_t model = call(rdram, ctx, runtime, 0x2EF700u, {obj, 0});
        if (model == 0)
            continue;
        if (static_cast<int32_t>(g.ld32(out)) <= 0)
            continue;
        const uint32_t slot = used * 4u;
        g.st32(g.ld32(out + 0x20u) + slot, obj);
        const uint32_t kind = call(rdram, ctx, runtime, 0x280B80u, {obj});
        int32_t mode = kind == 6u ? 2 : kind == 5u ? 1 : 0;
        const int32_t limit = static_cast<int32_t>(g.ld32(model + 0x2Cu));
        if (limit < mode)
            mode = limit;
        setReg(ctx, 5, static_cast<uint32_t>(mode));
        setReg(ctx, 6, 2);
        if (mode == 1 || mode == 2)
        {
            const uint32_t mats = call(rdram, ctx, runtime, 0x1E02A8u, {obj});
            g.st32(g.ld32(out + 0x24u) + slot, mats);
            if (mode == 2)
                g.st32(g.ld32(out + 0x28u) + slot, mats + 0x40u);
        }
        ++used;
    }
    ret(ctx, 0);
}
