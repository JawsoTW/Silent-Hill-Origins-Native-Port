// 0x1DB3E0 RebindSlot_1DB3E0(name, slot, motions, effects): for slot 0 or 1 of the set named name (0x1DCC38, else
// created with 0x1DAD00), releases (0x276428) and clears every bound handle and binds new ones: the +4 motion
// entries (handles +0x18[slot], ids +0x2C) through 0x1E0468(id) and 0x1DDBE8(motions, index), each into a new
// 0x276380(1, 0x18) handle with 0x275570(handle, motion); the +0 effect entries (handles +0xC[slot], names +0x20)
// through 0x2EF700(name, 0) (the found item's *+0 gives +0x14) and 0x2EEB08(effects, that), each into a new
// 0x276380(0x276338(effect), 0x20) handle. A source that is 0 only clears. Ends with 0x1DCCA8(name, set). Returns
// early for no name (v0 as it was), a slot outside 0..1 (1 below 0, 0 above), no motions and no effects (1) or no
// set (0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DB3E0, RebindSlot_1DB3E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), motions = arg(ctx, 2), effects = arg(ctx, 3);
    const int32_t slot = static_cast<int32_t>(arg(ctx, 1));
    Frame f(ctx, 0xB0);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        const uint32_t offs[9] = {0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s7, fp
        for (uint32_t k = 0; k < 9; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
        g.st32(f.at(0), name);
    }
    if (name == 0)
    {
        retVoid(ctx);
        return;
    }
    if (slot < 0 || slot >= 2)
    {
        ret(ctx, slot < 0 ? 1u : 0u);
        return;
    }
    if (motions == 0 && effects == 0)
    {
        ret(ctx, 1);
        return;
    }
    uint32_t set = call(rdram, ctx, runtime, 0x1DCC38u, {name});
    if (set == 0)
    {
        set = call(rdram, ctx, runtime, 0x1DAD00u, {name});
        if (set == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    auto release = [&](uint32_t handles, int32_t i)
    {
        const uint32_t h = g.ld32(handles) + static_cast<uint32_t>(i) * 4u;
        if (g.ld32(h) != 0)
        {
            call(rdram, ctx, runtime, 0x276428u, {g.ld32(h)});
            g.st32(g.ld32(handles) + static_cast<uint32_t>(i) * 4u, 0);
        }
    };
    auto bind = [&](uint32_t handles, int32_t i, uint32_t handle, uint32_t what)
    {
        g.st32(g.ld32(handles) + static_cast<uint32_t>(i) * 4u, handle);
        const uint32_t stored = g.ld32(g.ld32(handles) + static_cast<uint32_t>(i) * 4u);
        if (stored != 0)
            call(rdram, ctx, runtime, 0x275570u, {stored, what});
    };
    const int32_t motionCount = static_cast<int32_t>(g.ld32(set + 4u));
    const uint32_t motionHandles = set + 0x18u + static_cast<uint32_t>(slot) * 4u;
    for (int32_t i = 0; i < motionCount; ++i)
    {
        release(motionHandles, i);
        if (motions == 0)
            continue;
        const int32_t index = static_cast<int32_t>(call(rdram, ctx, runtime, 0x1E0468u, {g.ld32(g.ld32(set + 0x2Cu) + static_cast<uint32_t>(i) * 4u)}));
        if (index < 0)
            continue;
        const uint32_t motion = call(rdram, ctx, runtime, 0x1DDBE8u, {motions, static_cast<uint32_t>(index)});
        if (motion == 0)
            continue;
        bind(motionHandles, i, call(rdram, ctx, runtime, 0x276380u, {1, 0x18u}), motion);
    }
    const int32_t effectCount = static_cast<int32_t>(g.ld32(set));
    const uint32_t effectHandles = set + 0xCu + static_cast<uint32_t>(slot) * 4u;
    for (int32_t i = 0; i < effectCount; ++i)
    {
        release(effectHandles, i);
        if (effects == 0)
            continue;
        const uint32_t found = call(rdram, ctx, runtime, 0x2EF700u, {g.ld32(g.ld32(set + 0x20u) + static_cast<uint32_t>(i) * 4u), 0});
        const uint32_t key = found != 0 ? g.ld32(g.ld32(found) + 0x14u) : 0u;
        const uint32_t effect = call(rdram, ctx, runtime, 0x2EEB08u, {effects, key});
        if (effect == 0)
            continue;
        const uint32_t kind = call(rdram, ctx, runtime, 0x276338u, {effect});
        bind(effectHandles, i, call(rdram, ctx, runtime, 0x276380u, {kind, 0x20u}), effect);
    }
    call(rdram, ctx, runtime, 0x1DCCA8u, {name, set});
    retVoid(ctx);
}
