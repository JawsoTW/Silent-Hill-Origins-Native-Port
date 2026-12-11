// 0x2805C0 AttachPlugins2805C0(): registers plugin 0x120 with six RenderWare plugin registries, in order, stopping
// at the first failure (negative result): 0x225798 (frame; size 0, callbacks 0x2812F8 / 0x281290), 0x257E00 (size 4,
// 0x281398 / 0x2813B0 / 0x27F640) storing its offset at gp-0x77E8, 0x257E48 stream callbacks (0x27FB70 / 0x27F8D8 /
// 0x280040), 0x255E78 (size 4, 0x281420 / 0x281438 / 0x281450) to gp-0x77E4, 0x255F08 (0x2814A8 / 0x281478 /
// 0x281508), 0x25B7A8 (size 4, 0x281520 / 0x281538 / 0x281550) to gp-0x77E0, 0x25B7F0 (0x2815A8 / 0x281578 /
// 0x281608). Returns 1 when all worked, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2805C0, AttachPlugins2805C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame
    const uint32_t gp = reg(ctx, 28);
    const auto failed = [&](uint32_t v) { return static_cast<int32_t>(v) < 0; };
    if (failed(call(rdram, ctx, runtime, 0x225798u, {0u, 0x120u, 0x2812F8u, 0x281290u})))
        return ret(ctx, 0);
    uint32_t v = call(rdram, ctx, runtime, 0x257E00u, {4u, 0x120u, 0x281398u, 0x2813B0u, 0x27F640u});
    g.st32(gp - 0x77E8u, v);
    if (failed(v) || failed(call(rdram, ctx, runtime, 0x257E48u, {0x120u, 0x27FB70u, 0x27F8D8u, 0x280040u})))
        return ret(ctx, 0);
    v = call(rdram, ctx, runtime, 0x255E78u, {4u, 0x120u, 0x281420u, 0x281438u, 0x281450u});
    g.st32(gp - 0x77E4u, v);
    if (failed(v) || failed(call(rdram, ctx, runtime, 0x255F08u, {0x120u, 0x2814A8u, 0x281478u, 0x281508u})))
        return ret(ctx, 0);
    v = call(rdram, ctx, runtime, 0x25B7A8u, {4u, 0x120u, 0x281520u, 0x281538u, 0x281550u});
    g.st32(gp - 0x77E0u, v);
    if (failed(v))
        return ret(ctx, 0);
    v = call(rdram, ctx, runtime, 0x25B7F0u, {0x120u, 0x2815A8u, 0x281578u, 0x281608u});
    return ret(ctx, failed(v) ? 0u : 1u);
}
