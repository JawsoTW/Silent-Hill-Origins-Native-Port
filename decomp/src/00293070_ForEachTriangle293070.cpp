// 0x293070 ForEachTriangle293070(atomic, query) (RenderWare atomic triangle walk): the atomic's geometry (+0x18;
// its flags +8 are read before the NULL check, as in the game). Geometries flagged 0x1000000, NULL ones and ones
// with no morph targets (+0x1C) are skipped. Else a buffer of 12 bytes per vertex (+0x14) is allocated (RwMalloc, hint
// 0x10198) and filled with the morph target's (+0x5C) vertices (+0x14) transformed by the frame matrix
// (0x24EBE8(buffer, vertices, count, 0x226528(the atomic's frame +4))). Each triangle (+0x2C, 8 bytes: 3 vertex
// indexes, material index at +6) whose material (+0x20 list) passes the query's test (query +0x18 (material,
// query +8)) goes to 0x292EA8(+0x34, the untransformed vertices, i0, i1, i2, query). The buffer is freed. Returns
// the atomic.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x293070, ForEachTriangle293070, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    const uint32_t atomic = arg(ctx, 0), query = arg(ctx, 1), gl = rw_engine::kGlobals;
    const uint32_t geometry = g.ld32(atomic + 0x18u);
    if ((g.ld32(geometry + 8u) & 0x1000000u) != 0 || geometry == 0 ||
        static_cast<int32_t>(g.ld32(geometry + 0x1Cu)) <= 0)
        return ret(ctx, atomic);
    const uint32_t count = g.ld32(geometry + 0x14u);
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(count)) * 0xC;
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product))); // mult: LO / HI
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    const uint32_t buffer = call(rdram, ctx, runtime, g.ld32(gl + 0x108u), {static_cast<uint32_t>(product), 0x10198u});
    const uint32_t morph = g.ld32(geometry + 0x5Cu);
    const uint32_t matrix = call(rdram, ctx, runtime, 0x226528u, {g.ld32(atomic + 4u)});
    call(rdram, ctx, runtime, 0x24EBE8u, {buffer, g.ld32(morph + 0x14u), count, matrix});
    const uint32_t target = g.ld32(geometry + 0x34u);
    for (uint32_t i = 0; i < g.ld32(geometry + 0x10u); ++i)
    {
        const uint32_t triangle = g.ld32(geometry + 0x2Cu) + i * 8u;
        const uint32_t material = g.ld32(g.ld32(geometry + 0x20u) + (static_cast<uint32_t>(g.ld16(triangle + 6u)) << 2));
        if (call(rdram, ctx, runtime, g.ld32(query + 0x18u), {material, g.ld32(query + 8u)}) != 0)
            call(rdram, ctx, runtime, 0x292EA8u,
                 {target, g.ld32(morph + 0x14u), g.ld16(triangle), g.ld16(triangle + 2u), g.ld16(triangle + 4u), query});
    }
    call(rdram, ctx, runtime, g.ld32(gl + 0x10Cu), {buffer});
    return ret(ctx, atomic);
}
