// 0x1BF158 OpenEntry_1BF158(view, key, centre): looks the entry up (0x1C1208(view, key, centre)). Not found (-1):
// +0x274 = 0 and the cancel sound *0x6B43B8 plays (0x1FF460(&{sound, 0})) unless it is the null sound *0x701A70 or
// empty. Found: +0x260 = +0x264 = +0x268 = the index, +0x274 = 1, the counter 4 goes up by one (0x17E440(4, f12 =
// (int)0x17E428(4) + 1)) and the open sound *0x6B4430 plays the same way; from the entry's row of the table at
// 0x3394D8 (28 bytes each) +0x270 = whether either id (+0x14, else +0x18) is set and +0x26C = that id; with centre
// set the view is centred on the row's point (+4 / +8): +8 / +0xC = the point, +0 / +4 = (512 - x) / 2, (448 - y) /
// 2, else +8 / +0xC = 512 / 448, +0x2C8 = +0 = +4 = 0. Then, both ways, with +0x2F8 set: +0x310 = 0 and (found)
// 0x1BF600(view) or (not found) +0x30C = 1 and returns 1; else 0x1C13F0(view, 1, 1, f12 = 2.5).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1BF158, OpenEntry_1BF158, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t view = arg(ctx, 0), centre = arg(ctx, 2);
    Frame f(ctx, 0x40);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x30u), q[0]);
        g.st64(f.at(0x38u), q[1]);
        g.st64(f.at(0x20u), q[2]);
        g.st64(f.at(0x28u), q[3]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t sound = f.at(0);
    auto play = [&](uint32_t which, bool withA1)
    {
        if (which == g.ld32(0x701A70u) || g.ld32(which) == 0)
            return;
        g.st32(sound, which);
        g.st32(sound + 4u, 0);
        if (withA1)
            call(rdram, ctx, runtime, 0x1FF460u, {sound, which});
        else
            call(rdram, ctx, runtime, 0x1FF460u, {sound});
    };
    auto rest = [&]()
    {
        ctx->f[12] = 2.5f;
        call(rdram, ctx, runtime, 0x1C13F0u, {view, 1, 1});
        retVoid(ctx);
    };
    const uint32_t index = call(rdram, ctx, runtime, 0x1C1208u, {view, arg(ctx, 1), centre});
    if (index == 0xFFFFFFFFu)
    {
        g.st32(view + 0x274u, 0);
        const uint32_t cancel = g.ld32(0x6B43B8u);
        setReg(ctx, 5, cancel);
        play(cancel, true);
        if (g.ld32(view + 0x2F8u) != 0)
        {
            g.st32(view + 0x310u, 0);
            g.st32(view + 0x30Cu, 1);
            ret(ctx, 1);
            return;
        }
        rest();
        return;
    }
    g.st32(view + 0x268u, index);
    g.st32(view + 0x264u, index);
    g.st32(view + 0x260u, index);
    g.st32(view + 0x274u, 1);
    call(rdram, ctx, runtime, 0x17E428u, {4});
    const int32_t count = static_cast<int32_t>(static_cast<uint32_t>(cvtWS(ctx->f[0])) + 1u);
    ctx->f[12] = static_cast<float>(count);
    call(rdram, ctx, runtime, 0x17E440u, {4});
    play(g.ld32(0x6B4430u), false);
    const uint32_t table = 0x3394D8u;
    const uint32_t rowOff = g.ld32(view + 0x268u) * 28u;
    const uint32_t first = table + rowOff + 0x14u;
    if (g.ld32(first) != 0xFFFFFFFFu || g.ld32(table + rowOff + 0x18u) != 0xFFFFFFFFu)
    {
        g.st32(view + 0x270u, 1);
        const uint32_t id = g.ld32(first);
        g.st32(view + 0x26Cu, id != 0xFFFFFFFFu ? id : g.ld32(table + rowOff + 0x18u));
    }
    else
        g.st32(view + 0x270u, 0);
    if (centre != 0)
    {
        const uint32_t row = table + g.ld32(view + 0x260u) * 28u;
        const float x = g.ldf(row + 4u);
        g.stf(view + 8u, x);
        const float y = g.ldf(row + 8u);
        g.stf(view + 0xCu, y);
        g.stf(view, FPU_MUL_S(FPU_SUB_S(512.0f, x), 0.5f));
        g.stf(view + 4u, FPU_MUL_S(FPU_SUB_S(448.0f, y), 0.5f));
    }
    else
    {
        g.stf(view + 8u, 512.0f);
        g.stf(view + 0xCu, 448.0f);
        g.st32(view + 0x2C8u, 0);
        g.st32(view, 0);
        g.st32(view + 4u, 0);
    }
    setReg(ctx, 5, first);
    setReg(ctx, 6, table);
    setReg(ctx, 7, 0xFFFFFFFFu);
    setReg(ctx, 8, 0x340000u);
    if (g.ld32(view + 0x2F8u) != 0)
    {
        g.st32(view + 0x310u, 0);
        call(rdram, ctx, runtime, 0x1BF600u, {view});
        retVoid(ctx);
        return;
    }
    rest();
}
