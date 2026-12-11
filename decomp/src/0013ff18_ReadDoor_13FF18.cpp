// 0x13FF18 ReadDoor_13FF18(obj, x): func_13BF68 (0x13BF68)(obj, x) and func_1DAC68 (0x1DAC68)(+0x44, x) when
// +0x44 is set; then for each record func_1FC700 (0x1FC700)(&c, x, *0x6B4838) finds: kind 0 sets the mode func_13FDE0
// (0x13FDE0)(obj, m) with r->+8 = 0..5 meaning 0, 1, 2, 0x80, 0x81, 0x82 (jump table 0x690A00; other values pass
// through); kind 1 the angle func_257550 (0x257550)(+0x44, f12 = r->+8 degrees in radians); kind 2 func_2570E8
// (0x2570E8)(+0x44, f12 = r->+8); kind 3 +0x4C = the 3-word table 0x6909F0 at r->+8, its low byte also to
// (+0x44)->+2;
// last the method +0x34/+0x40 (obj, +0x50) runs and its result is returned.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x13FF18, ReadDoor_13FF18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t cursor = frame.at(0), local = frame.at(0x10);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    if (g.ld32(obj + 0x44) != 0)
        call(rdram, ctx, runtime, 0x1DAC68u, {g.ld32(obj + 0x44), x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4838u)});
    while (g.ld32(g.ld32(cursor)) != 0)
    {
        const uint32_t r = g.ld32(cursor);
        const uint32_t kind = g.ld32(r + 4);
        if (kind == 1)
        {
            ctx->f[0] = g.ldf(r + 8);
            ctx->f[12] = FPU_MUL_S(ctx->f[0], asFloat(0x3C8EFA35u)); // pi / 180
            call(rdram, ctx, runtime, 0x257550u, {g.ld32(obj + 0x44)});
        }
        else if (kind == 0)
        {
            uint32_t mode = g.ld32(r + 8);
            if (mode < 6)
            {
                // jump table 0x690A00: 0x13FFC8 + 8 * mode
                switch (g.ld32(0x690A00u + 4 * mode))
                {
                case 0x13FFC8u: mode = 0; break;
                case 0x13FFD0u: mode = 1; break;
                case 0x13FFD8u: mode = 2; break;
                case 0x13FFE0u: mode = 0x80; break;
                case 0x13FFE8u: mode = 0x81; break;
                default: mode = 0x82; break;
                }
            }
            call(rdram, ctx, runtime, 0x13FDE0u, {obj, mode});
        }
        else if (kind == 2)
        {
            ctx->f[12] = g.ldf(r + 8);
            call(rdram, ctx, runtime, 0x2570E8u, {g.ld32(obj + 0x44)});
        }
        else if (kind == 3)
        {
            const uint32_t door = g.ld32(obj + 0x44);
            for (uint32_t i = 0; i < 0xC; i += 4)
                g.st32(local + i, g.ld32(0x6909F0u + i));
            setReg(ctx, 7, 0x6909F0u);
            g.st32(obj + 0x4C, g.ld32(local + 4 * g.ld32(g.ld32(cursor) + 8)));
            g.st8(door + 2, g.ld8(obj + 0x4C));
        }
        const uint32_t cur = g.ld32(cursor);
        g.st32(cursor, cur + g.ld32(cur));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
    const uint32_t method = g.ld32(vtable + 0x44);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    (static_cast<void>(call(rdram, ctx, runtime, method, {obj + delta, g.ld32(obj + 0x50)})), retVoid(ctx));
}
