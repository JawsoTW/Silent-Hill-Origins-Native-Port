// 0x308BE0 SubmitMeshList (mesh, context): for each mesh of the list (+0x14, by calling itself): one without data (+0xC 0) gets
// it made (0x288D50, filled by 0x288120); its vertex array and count (+0 / +4, looked up through 0x24A4A8 / 0x24A530
// when +4 is -1); the render states through the device's function (0x730FE8): texture (1) = the context's +0x68
// raster (or none), and with one its address mode (9, flags & 0xFF) and filter (2, the two nibbles of 0xFF00 when
// they agree, else 0); then the batch globals at 0x7063B0 (+0x740 the mesh's +0x10, +0x744 the last vertex's last
// float, +0x728 context, +0x738 the array, +0x768 the strip count ceil((count - 0x28) / 39) above 0, +0x764 count plus
// that) and a 0x14-word packet head (0x2488F8: count, +0x504, 0x14) sent with 0x249038(+0x7E0, head + 0xC, 0); a
// failed send ends with 0, else the result is the mesh
#include "decomp_d.h"

PS2X_DECOMP(0x308BE0, SubmitMeshList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t meshReg = reg64(ctx, 4);
    const uint32_t mesh = arg(ctx, 0), context = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    if (meshReg == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t data = mesh;
    if (g.ld32(mesh + 0xC) == 0)
    {
        data = jal(rdram, ctx, runtime, 0x288D50u);
        jal(rdram, ctx, runtime, 0x288120u, {data, mesh});
    }
    uint32_t vertices, count = g.ld32(data + 4);
    if (count != 0xFFFFFFFFu)
        vertices = g.ld32(data);
    else
    {
        vertices = jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(data)});
        count = g.ld32(data + 4);
    }
    if (count == 0xFFFFFFFFu)
        count = jal(rdram, ctx, runtime, 0x24A530u, {g.ld32(data)});
    const uint32_t raster = g.ld32(context + 0x68);
    if (raster != 0)
    {
        const uint32_t flags = g.ld32(raster + 0x50);
        uint32_t filter = (flags & 0xF00) >> 8;
        if ((filter ^ ((flags & 0xF000) >> 12)) != 0)
            filter = 0;
        jal(rdram, ctx, runtime, g.ld32(0x730FE8u), {1, g.ld32(raster)});
        jal(rdram, ctx, runtime, g.ld32(0x730FE8u), {9, flags & 0xFF});
        jal(rdram, ctx, runtime, g.ld32(0x730FE8u), {2, filter});
    }
    else
        jal(rdram, ctx, runtime, g.ld32(0x730FE8u), {1, 0});
    const uint32_t batch = 0x7063B0u;
    const float last = g.ldf(count * 0x18 + vertices - 4);
    g.stf(batch + 0x740, g.ldf(mesh + 0x10));
    g.stf(batch + 0x744, last);
    g.st32(batch + 0x728, context);
    const uint32_t head = jal(rdram, ctx, runtime, 0x2488F8u);
    g.st32(batch + 0x738, vertices);
    const int32_t extra = static_cast<int32_t>(count - 0x28);
    if (extra <= 0)
        g.st32(batch + 0x768, 0);
    else
    {
        const int32_t strips = extra / 39;
        g.st32(batch + 0x768, strips + 1);
        if (extra % 39 == 0)
            g.st32(batch + 0x768, strips);
    }
    g.st32(batch + 0x764, count + g.ld32(batch + 0x768));
    g.st16(head, g.ld16(batch + 0x764));
    const uint32_t word = g.ld32(batch + 0x504);
    g.st32(head + 8, 0x14);
    g.st32(head + 4, word);
    setReg(ctx, 8, head); // t0 still holds the head
    if (jal(rdram, ctx, runtime, 0x249038u, {g.ld32(batch + 0x7E0), head + 0xC, 0, batch}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x308BE0u, {g.ld32(mesh + 0x14), context});
    setReg64(ctx, 2, meshReg);
    retVoid(ctx);
}
