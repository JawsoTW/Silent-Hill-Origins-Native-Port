// 0x1AB918 FollowPath_1AB918(obj, mover): steers the mover along the object's path (+0x60, point count at +0x1060,
// next point +0x1080, active flag +0x1078). With no active path or no points it zeroes the mover's direction
// (+0x20) and returns 1. Past the last point it aims at the last one (0x1ABFC8) and returns 1 once within 1.0 of it,
// else 0. Otherwise it moves on to the next point when the mover's +0x54 is 1 or it has reached the current one
// (0x1A4F68 with radius 0.5), aims at the point before +0x1080 and returns 0. Aiming writes point - position to +0x20
// and normalises it (0x1190B0 dot product, square root; a zero length leaves it scaled by that length).
// The function list runs this entry on into the next functions; only this first function is written here.
// to - position into out, copied through the temporary into the direction; a3 / t0 keep the copied words
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1AB918, FollowPath_1AB918, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), mover = arg(ctx, 1);
    Frame f(ctx, 0xB0);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0xA0u), q[0]);
        g.st64(f.at(0xA8u), q[1]);
        g.st64(f.at(0x90u), q[2]);
        g.st64(f.at(0x98u), q[3]);
        g.st64(f.at(0x80u), q[4]);
        g.st64(f.at(0x88u), q[5]);
        g.st64(f.at(0x70u), reg64(ctx, 31));
    }
    const uint32_t point = f.at(0x0u), work = f.at(0x10u), diff = f.at(0x20u), diff2 = f.at(0x30u);
    const uint32_t dir = mover + 0x20u, path = obj + 0x60u;
    auto copy3 = [&](uint32_t to, uint32_t from)
    {
        for (uint32_t k = 0; k < 12; k += 4)
            g.st32(to + k, g.ld32(from + k));
    };
    auto stop = [&]()
    {
        for (uint32_t k = 0; k < 12; k += 4)
            g.st32(point + k, 0);
        copy3(dir, point);
        ret(ctx, 1);
    };
    auto aimFrom = [&](uint32_t target, uint32_t out, uint32_t temp)
    {
        g.stf(out + 0u, FPU_SUB_S(g.ldf(target + 0u), g.ldf(mover + 0u)));
        g.stf(out + 4u, FPU_SUB_S(g.ldf(target + 4u), g.ldf(mover + 4u)));
        g.stf(out + 8u, FPU_SUB_S(g.ldf(target + 8u), g.ldf(mover + 8u)));
        copy3(temp, out);
        copy3(dir, temp);
        setReg64(ctx, 7, (static_cast<uint64_t>(g.ld32(temp + 4u)) << 32) | g.ld32(temp + 0u));
        setReg(ctx, 8, g.ld32(temp + 8u));
    };
    auto normalise = [&]()
    {
        call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
        const float length = FPU_SQRT_S(ctx->f[0]);
        float scale = length;
        if (setCC(ctx, FPU_C_LT_S(0.0f, length)))
            scale = FPU_DIV_S(1.0f, length);
        const float x = FPU_MUL_S(g.ldf(dir + 0u), scale);
        const float y = FPU_MUL_S(g.ldf(dir + 4u), scale);
        const float z = FPU_MUL_S(g.ldf(dir + 8u), scale);
        g.stf(dir + 0u, x);
        g.stf(dir + 4u, y);
        g.stf(dir + 8u, z);
        ctx->f[0] = x;
    };
    if (g.ld32(obj + 0x1078u) == 0)
    {
        stop();
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(path + 0x1000u));
    if (count <= 0)
    {
        stop();
        return;
    }
    const int32_t index = static_cast<int32_t>(g.ld32(obj + 0x1080u));
    if (!(index < count))
    {
        copy3(point, call(rdram, ctx, runtime, 0x1ABFC8u, {path, static_cast<uint32_t>(count - 1)}));
        aimFrom(point, diff, work);
        normalise();
        copy3(work, point);
        g.stf(work + 0u, FPU_SUB_S(g.ldf(work + 0u), g.ldf(mover + 0u)));
        g.stf(work + 4u, FPU_SUB_S(g.ldf(work + 4u), g.ldf(mover + 4u)));
        g.stf(work + 8u, FPU_SUB_S(g.ldf(work + 8u), g.ldf(mover + 8u)));
        const float x = g.ldf(work + 0u), y = g.ldf(work + 4u), z = g.ldf(work + 8u);
        ctx->f[0] = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
        ret(ctx, setCC(ctx, FPU_C_LT_S(ctx->f[0], 1.0f)) ? 1u : 0u);
        return;
    }
    copy3(point, call(rdram, ctx, runtime, 0x1ABFC8u, {path, static_cast<uint32_t>(index)}));
    setReg(ctx, 6, g.ld32(point + 8u)); // a2 keeps the point's last word
    bool advance = true;
    if (g.ld32(mover + 0x54u) != 1)
    {
        ctx->f[12] = 0.5f;
        advance = call(rdram, ctx, runtime, 0x1A4F68u, {mover, point}) != 0;
    }
    if (advance)
        g.st32(obj + 0x1080u, g.ld32(obj + 0x1080u) + 1u);
    copy3(work, call(rdram, ctx, runtime, 0x1ABFC8u, {path, g.ld32(obj + 0x1080u) - 1u}));
    aimFrom(work, diff2, diff);
    normalise();
    ret(ctx, 0);
}
