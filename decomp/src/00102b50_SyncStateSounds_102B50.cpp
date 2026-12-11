// 0x102B50 SyncStateSounds_102B50(obj): keeps the sounds of the current state in step. The state's time
// (GetFloatOf198_102530 (0x102530)) is kept in +0x268; nothing more happens without sounds on (+0x290), or when the
// state
// (+0x198's first word) is still +0x264 and its time has not gone back. Otherwise each held sound id (+0x21C, +0x25C
// of
// them) still active or playing (func_1657E8 (0x1657E8), func_165828 (0x165828) on the manager at 0x338668) is
// removed
// (func_164248 (0x164248)), then dropped from the list (RemoveId21C_103880 (0x103880)). The new state is noted
// (+0x264),
// its entry +0x260 is +0x1A4 (or +0x1A0 when that is -1), method 0xA8 of the vtable +0x34 fills a request on the
// stack,
// and each sound of the entry (+0xD8 + entry * 0x60: count +0x58, ids +0x28, kinds +0x48) is started while fewer than
// 16
// are held (func_165AB8 (0x165AB8)(manager, id, +0xC, request, kind, 0)); the ones that started are held. Returns the
// entry's address (or +0x290 / 0 on the early ways out).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x102B50, SyncStateSounds_102B50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const uint32_t list = frame.at(0);
    call(rdram, ctx, runtime, 0x102530u, {obj});
    const float time = ctx->f[0];
    const bool same = g.ld32(obj + 0x264) == g.ld32(g.ld32(obj + 0x198));
    bool back = false;
    if (same)
    {
        ctx->f[0] = g.ldf(obj + 0x268);
        back = setCC(ctx, FPU_C_OLT_S(time, ctx->f[0]));
    }
    ctx->f[1] = time;
    g.stf(obj + 0x268, time);
    const uint32_t on = g.ld32(obj + 0x290);
    if (on == 0 || (same && !back))
    {
        ret(ctx, on);
        return;
    }
    uint32_t removed = 0;
    for (uint32_t i = 0; i < g.ld32(obj + 0x25C); ++i)
    {
        const uint32_t held = obj + 0x21C + 4 * i;
        if (call(rdram, ctx, runtime, 0x1657E8u, {g.ld32(0x338668u), g.ld32(held)}) == 0 &&
            call(rdram, ctx, runtime, 0x165828u, {g.ld32(0x338668u), g.ld32(held)}) == 0)
            continue;
        ++removed;
        call(rdram, ctx, runtime, 0x164248u, {g.ld32(0x338668u), g.ld32(held)});
        g.st32(list + 4 * (removed - 1), g.ld32(held));
    }
    for (uint32_t j = 0; j < removed; ++j)
        call(rdram, ctx, runtime, 0x103880u, {obj, g.ld32(list + 4 * j)});
    g.st32(obj + 0x264, g.ld32(g.ld32(obj + 0x198)));
    const uint32_t wanted = g.ld32(obj + 0x1A4);
    g.st32(obj + 0x260, wanted == 0xFFFFFFFFu ? g.ld32(obj + 0x1A0) : wanted);
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xA8));
    const uint32_t method = g.ld32(vtable + 0xAC);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {obj + delta, list});
    auto entryOf = [&]() { return g.ld32(obj + 0x260) * 0x60 + g.ld32(obj + 0xD8); };
    uint32_t entry = entryOf();
    const uint32_t manager = g.ld32(0x338668u);
    for (uint32_t k = 0; k < g.ld32(entry + 0x58); ++k)
    {
        if (g.ld32(obj + 0x25C) < 0x10)
        {
            const uint32_t kind = g.ld16(entry + 0x48 + 2 * k);
            const uint32_t sound = call(rdram, ctx, runtime, 0x165AB8u,
                                        {manager, g.ld32(entry + 0x28 + 4 * k), g.ld32(obj + 0xC), list, kind, 0});
            if (g.ld32(sound + 0x20) != 0)
            {
                const uint32_t n = g.ld32(obj + 0x25C);
                g.st32(obj + 0x21C + 4 * n, g.ld32(sound));
                g.st32(obj + 0x25C, n + 1);
            }
        }
        entry = entryOf();
    }
    ret(ctx, entry);
}
