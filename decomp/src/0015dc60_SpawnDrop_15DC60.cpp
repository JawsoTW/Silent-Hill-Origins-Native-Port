// 0x15DC60 SpawnDrop_15DC60(spawner; f12 = time): counts the spawn timer 0x338640 down by the time; when it runs
// out it restarts it at 1 / +0x7EC and spawns one: the position of the part the ref 0x6B45E0 names
// (NotifyAndRelease 0x1FF460 for a live ref, GetPart40Vec40 0x13C308) moved by a random distance between +0x7E0 and
// +0x7E4 (rand 0x316030 / 2^31; none when func_281910 % 100 is below +0x7F4) in a random direction (func_281910 %
// 360 degrees about the up axis: func_24B8C8, ModuleHook10 0x24EC28 on (0, 0, 1)), at the height +0x7E8. In the first
// free one of 20 0x60-byte slots (+0x60, in use at +0x50) it drops the point onto the ground (func_218558 on the
// field GetField80_178E58 (0x33870C->+0xC), 10 below); a miss clears the timer. A hit places the slot
// (func_24BCD0), marks it in use, starts its two lists (func_15E520 with +0x48, StartList_15E600 with +0x4C) and
// keeps the ground height at +0xA0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x15DC60, SpawnDrop_15DC60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t spawner = arg(ctx, 0);
    const float time = ctx->f[12];
    const Frame frame(ctx, 0x150);
    const uint32_t ref = frame.at(0), pos = frame.at(0x10), ahead = frame.at(0x20), turn = frame.at(0x30);
    const uint32_t axis = frame.at(0x70), offset = frame.at(0x80), hit = frame.at(0x90), from = frame.at(0xC0);
    const uint32_t timer = 0x338640u;
    const float one = fbits(0x3F800000u);
    const auto divu = [ctx](uint32_t a, uint32_t b) {
        ctx->lo = sext(a / b);
        ctx->hi = sext(a % b);
        return a % b;
    };
    // cvt.s.w of an unsigned value, as the game converts one (halved, then doubled, past 2^31)
    const auto unsignedToFloat = [](uint32_t v) {
        if (int32_t(v) >= 0)
            return cvtsw(int32_t(v));
        const float half = cvtsw(int32_t((v >> 1) | (v & 1)));
        return add_s(half, half);
    };

    // PS2RECOMP-QUIRK: sub.s / div.s / mul.s / add.s / cvt.s.w / c.lt.s go through the recompiler's FPU helpers.
    const float left = sub_s(g.ldf(timer), time);
    g.stf(timer, left);
    if (lt_s(0.0f, left))
    {
        ctx->f[0] = left;
        return ret(ctx, 0x340000u);
    }
    g.stf(timer, div_s(one, g.ldf(spawner + 0x7EC)));

    // where: the named part's position
    const uint32_t named = g.ld32(0x6B45E0u);
    g.st32(ref, named);
    g.st32(ref + 4, 0);
    if (named != g.ld32(0x701A70u) && g.ld32(named) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {ref, pos});
    call(rdram, ctx, runtime, 0x13C308u, {g.ld32(ref + 4), pos});

    // how far: a random distance in the range, or none
    const uint32_t chance = divu(call(rdram, ctx, runtime, 0x281910u, {}), 100);
    float distance = g.ldf(spawner + 0x7E0);
    const float farthest = g.ldf(spawner + 0x7E4);
    const uint32_t random = call(rdram, ctx, runtime, 0x316030u, {}); // rand
    distance = add_s(distance, mul_s(mul_s(cvtsw(int32_t(random)), fbits(0x30000000u)), sub_s(farthest, distance)));
    if (lt_s(unsignedToFloat(chance), g.ldf(spawner + 0x7F4)))
        distance = 0.0f;

    // which way: a random turn of (0, 0, 1) about the up axis
    const uint32_t degrees = divu(call(rdram, ctx, runtime, 0x281910u, {}), 360);
    g.st32(ahead, 0);
    g.st32(ahead + 4, 0);
    g.stf(ahead + 8, one);
    g.st32(axis, 0);
    g.stf(axis + 4, one);
    g.st32(axis + 8, 0);
    ctx->f[12] = unsignedToFloat(degrees);
    call(rdram, ctx, runtime, 0x24B8C8u, {turn, axis, 0});
    call(rdram, ctx, runtime, 0x24EC28u, {offset, ahead, turn});
    g.stf(offset, mul_s(g.ldf(offset), distance));
    g.stf(offset + 4, mul_s(g.ldf(offset + 4), distance));
    g.stf(offset + 8, mul_s(g.ldf(offset + 8), distance));
    g.stf(pos, add_s(g.ldf(pos), g.ldf(offset)));
    g.stf(pos + 8, add_s(g.ldf(pos + 8), g.ldf(offset + 8)));
    ctx->f[0] = g.ldf(spawner + 0x7E8);
    g.stf(pos + 4, ctx->f[0]);

    // the first free slot
    uint32_t slot = 0;
    while (slot < 20 && g.ld32(spawner + 0x60 + 0x60 * slot + 0x50) != 0)
        ++slot;
    if (slot >= 20)
        return ret(ctx, 0);

    // drop it onto the ground
    const uint32_t field = call(rdram, ctx, runtime, 0x178E58u, {g.ld32(g.ld32(0x33870Cu) + 0xC)});
    g.stu64(from, g.ldu64(pos));
    g.st32(from + 8, g.ld32(pos + 8));
    g.stf(from + 4, fbits(0xC1200000u)); // -10
    if (call(rdram, ctx, runtime, 0x218558u, {field, pos, from, hit}) != 1)
    {
        g.st32(timer, 0);
        return ret(ctx, 1);
    }
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = int64_t(int32_t(a)) * int32_t(b);
        ctx->lo = sext(uint32_t(product));
        ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
        return uint32_t(product);
    };
    const uint32_t at = spawner + 0x60 + mult(slot, 0x60);
    call(rdram, ctx, runtime, 0x24BCD0u, {at, pos, 0});
    mult(slot, 0x60);
    g.st32(at + 0x4C, 1);
    g.st32(at + 0x50, 1);
    g.st32(at + 0x48, 0);
    g.st32(at + 0x44, 0);
    const uint32_t row = spawner + 0x60 * slot;
    g.st32(row + 0xA4, call(rdram, ctx, runtime, 0x15E520u, {spawner, g.ld32(spawner + 0x48), at, 0}));
    g.stf(row + 0xA0, g.ldf(hit + 4));
    const uint32_t list = call(rdram, ctx, runtime, 0x15E600u, {spawner, g.ld32(spawner + 0x4C), at});
    g.st32(row + 0xA8, list);
    ret(ctx, list);
}
