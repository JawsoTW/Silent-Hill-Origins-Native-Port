// 0x1BD860 UpdateDust_1BD860(area, f12 dt, f13 low, f14 high): sets the wanted particle count +0x14 to
// ceil-ish 0x26C2C8((high - low) / 10) truncated (0 when high - low is under 0.01; +0x18 says which). Ages every
// particle of the list +0x1C (count +0x1C, head +0x20, tail +0x24; nodes +0 next, +4 previous, +0x14 life, +0x18
// age) by dt and unlinks and frees (0x2022E0) the ones whose age reached their life (+0x10 counts down). The
// spawn timer +0x30 runs up to +0x34 and then sets the ready flag +0x2C; while ready and under the wanted count it
// spawns one (0x1BDA20) and draws the next wait, (0x316030() % trunc(low)) / 1000. Returns that random value,
// else 0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// The game traps on trunc(low) == 0 (break 7); PS2Recomp goes on with the dividend as the remainder.
// PS2RECOMP-QUIRK: PS2Recomp's div by 0 leaves the dividend in HI and its break 7 does not stop the game; the PS2
// traps on the game's own divide-by-zero check.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1BD860, UpdateDust_1BD860, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t area = arg(ctx, 0);
    const float dt = ctx->f[12], low = ctx->f[13];
    auto rem = [](int32_t a, int32_t b) { return b == 0 ? a : b == -1 ? 0 : a % b; };
    auto setBits = [&](int k, int32_t v) { std::memcpy(&ctx->f[k], &v, 4); };
    const float range = FPU_SUB_S(ctx->f[14], low);
    ctx->f[14] = range;
    ctx->f[0] = asFloat(0x3C23D70Au); // 0.01
    if (FPU_C_OLT_S(range, ctx->f[0]))
    {
        g.st32(area + 0x14u, 0);
        g.st32(area + 0x18u, 0);
    }
    else
    {
        ctx->f[12] = FPU_MUL_S(range, asFloat(0x3DCCCCCDu));
        call(rdram, ctx, runtime, 0x26C2C8u, {});
        const int32_t wanted = cvtWS(ctx->f[0]);
        setBits(1, wanted);
        g.st32(area + 0x14u, static_cast<uint32_t>(wanted));
        g.st32(area + 0x18u, 1);
    }
    const uint32_t list = area + 0x1Cu;
    if (g.ld32(list) != 0 && g.ld32(list + 4u) != 0)
    {
        uint32_t node = g.ld32(list + 4u);
        while (node != 0)
        {
            const uint32_t next = g.ld32(node);
            const float age = FPU_ADD_S(g.ldf(node + 0x18u), dt);
            ctx->f[0] = age;
            ctx->f[1] = g.ldf(node + 0x14u);
            g.stf(node + 0x18u, age);
            if (FPU_C_OLE_S(ctx->f[1], age))
            {
                const uint32_t prev = g.ld32(node + 4u);
                if (prev != 0)
                    g.st32(prev, next);
                else
                    g.st32(list + 4u, next);
                const uint32_t after = g.ld32(node);
                if (after == 0)
                    g.st32(list + 8u, g.ld32(node + 4u));
                else
                    g.st32(after + 4u, g.ld32(node + 4u));
                g.st32(list, g.ld32(list) - 1u);
                call(rdram, ctx, runtime, 0x2022E0u, {node});
                g.st32(area + 0x10u, g.ld32(area + 0x10u) - 1u);
            }
            node = next;
            setReg(ctx, 4, node);
        }
    }
    if (g.ld32(area + 0x2Cu) == 0)
    {
        const float timer = FPU_ADD_S(g.ldf(area + 0x30u), dt);
        ctx->f[0] = timer;
        ctx->f[1] = g.ldf(area + 0x34u);
        g.stf(area + 0x30u, timer);
        if (FPU_C_OLE_S(ctx->f[1], timer))
            g.st32(area + 0x2Cu, 1);
    }
    if (!(static_cast<int32_t>(g.ld32(area + 0x10u)) < static_cast<int32_t>(g.ld32(area + 0x14u))))
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1BDA20u, {area});
    g.st32(area + 0x2Cu, 0);
    const int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {}));
    const int32_t lowWhole = cvtWS(low);
    const int32_t wait = rem(r, lowWhole);
    setReg(ctx, 3, static_cast<uint32_t>(lowWhole));
    setReg(ctx, 4, static_cast<uint32_t>(wait));
    g.st32(area + 0x30u, 0);
    ctx->f[1] = asFloat(0x3A83126Fu); // 0.001
    ctx->f[0] = FPU_MUL_S(static_cast<float>(wait), ctx->f[1]);
    g.stf(area + 0x34u, ctx->f[0]);
    retVoid(ctx); // v0 keeps 0x316030's value
}
