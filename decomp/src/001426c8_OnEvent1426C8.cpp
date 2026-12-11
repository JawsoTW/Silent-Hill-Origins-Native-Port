// 0x1426C8 OnEvent1426C8(obj, ev): after DoNothing_13C2F0 (0x13C2F0), by the event id ev->+0: the global
// event 0x6F8880 hands (ev->+4)->+8 to DoNothing_146878 (0x146878); obj->+0x48 copies the 0x40-byte matrix at ev->+4
// to (obj->+0x40)->+0x10 and from there to obj->+0x128 and obj->+0x12C, moves the second one back by obj->+0x17C
// along its z axis, relinks obj->+0x120 and obj->+0x124 (LinkIntoList731084 (0x2264B8)) and clears obj->+0xF8;
// obj->+0x50 / +0x58 / +0x60 turn the flag obj->+0x100 on (UpdateFlag100 (0x1467D0)), off (ResetField114
// (0x146850)) or over; returns the game's leftover value
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1426C8, OnEvent1426C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = arg(ctx, 0), ev = arg(ctx, 1);
    // 0x20 bytes, read in full before any is written (as the game's four 64-bit loads and stores)
    auto copy20 = [&](uint32_t dst, uint32_t src) {
        uint64_t w[4];
        for (uint32_t i = 0; i < 4; ++i)
            w[i] = g.ldu64(src + i * 8);
        for (uint32_t i = 0; i < 4; ++i)
            g.stu64(dst + i * 8, w[i]);
    };
    auto copy40 = [&](uint32_t dst, uint32_t src) {
        copy20(dst, src);
        copy20(dst + 0x20, src + 0x20);
    };
    auto withObj = [&](uint32_t fn) {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, fn);
    };
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(ev);
    if (id == g.ld32(0x6F8880u))
    {
        ctx->f[12] = g.ldf(g.ld32(ev + 4) + 8);
        withObj(0x146878u);
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(obj + 0x48))
    {
        const uint32_t src = g.ld32(ev + 4), mtx = g.ld32(obj + 0x40) + 0x10;
        copy40(mtx, src);
        copy40(g.ld32(obj + 0x128), mtx);
        copy40(g.ld32(obj + 0x12C), mtx);
        for (uint32_t k = 0; k < 12; k += 4)
        {
            const float back = FPU_NEG_S(g.ldf(obj + 0x17C));
            const uint32_t m = g.ld32(obj + 0x12C);
            g.stf(m + 0x30 + k, FPU_ADD_S(g.ldf(m + 0x30 + k), FPU_MUL_S(g.ldf(m + 0x20 + k), back)));
        }
        call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x120)});
        call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x124)});
        if (g.ld32(obj + 0xF8) != 0)
            g.st32(obj + 0xF8, 0);
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(obj + 0x50))
    {
        const uint32_t flag = g.ld32(obj + 0x100);
        if (flag == 1)
        {
            ret(ctx, flag);
            return;
        }
        g.st32(obj + 0x100, 1);
        withObj(0x1467D0u);
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(obj + 0x58))
    {
        const uint32_t flag = g.ld32(obj + 0x100);
        if (flag == 0)
        {
            ret(ctx, flag);
            return;
        }
        g.st32(obj + 0x100, 0);
        withObj(0x146850u);
        retVoid(ctx);
        return;
    }
    const uint32_t toggle = g.ld32(obj + 0x60);
    if (id != toggle)
    {
        ret(ctx, toggle);
        return;
    }
    if (g.ld32(obj + 0x100) != 0)
    {
        g.st32(obj + 0x100, 0);
        withObj(0x146850u);
    }
    else
    {
        g.st32(obj + 0x100, 1);
        withObj(0x1467D0u);
    }
    retVoid(ctx);
}
