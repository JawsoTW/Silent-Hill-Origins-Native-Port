// 0x289298 BuildShapeFromDesc (shape, desc): builds shape from a description by its kind (desc+0): 1 through 0x28B838, 2 through 0x28DBA0;
// 3 and 4 through two temporary path builders (0x24DAB8(3, 2 / 3, 1) with a stack result pair): the description is added
// to the first (0x2898F8), its result (0x24D9A8) goes to the second, which shape takes (0x2897A0, 0x289980), and the result
// buffer is freed through the hook at 0x7310D4. Returns shape, or 0 for other kinds or when a step fails
#include "decomp_d.h"

PS2X_DECOMP(0x289298, BuildShapeFromDesc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t shape = arg(ctx, 0), desc = arg(ctx, 1);
    const uint32_t kind = g.ld32(desc);
    const auto result = [&]() { return static_cast<uint32_t>(reg64(ctx, 2)); };
    switch (kind)
    {
    case 1:
    case 2:
        jal(rdram, ctx, runtime, kind == 1 ? 0x28B838u : 0x28DBA0u, {shape, desc});
        ret(ctx, result() != 0 ? shape : 0);
        return;
    case 3:
    case 4:
    {
        const uint32_t pair = frame.at(0);
        g.st32(pair + 4, 0);
        g.st32(pair, 0);
        jal(rdram, ctx, runtime, 0x24DAB8u, {3, 2, pair});
        const uint32_t first = result();
        jal(rdram, ctx, runtime, 0x2898F8u, {desc, first, 0});
        if (result() == 0)
            break;
        jal(rdram, ctx, runtime, 0x24D9A8u, {first, pair});
        jal(rdram, ctx, runtime, 0x24DAB8u, {3, 1, pair});
        const uint32_t second = result();
        jal(rdram, ctx, runtime, 0x2897A0u, {shape, second});
        jal(rdram, ctx, runtime, 0x289980u, {shape, second, 0});
        if (result() == 0)
            break;
        jal(rdram, ctx, runtime, 0x24D9A8u, {second, pair});
        jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {g.ld32(pair)});
        ret(ctx, shape);
        return;
    }
    default:
        break;
    }
    ret(ctx, 0);
}
