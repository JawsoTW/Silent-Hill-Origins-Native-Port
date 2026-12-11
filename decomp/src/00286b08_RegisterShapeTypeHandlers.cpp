// 0x286B08 RegisterShapeTypeHandlers (): registers the handler tables of type 0x11F with fourteen subsystems, alternately (8, 0x11F, 0x287150,
// 0x287168, 0x2872B8) and (0x11F, 0x2872E8, 0x2873A8, 0x287520) style, after 0x225798(0, 0x11F, 0x287120, 0x287138);
// each id is kept at gp-0x776C .. gp-0x7738. Stops with 0 at the first negative id (the 4th and 5th steps check the
// 2nd and 3rd ids again instead of their own); returns 1 when the last one is >= 0 (funcs2 starts it 4 words early)
#include "decomp_d.h"

PS2X_DECOMP(0x286B08, RegisterShapeTypeHandlers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const auto result = [&]() { return static_cast<int64_t>(reg64(ctx, 2)); };
    const auto slot = [](uint32_t off) { return 0x6BB070u - off; };
    jal(rdram, ctx, runtime, 0x225798u, {0, 0x11F, 0x287120u, 0x287138u});
    if (result() < 0)
    {
        ret(ctx, 0);
        return;
    }
    // the two argument styles
    const auto withEight = [&](uint32_t fn) { jal(rdram, ctx, runtime, fn, {8, 0x11F, 0x287150u, 0x287168u, 0x2872B8u}); };
    const auto withTables = [&](uint32_t fn) { jal(rdram, ctx, runtime, fn, {0x11F, 0x2872E8u, 0x2873A8u, 0x287520u}); };
    struct Step { uint32_t fn; bool eight; uint32_t keep; uint32_t check; };
    static const Step kSteps[] = {
        {0x256C90u, true, 0x776C, 0}, {0x256CD8u, false, 0x7768, 0}, {0x25B7A8u, true, 0x7764, 0x776C}, {0x25B7F0u, false, 0x7760, 0x7768},
        {0x226890u, true, 0x775C, 0}, {0x222E58u, false, 0x7758, 0}, {0x2251C0u, true, 0x7754, 0}, {0x303218u, false, 0x7750, 0},
        {0x2575C8u, true, 0x774C, 0}, {0x257610u, false, 0x7748, 0}, {0x257E00u, true, 0x7744, 0}, {0x257E48u, false, 0x7740, 0},
        {0x22B1E8u, true, 0x773C, 0}};
    for (const Step &step : kSteps)
    {
        if (step.eight)
            withEight(step.fn);
        else
            withTables(step.fn);
        g.st32(slot(step.keep), static_cast<uint32_t>(reg64(ctx, 2)));
        const bool failed = step.check != 0 ? static_cast<int32_t>(g.ld32(slot(step.check))) < 0 : result() < 0;
        if (failed)
        {
            ret(ctx, 0);
            return;
        }
    }
    withTables(0x223240u);
    g.st32(slot(0x7738), static_cast<uint32_t>(reg64(ctx, 2)));
    ret(ctx, result() < 0 ? 0 : 1);
}
