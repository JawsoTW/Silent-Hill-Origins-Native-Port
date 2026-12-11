// 0x1A3808 UpdateLookTarget_1A3808(player, unused, actor, arg, out): runs the look controller actor +0x1510 with
// 0x1A1DF8(look, actor, arg) (when it reports a change, *out = 0.5). Measures from the current target *(look +0x1350)
// (position 0x13C330(target)) to the actor's +0x40 (0x13C330 again); within sqrt(2) the look time +0x1348 becomes
// a random value between the target's +0x50 and +0x54 (0x316030() * 2^-31): above 0 it starts with 0x1A1768(look,
// 0, 0). Otherwise it picks a new target with 0x1A4C78(player, look): moves the target reference counts +0x58 (the
// old one down, not below 0, the new one up) and aims at it (0x1A25A8(look, &position)); with none it stops
// (0x1A1768(look, 0, 0)) and drops the old target.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A3808, UpdateLookTarget_1A3808, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0), actor = arg(ctx, 2), out = arg(ctx, 4);
    Frame f(ctx, 0xA0);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x80u, 0x70u, 0x60u, 0x50u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x40u), reg64(ctx, 31));
        g.stf(f.at(0x90u), ctx->f[20]);
        g.stf(f.at(0x98u), ctx->f[21]);
    }
    const uint32_t look = actor + 0x1510u;
    if (call(rdram, ctx, runtime, 0x1A1DF8u, {look, actor, arg(ctx, 3)}) != 0)
        g.stf(out, 0.5f);
    const uint32_t target = g.ld32(look + 0x1350u);
    auto copy12 = [&](uint32_t to, uint32_t from) // as ldl/ldr + lw: 8 bytes, then the last word
    {
        const uint64_t xy = g.ld64(from);
        const uint32_t z = g.ld32(from + 8u);
        g.st64(to, xy);
        g.st32(to + 8u, z);
        return std::pair<uint64_t, uint32_t>(xy, z);
    };
    uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {target});
    const auto first = copy12(f.at(0), pos);
    setReg(ctx, 5, first.second);
    pos = call(rdram, ctx, runtime, 0x13C330u, {actor + 0x40u});
    const auto second = copy12(f.at(0x10u), pos);
    g.stf(f.at(0x30u), FPU_SUB_S(g.ldf(f.at(0)), g.ldf(f.at(0x10u))));
    g.stf(f.at(0x34u), FPU_SUB_S(g.ldf(f.at(4u)), g.ldf(f.at(0x14u))));
    g.stf(f.at(0x38u), FPU_SUB_S(g.ldf(f.at(8u)), g.ldf(f.at(0x18u))));
    const auto d = copy12(f.at(0x20u), f.at(0x30u));
    const float dx = g.ldf(f.at(0x20u)), dy = g.ldf(f.at(0x24u)), dz = g.ldf(f.at(0x28u));
    const float dist2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
    ctx->f[0] = dist2;
    ctx->f[1] = FPU_MUL_S(dz, dz);
    ctx->f[2] = FPU_MUL_S(dy, dy);
    ctx->f[3] = 2.0f;
    setReg64(ctx, 6, d.first);
    setReg(ctx, 7, d.second);
    setReg64(ctx, 8, second.first);
    if (!setCC(ctx, FPU_C_LE_S(dist2, 2.0f)))
    {
        retVoid(ctx); // v0 as the last 0x13C330 left it
        return;
    }
    const float lo = g.ldf(target + 0x50u), hi = g.ldf(target + 0x54u);
    const int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {}));
    const float time = FPU_ADD_S(lo, FPU_MUL_S(FPU_MUL_S(static_cast<float>(r), asFloat(0x30000000u)), FPU_SUB_S(hi, lo)));
    if (setCC(ctx, FPU_C_LT_S(0.0f, time)))
    {
        call(rdram, ctx, runtime, 0x1A1768u, {look, 0, 0});
        g.stf(look + 0x1348u, time);
        retVoid(ctx);
        return;
    }
    auto release = [&](uint32_t t) -> uint32_t
    {
        const uint32_t n = g.ld32(t + 0x58u) - 1u;
        g.st32(t + 0x58u, n);
        if (static_cast<int32_t>(n) < 0)
            g.st32(t + 0x58u, 0);
        return n;
    };
    const uint32_t next = call(rdram, ctx, runtime, 0x1A4C78u, {player, look});
    if (next == 0)
    {
        call(rdram, ctx, runtime, 0x1A1768u, {look, 0, 0});
        const uint32_t old = g.ld32(look + 0x1350u);
        if (old == 0)
        {
            g.st32(look + 0x1350u, 0);
            retVoid(ctx);
            return;
        }
        const uint32_t n = release(old);
        g.st32(look + 0x1350u, 0);
        ret(ctx, n);
        return;
    }
    if (const uint32_t old = g.ld32(look + 0x1350u); old != 0)
        release(old);
    g.st32(look + 0x1350u, next);
    g.st32(next + 0x58u, g.ld32(next + 0x58u) + 1u);
    pos = call(rdram, ctx, runtime, 0x13C330u, {next});
    const auto aim = copy12(f.at(0x30u), pos);
    setReg(ctx, 6, aim.second);
    call(rdram, ctx, runtime, 0x1A25A8u, {look, f.at(0x30u)});
    retVoid(ctx);
}
