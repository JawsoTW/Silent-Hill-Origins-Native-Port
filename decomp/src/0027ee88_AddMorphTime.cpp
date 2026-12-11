// 0x27EE88 AddMorphTime(object, delta f12): advances the object's morph animation (the table at plugin block
// object + gp[-0x7804] + 4: +0 source, +4 total time, +8 current keys, +0xC slot times, +0x10 callback, +0x14 its
// data) by delta. For each slot (count from 0x27E428(object[0x18]), asked again on every pass) with a current key
// {start +0, end +4, duration +8, 1 / duration +0xC, next +0x10}: its time grows by delta and, while it passes the
// key's duration, moves on to the next key (source entries[slot].keys + next * 0x14; -1 ends the slot), noting a
// loop when the next key lies before the current one. The slot's value (block +0) is then interpolated
// start + time * (1 / duration) * (end - start). After a loop the callback(object, data) is called.
// Returns the object.
// PS2RECOMP-QUIRK: float adds / multiplies and compares; the f0-f3 left are the game's.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x27EE88, AddMorphTime, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const float delta = ctx->f[12];
    const uint32_t block = object + g.ld32(reg(ctx, 28) - 0x7804u);
    const uint32_t table = g.ld32(block + 4u);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3];

    f0 = add_s(ldf(table + 4u), delta);
    uint32_t keys = g.ld32(table + 8u), times = g.ld32(table + 0xCu);
    stf(table + 4u, f0);
    bool looped = false;
    uint32_t a2 = reg(ctx, 6), a3 = reg(ctx, 7), t0 = reg(ctx, 8), t1 = reg(ctx, 9);
    for (uint32_t i = 0; i < call(rdram, ctx, runtime, 0x27E428u, {g.ld32(object + 0x18u)});
         ++i, keys += 4u, times += 4u)
    {
        a3 = keys + 4u;
        t1 = times + 4u;
        t0 = i + 1u;
        uint32_t current = g.ld32(keys);
        if (current == 0)
            continue;
        f0 = add_s(ldf(times), delta);
        stf(times, f0);
        f1 = ldf(current + 8u);
        if (lt_s(f1, f0))
        {
            f0 = sub_s(f0, f1);
            for (;;)
            {
                const uint32_t next = g.ld32(current + 0x10u);
                stf(times, f0);
                if (next == 0xFFFFFFFFu)
                {
                    g.st32(keys, 0);
                    break;
                }
                const uint32_t old = g.ld32(keys);
                const uint32_t entries = g.ld32(g.ld32(table) + 4u);
                const uint32_t key = g.ld32(entries + i * 8u + 4u) + g.ld32(old + 0x10u) * 0x14u;
                f1 = ldf(times);
                f0 = ldf(key + 8u);
                looped |= key < old;
                g.st32(keys, key);
                if (!lt_s(f0, f1))
                    break;
                f0 = sub_s(f1, f0);
                current = key;
            }
        }
        a2 = g.ld32(keys);
        if (a2 != 0)
        {
            f3 = ldf(a2);
            f1 = ldf(times);
            f2 = ldf(a2 + 0xCu);
            f0 = ldf(a2 + 4u);
            f1 = mul_s(f1, f2);
            f0 = sub_s(f0, f3);
            f1 = mul_s(f1, f0);
            f3 = add_s(f3, f1);
            stf(g.ld32(block) + i * 4u, f3);
        }
    }
    if (looped)
    {
        if (const uint32_t callback = g.ld32(table + 0x10u); callback != 0)
        {
            // the loop's registers are left in a2 / a3 / t0 / t1
            setReg(ctx, 6, a2);
            setReg(ctx, 7, a3);
            setReg(ctx, 8, t0);
            setReg(ctx, 9, t1);
            call(rdram, ctx, runtime, callback, {object, g.ld32(table + 0x14u)});
        }
    }
    return ret(ctx, object);
}
