// 0x183900 SetupHierarchy_183900(obj): takes the clump obj+0xA8's hierarchy (Query2266F0 (0x206F90)) into +0xA0,
// sets its flags 0x3000, attaches it (RpHAnimHierarchyAttach (0x250638)), sets its callback 0x183DF0 (SetFields18
// (0x276450)(its +0x20, 0x183DF0, obj)), resets every node matrix (+8, 64 bytes each, count +4) to identity with
// the 0x20003 flags, calls CountStride (0x276338)(obj+0xA4), keeps the LTM of the clump's camera frame (
// RpClumpForAllCameras (0x2551E0)(clump, 0x183DD0, &camera), RwFrameGetLTM (0x226528)) in +0xAC and the node with id
// 9998 (0x270E; list +0x10, 16 bytes each, its +0xC plus 0x10) in +0xB0 (0 when none). v0 = that node.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x183900, SetupHierarchy_183900, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t hierarchy = call(rdram, ctx, runtime, 0x206F90u, {g.ld32(obj + 0xA8)});
    g.st32(obj + 0xA0, hierarchy);
    g.st32(hierarchy, g.ld32(hierarchy) | 0x3000u);
    call(rdram, ctx, runtime, 0x250638u, {g.ld32(obj + 0xA0)});
    call(rdram, ctx, runtime, 0x276450u, {g.ld32(g.ld32(obj + 0xA0) + 0x20), 0x183DF0u, obj});
    auto matrixOf = [&](int32_t i) { return g.ld32(g.ld32(obj + 0xA0) + 8) + static_cast<uint32_t>(i) * 64; };
    if (static_cast<int32_t>(g.ld32(g.ld32(obj + 0xA0) + 4)) > 0)
    {
        ctx->f[1] = 1.0f;
        ctx->f[0] = 0.0f;
        int32_t i = 0;
        do
        {
            uint32_t m = matrixOf(i);
            for (uint32_t off : {0x0u, 0x28u, 0x14u})
                g.stf(m + off, 1.0f);
            m = matrixOf(i);
            for (uint32_t off : {0x4u, 0x10u, 0x8u})
                g.stf(m + off, 0.0f);
            m = matrixOf(i);
            for (uint32_t off : {0x18u, 0x24u, 0x20u})
                g.stf(m + off, 0.0f);
            m = matrixOf(i);
            for (uint32_t off : {0x30u, 0x38u, 0x34u})
                g.stf(m + off, 0.0f);
            m = matrixOf(i);
            g.st32(m + 0xC, g.ld32(m + 0xC) | 0x20003u);
            ++i;
        } while (i < static_cast<int32_t>(g.ld32(g.ld32(obj + 0xA0) + 4)));
    }
    call(rdram, ctx, runtime, 0x276338u, {g.ld32(obj + 0xA4)});
    const uint32_t camera = frame.at(0);
    g.st32(camera, 0);
    call(rdram, ctx, runtime, 0x2551E0u, {g.ld32(obj + 0xA8), 0x183DD0u, camera});
    g.st32(obj + 0xAC, call(rdram, ctx, runtime, 0x226528u, {g.ld32(g.ld32(camera) + 4)}));
    const uint32_t h = g.ld32(obj + 0xA0);
    const int32_t count = static_cast<int32_t>(g.ld32(h + 4));
    uint32_t found = 0;
    uint32_t entry = g.ld32(h + 0x10);
    for (int32_t i = 0; i < count; ++i, entry += 0x10)
        if (g.ld32(entry) == 0x270Eu)
        {
            found = g.ld32(entry + 0xC) + 0x10;
            break;
        }
    g.st32(obj + 0xB0, found);
    ret(ctx, found);
}
