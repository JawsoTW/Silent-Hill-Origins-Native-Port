// 0x157820 SpawnConeParticles(system, level, pos, dir): starts particles in up to 16 free slots of the system (0x70
// bytes from +0x10, busy when +0x24 is set). How many comes from level on a line through the four tuned points at
// 0x734FC8 (each value times its own int of value * [0x338618]): (level - A) / (B - A) * (D - C) + C, at least one.
// Each one gets a direction spread from dir by two random amounts in [-s, s] (s = [0x6BF078]) along two axes square to
// it, a speed between [0x735048] and [0x73504C] (also times [0x338618]) and the position; then its model (entry 6 of
// GetTable338658Entry44 into +0x20, StartList_15D088 with [[0x33870C]+0xC]) and, when that starts, a frame
// {side, up, direction} at +0x30..+0x58 built from the direction, with +0x60 the start position. rand() / 2^31 for
// the random amounts. A zero-length vector keeps its length as the scale, as the game does. Leaves the registers
// the callees see, lo / hi and f0 as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include "decomp_d.h"

PS2X_DECOMP(0x157820, SpawnConeParticles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t system = arg(ctx, 0), level = arg(ctx, 1), pos = arg(ctx, 2), dir = arg(ctx, 3);
    const Frame frame(ctx, 0x160);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{19, 0xE0}, {20, 0xD0}, {21, 0xC0}, {22, 0xB0}, {23, 0xA0},
                              {30, 0x90}, {16, 0x110}, {17, 0x100}, {18, 0xF0}, {31, 0x80}};
    const int fsaves[8][2] = {{27, 0x158}, {25, 0x148}, {24, 0x140}, {23, 0x138}, {22, 0x130}, {26, 0x150}, {21, 0x128}, {20, 0x120}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    for (const auto &fv : fsaves)
        g.stf(frame.at(static_cast<uint32_t>(fv[1])), ctx->f[fv[0]]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        for (const auto &fv : fsaves)
            ctx->f[fv[0]] = g.ldf(frame.at(static_cast<uint32_t>(fv[1])));
        ret(ctx, v0);
    };

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5], &t2 = r[6], &t3 = r[7];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    const auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto ld64 = [&](uint32_t at) { return static_cast<uint64_t>(g.ld32(at)) | static_cast<uint64_t>(g.ld32(at + 4u)) << 32; };
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t lo8 = ld64(from);
        const uint32_t w = g.ld32(from + 8u);
        g.st32(to, static_cast<uint32_t>(lo8));
        g.st32(to + 4u, static_cast<uint32_t>(lo8 >> 32));
        g.st32(to + 8u, w);
        return lo8;
    };
    const auto vec = [&](uint32_t at, float x, float y, float z) {
        g.stf(at, x);
        g.stf(at + 4u, y);
        g.stf(at + 8u, z);
    };
    // PS2RECOMP-QUIRK: add.s / sub.s / mul.s / div.s / sqrt.s / neg.s / cvt.s.w / cvt.w.s / c.lt.s with host float rules
    // the length of a vector (Dot3 0x1190B0, then sqrt.s), and the scale it is normalised by
    const auto length = [&](uint32_t v) {
        a0 = sext(v);
        a1 = a0;
        callAt(0x1190B0u); // Dot3
        return sqrt_s(ctx->f[0]);
    };
    const auto normalise = [&](uint32_t v) {
        const float len = length(v);
        const float k = lt_s(0.0f, len) ? div_s(1.0f, len) : len;
        vec(v, mul_s(g.ldf(v), k), mul_s(g.ldf(v + 4u), k), mul_s(g.ldf(v + 8u), k));
        return len;
    };
    // a x b into at, with the game's products
    const auto cross = [&](uint32_t at, uint32_t a, uint32_t b) {
        const float ax = g.ldf(a), ay = g.ldf(a + 4u), az = g.ldf(a + 8u);
        const float bx = g.ldf(b), by = g.ldf(b + 4u), bz = g.ldf(b + 8u);
        vec(at, sub_s(mul_s(ay, bz), mul_s(az, by)), sub_s(mul_s(az, bx), mul_s(ax, bz)), sub_s(mul_s(ax, by), mul_s(ay, bx)));
    };
    reload();

    // how many: on the line through the tuned points
    constexpr uint32_t kTuned = 0x734FC8u, kScale = 0x338618u;
    const float scale = g.ldf(kScale);
    const uint32_t pa = g.ld32(kTuned), pb = g.ld32(kTuned + 4u), pc = g.ld32(kTuned + 8u), pd = g.ld32(kTuned + 0xCu);
    float speedHigh = g.ldf(0x73504Cu), speedLow = g.ldf(0x735048u);
    const int32_t ia = cvtws(mul_s(cvtsw(static_cast<int32_t>(pa)), scale));
    const int32_t ib = cvtws(mul_s(cvtsw(static_cast<int32_t>(pb)), scale));
    const uint32_t A = mult(pa, static_cast<uint32_t>(ia)), B = mult(pb, static_cast<uint32_t>(ib));
    speedHigh = mul_s(speedHigh, scale);
    ctx->f[0] = mul_s(cvtsw(static_cast<int32_t>(pd)), scale);
    const int32_t ic = cvtws(mul_s(cvtsw(static_cast<int32_t>(pc)), scale));
    speedLow = mul_s(speedLow, scale);
    const int32_t id = cvtws(ctx->f[0]);
    t0 = sext(B - A);
    divLo(ctx, level - A, B - A);
    if (B - A == 0)
        divZeroBreak(rdram, ctx, runtime);
    const float spread = g.ldf(0x6BF078u);
    a1 = sext(static_cast<uint32_t>(ctx->lo));
    const uint32_t C = mult(pc, static_cast<uint32_t>(ic));
    const uint32_t D = mult(pd, static_cast<uint32_t>(id));
    t1 = sext(D - C);
    t2 = sext(A);
    t3 = 0x6C0000u;
    int32_t left = static_cast<int32_t>(mult(D - C, static_cast<uint32_t>(a1)) + C); // s3

    uint32_t slot = 0, v0 = 0; // s5
    for (;;)
    {
        const uint32_t p = system + mult(slot, 0x70u) + 0x10u; // s1
        if (g.ld32(p + 0x24u) != 0) // busy
        {
            ++slot;
            v0 = 0x70u; // the loop branch's delay slot
            if (!(slot < 16u))
                break;
            continue;
        }
        // two axes square to the direction
        vec(sp, 1.0f, 0.0f, 0.0f);
        vec(sp + 0x10u, 0.0f, 1.0f, 0.0f);
        copy12(sp + 0x20u, dir);
        a0 = sext(g.ld32(dir + 8u));
        cross(sp, sp + 0x20u, sp + 0x10u);
        normalise(sp);
        cross(sp + 0x10u, sp + 0x20u, sp);
        normalise(sp + 0x10u);
        // the spread along both
        float amount = neg_s(spread);
        const float range = sub_s(spread, amount);
        const auto randomIn = [&](float from, float width) {
            const float rnd = cvtsw(static_cast<int32_t>(callAt(0x316030u))); // rand
            return add_s(from, mul_s(mul_s(rnd, fbits(0x30000000u)), width));
        };
        const float first = randomIn(amount, range);
        vec(sp + 0x40u, mul_s(g.ldf(sp + 0x10u), first), mul_s(g.ldf(sp + 0x14u), first), mul_s(g.ldf(sp + 0x18u), first));
        a3 = copy12(sp + 0x30u, sp + 0x40u);
        vec(sp + 0x20u, add_s(g.ldf(sp + 0x20u), g.ldf(sp + 0x30u)), add_s(g.ldf(sp + 0x24u), g.ldf(sp + 0x34u)),
            add_s(g.ldf(sp + 0x28u), g.ldf(sp + 0x38u)));
        amount = randomIn(amount, range);
        vec(sp + 0x40u, mul_s(g.ldf(sp), amount), mul_s(g.ldf(sp + 4u), amount), mul_s(g.ldf(sp + 8u), amount));
        a0 = copy12(sp + 0x30u, sp + 0x40u);
        a1 = sext(g.ld32(sp + 0x38u));
        vec(sp + 0x20u, add_s(g.ldf(sp + 0x20u), g.ldf(sp + 0x30u)), add_s(g.ldf(sp + 0x24u), g.ldf(sp + 0x34u)),
            add_s(g.ldf(sp + 0x28u), g.ldf(sp + 0x38u)));
        normalise(sp + 0x20u);
        // the speed, the position and the velocity
        const float speed = randomIn(speedLow, sub_s(speedHigh, speedLow));
        copy12(p, pos);
        vec(sp + 0x40u, mul_s(g.ldf(sp + 0x20u), speed), mul_s(g.ldf(sp + 0x24u), speed), mul_s(g.ldf(sp + 0x28u), speed));
        a1 = copy12(sp + 0x30u, sp + 0x40u);
        a2 = sext(g.ld32(sp + 0x38u));
        a0 = 6;
        copy12(p + 0x10u, sp + 0x30u);
        const uint32_t model = callAt(0x1620A8u); // GetTable338658Entry44
        a0 = sext(p + 0x20u);
        a1 = sext(model);
        callAt(0x15D078u); // SetWordNonZero
        a0 = sext(p + 0x20u);
        a2 = 0;
        a3 = 0;
        a1 = sext(g.ld32(g.ld32(0x33870Cu) + 0xCu));
        v0 = callAt(0x15D088u); // StartList_15D088
        if (v0 != 0)
        {
            a3 = copy12(p + 0x60u, p);
            a0 = sext(p + 0x30u);
            v0 = callAt(0x24B650u); // ClearFlags20003
            // the frame: side, up, direction
            vec(sp + 0x50u, 1.0f, 0.0f, 0.0f);
            vec(sp + 0x60u, 0.0f, 1.0f, 0.0f);
            a2 = copy12(sp + 0x70u, sp + 0x20u);
            a3 = sext(g.ld32(sp + 0x28u));
            const float len = length(sp + 0x70u);
            ctx->f[0] = lt_s(0.0f, len) ? div_s(1.0f, len) : len;
            vec(sp + 0x70u, mul_s(g.ldf(sp + 0x70u), ctx->f[0]), mul_s(g.ldf(sp + 0x74u), ctx->f[0]),
                mul_s(g.ldf(sp + 0x78u), ctx->f[0]));
            cross(sp + 0x50u, sp + 0x60u, sp + 0x70u);
            normalise(sp + 0x50u);
            cross(sp + 0x60u, sp + 0x70u, sp + 0x50u);
            a0 = sext(g.ld32(sp + 0x68u));
            copy12(p + 0x40u, sp + 0x60u);
            a3 = copy12(p + 0x50u, sp + 0x70u);
            a1 = copy12(p + 0x30u, sp + 0x50u);
            a2 = sext(g.ld32(sp + 0x58u));
            a0 = sext(p + 0x30u);
            v0 = callAt(0x24B650u);
        }
        --left;
        ++slot;
        if (left <= 0)
            break;
        v0 = 0x70u;
        if (!(slot < 16u))
            break;
    }
    finish(v0);
}
