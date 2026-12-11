// 0x2C55C0 AddShapeRecord_2C55C0(world, ref, part, shape, t0 matrix, t1 tag, t2 record, t3 boxes; testBox and
// extra on the stack): adds shape's collision records at record / matrix (the world's lists as
// AddShapeRecords_2C5C88 has them; their counts +0x10 / +0x1C set from where these point, and the matrix taken).
// Full lists set world +0x78 = 1 and return 0. A shape whose description (+0x5C) lacks bit 1 at +0x40 is one
// record (unless its type, u16 +0, is 0): +0 the ref's 8 bytes with part at +4, +8 the shape, +0xC tag, +0x10 the
// matrix; returns 1. Type 8 (a group, shape +0x40: +0 children of 0x60, +4 their count): each child gets a matrix
// (the given one, its own, or both multiplied by the VU0 microprogram at 0xE68) and a box (boxes, or its box
// method / func_2D4A70), and, with one child, boxes, or a box meeting testBox (VU0 microprogram 0xDF0, margin
// world +0x70), nests (tag << 16 plus the child's index); returns the child count. Others test testBox grown /
// shrunk by the margin: bit 4 (a mesh) asks shape's method +0x48 and then CollectMeshTriangles_2C5220; else (no
// boxes) the box goes into the shape's space (InverseTransformBox_2B3818), its method +0x44 adds records to the
// world's list, and each gets the ref, part, tag << 16 added to +0xC, a matrix and a box, nesting when its
// description has bit 1 (+8 = 1 then); returns that count. With boxes given those return 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2C55C0, AddShapeRecord_2C55C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0), ref = arg(ctx, 1), part = arg(ctx, 2) & 0xFFFF, shape = arg(ctx, 3);
    const uint32_t matrix = reg(ctx, 8), tag = reg(ctx, 9), record = reg(ctx, 10), boxes = reg(ctx, 11);
    const Frame frame(ctx, 0x110);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto copyQ = [&](uint32_t to, uint32_t from, uint32_t bytes) {
        to &= ~0xFu;
        from &= ~0xFu;
        for (uint32_t o = 0; o < bytes; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    auto quad = [&](uint32_t a) { a &= ~0xFu; return _mm_setr_ps(g.ldf(a), g.ldf(a + 4), g.ldf(a + 8), g.ldf(a + 12)); };
    auto storeQuad = [&](uint32_t a, __m128 v) {
        a &= ~0xFu;
        float l[4];
        std::memcpy(l, &v, 16);
        for (int k = 0; k < 4; ++k)
            g.stf(a + 4 * k, l[k]);
    };
    auto indexOf = [&](uint32_t rec) {
        return static_cast<uint32_t>(static_cast<int32_t>((rec - g.ld32(world + 0xC)) * 0xCCCCCCCDu) >> 2);
    };
    // obj's matrix into mat: the given one (description bit 2), obj's own (none given), or obj's times the given one
    auto placeMatrix = [&](uint32_t mat, uint32_t obj, uint32_t desc) {
        if (g.ld32(desc + 0x40) & 2)
            copyQ(mat, matrix, 0x40);
        else if (matrix == 0)
            copyQ(mat, obj, 0x40);
        else
        {
            for (uint32_t k = 0; k < 4; ++k)
            {
                ctx->vu0_vf[1 + k] = quad(obj + 0x10 * k);
                ctx->vu0_vf[5 + k] = quad(matrix + 0x10 * k);
            }
            ctx->vu0_tpc = 0xE68;
            runtime->executeVU0Microprogram(rdram, ctx, 0xE68);
            const uint64_t flags = static_cast<uint64_t>(g.ld32(obj + 0xC)) & g.ld32(matrix + 0xC);
            setReg64(ctx, 8, g.ld32(obj + 0xC));
            setReg64(ctx, 9, g.ld32(matrix + 0xC));
            setReg64(ctx, 10, flags);
            g.st32(mat + 0xC, static_cast<uint32_t>(flags));
            for (uint32_t k = 0; k < 4; ++k)
                storeQuad(mat + 0x10 * k, ctx->vu0_vf[9 + k]);
        }
    };
    // obj's box into box: func_2D4A70 for types 1-5 when the default at 0x683034 is set, else its method (+0x10)
    auto placeBox = [&](uint32_t obj, uint32_t desc, uint32_t mat, uint32_t box) {
        if (g.ld32(0x683034u) == 0x3372F0u && g.ld16(g.ld32(obj + 0x5C)) - 1u < 5)
            call(rdram, ctx, runtime, 0x2D4A70u, {obj, mat, 0, box});
        else
            call(rdram, ctx, runtime, g.ld32(desc + 0x10), {obj, mat, 0, box});
    };
    // AddShapeRecord_2C55C0 again for obj, with testBox / extra passed on
    auto nest = [&](uint32_t obj, uint32_t mat, uint32_t subTag, uint32_t rec, uint32_t subBoxes) {
        g.st32(at(0), g.ld32(at(0x110)));
        g.st32(at(8), g.ld32(at(0x118)));
        setReg(ctx, 8, mat);
        setReg(ctx, 9, subTag);
        setReg(ctx, 10, rec);
        setReg(ctx, 11, subBoxes);
        call(rdram, ctx, runtime, 0x2C55C0u, {world, g.ld32(at(0x40)), g.ld32(at(0x44)), obj});
    };
    const uint32_t n = indexOf(record);
    const uint32_t m = static_cast<uint32_t>(static_cast<int32_t>(matrix - g.ld32(world + 0x18)) >> 6);
    setReg(ctx, 8, m);
    g.st32(at(0x40), ref);
    g.st32(at(0x48), tag);
    g.st32(at(0x44), part);
    g.st32(world + 0x1C, m);
    g.st32(world + 0x10, n);
    if (!(m < g.ld32(world + 0x20)) || !(n < g.ld32(world + 0x14)))
    {
        g.st32(world + 0x78, 1);
        ret(ctx, 0);
        return;
    }
    const uint32_t desc = g.ld32(shape + 0x5C);
    g.st32(world + 0x1C, m + 1);
    const uint32_t flags = g.ld32(desc + 0x40);
    if (!(flags & 1))
    {
        if (g.ld16(desc) == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(record + 0x10, matrix);
        for (uint32_t b = 0; b < 8; ++b)
            g.st8(record + b, g.ld8(ref + b));
        g.st32(record + 0xC, g.ld32(at(0x48)));
        g.st32(record + 8, shape);
        g.st16(record + 4, static_cast<uint16_t>(g.ld32(at(0x44))));
        g.st32(world + 0x10, g.ld32(world + 0x10) + 1);
        ret(ctx, 1);
        return;
    }
    g.st32(at(0x48), tag << 16);
    const float margin = g.ldf(world + 0x70);
    if (g.ld16(desc) == 8)
    {
        // a group: each child, while the lists have room
        const uint32_t group = g.ld32(shape + 0x40);
        g.st32(at(0x58), tag << 16);
        g.st32(at(0x4C), 0);
        g.st32(at(0x50), g.ld32(group + 4));
        g.st32(at(0x54), g.ld32(group + 4) < 2);
        uint32_t child = g.ld32(group), rec = record;
        for (; g.ld32(at(0x4C)) < g.ld32(at(0x50)); child += 0x60)
        {
            const uint32_t used = g.ld32(world + 0x1C), recs = g.ld32(world + 0x10);
            if (!(used < g.ld32(world + 0x20)) || !(recs < g.ld32(world + 0x14)))
            {
                g.st32(world + 0x78, 1);
                break;
            }
            const uint32_t childDesc = g.ld32(child + 0x5C);
            const uint32_t mat = g.ld32(world + 0x18) + 0x40 * used, box = g.ld32(world + 0x24) + 0x20 * recs;
            placeMatrix(mat, child, childDesc);
            bool keep = true;
            if (boxes != 0)
                copyQ(box, boxes, 0x20);
            else
            {
                placeBox(child, childDesc, mat, box);
                if (g.ld32(at(0x54)) == 0)
                {
                    ctx->vu0_vf[2] = quad(box);
                    ctx->vu0_vf[1] = quad(box + 0x10);
                    ctx->vu0_vf[4] = quad(g.ld32(at(0x110)));
                    ctx->vu0_vf[3] = quad(g.ld32(at(0x110)) + 0x10);
                    uint32_t bits;
                    std::memcpy(&bits, &margin, 4);
                    setReg(ctx, 8, bits);
                    ctx->vu0_vf[5] = _mm_castsi128_ps(ctx->r[8]);
                    ctx->vu0_tpc = 0xDF0;
                    runtime->executeVU0Microprogram(rdram, ctx, 0xDF0);
                    setReg(ctx, 2, ctx->vi[1]);
                    keep = ctx->vi[1] != 0;
                }
            }
            if (keep)
            {
                nest(child, mat, g.ld32(at(0x58)), rec, boxes);
                rec = g.ld32(world + 0xC) + 0x14 * g.ld32(world + 0x10);
            }
            g.st32(at(0x58), g.ld32(at(0x58)) + 1);
            g.st32(at(0x4C), g.ld32(at(0x4C)) + 1);
        }
        ret(ctx, g.ld32(at(0x50)));
        return;
    }
    // testBox grown at the minimum and shrunk at the maximum by the margin
    const uint32_t testBox = g.ld32(at(0x110));
    for (const uint32_t o : {0x30u, 0x34u, 0x38u})
        g.stf(at(o), margin);
    const float lowX = FPU_ADD_S(g.ldf(testBox), margin), lowY = FPU_ADD_S(g.ldf(testBox + 4), margin);
    const float lowZ = FPU_ADD_S(g.ldf(testBox + 8), margin);
    g.stf(at(0x10), lowX);
    g.stf(at(0x14), lowY);
    g.stf(at(0x18), lowZ);
    const float highX = FPU_SUB_S(g.ldf(testBox + 0x10), margin), highY = FPU_SUB_S(g.ldf(testBox + 0x14), margin);
    const float highZ = FPU_SUB_S(g.ldf(testBox + 0x18), margin);
    g.stf(at(0x20), highX);
    g.stf(at(0x24), highY);
    g.stf(at(0x28), highZ);
    ctx->f[0] = highZ;
    ctx->f[1] = highX;
    ctx->f[2] = highY;
    if (flags & 4)
    {
        // a mesh
        if (boxes != 0)
        {
            ret(ctx, 0);
            return;
        }
        setReg(ctx, 8, world + 0x44);
        if (call(rdram, ctx, runtime, g.ld32(shape + 0x48), {shape, matrix, at(0x10), g.ld32(at(0x118))}) == 0)
        {
            ret(ctx, 0);
            return;
        }
        setReg(ctx, 8, g.ld32(at(0x48)));
        setReg(ctx, 9, shape);
        (static_cast<void>(call(rdram, ctx, runtime, 0x2C5220u, {world, g.ld32(at(0x40)), g.ld32(at(0x44)), matrix})), retVoid(ctx));
        return;
    }
    if (boxes != 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x2B3818u, {at(0x10), at(0x10), matrix});
    g.st32(at(0x4C), 0);
    g.st32(at(0x50), call(rdram, ctx, runtime, g.ld32(shape + 0x44), {shape, at(0x10), g.ld32(at(0x118)), world + 0xC}));
    uint32_t rec = record, box = g.ld32(world + 0x24) + 0x20 * indexOf(record);
    uint32_t next = g.ld32(world + 0xC) + 0x14 * g.ld32(world + 0x10);
    for (; g.ld32(at(0x4C)) < g.ld32(at(0x50)); rec += 0x14, box += 0x20)
    {
        const uint32_t used = g.ld32(world + 0x1C);
        if (!(used < g.ld32(world + 0x20)))
        {
            g.st32(world + 0x78, 1);
            break;
        }
        const uint32_t obj = g.ld32(rec + 8), objDesc = g.ld32(obj + 0x5C);
        const uint32_t mat = g.ld32(world + 0x18) + 0x40 * used;
        g.st32(rec, g.ld32(ref));
        g.st32(rec + 0xC, g.ld32(rec + 0xC) + g.ld32(at(0x48)));
        g.st16(rec + 4, static_cast<uint16_t>(g.ld32(at(0x44))));
        g.st32(rec + 0x10, mat);
        placeMatrix(mat, obj, objDesc);
        placeBox(obj, objDesc, mat, box);
        if (g.ld32(objDesc + 0x40) & 1)
        {
            nest(obj, mat, g.ld32(rec + 0xC), next, 0);
            g.st32(rec + 8, 1);
            next = g.ld32(world + 0xC) + 0x14 * g.ld32(world + 0x10);
        }
        else
            g.st32(world + 0x1C, g.ld32(world + 0x1C) + 1);
        g.st32(at(0x4C), g.ld32(at(0x4C)) + 1);
    }
    ret(ctx, g.ld32(at(0x50)));
}
