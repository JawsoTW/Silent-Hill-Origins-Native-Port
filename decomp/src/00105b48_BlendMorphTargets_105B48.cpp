// 0x105B48 BlendMorphTargets_105B48(obj): blends the morph targets of obj's geometry (+0x18). The plugin data at
// geometry + [0x6B3860] holds the target count, the target list (0x40 each) and the last weights; the new weights are
// at
// obj + [0x6B386C]. For each target whose weight changed it locks the geometry (RpGeometryLock_256620 with the
// target's
// lock flags) and adds (new - old) times the target's deltas: positions (flag 0x2), normals (0x10), RGBA bytes (0x8,
// taking off old * c and adding new * c, each cut to a whole number) and UVs (0x4). A run list (+0x10, length +0x14)
// says which vertices: a byte with the top bit applies the next (b & 0x7F) vertices, else skips that many. Then
// _256670 unlocks it and the weight is kept as the last one. Gives back obj.PS2RECOMP-QUIRK: the compares follow IEEE
// rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x105B48, BlendMorphTargets_105B48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xE0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t geo = g.ld32(obj + 0x18);
    const uint32_t morph = g.ld32(geo + g.ld32(0x6B3860u)); // count, targets, last weights
    const uint32_t weightsAt = obj + g.ld32(0x6B386Cu);
    if (morph == 0 || g.ld32(weightsAt) == 0)
    {
        setReg(ctx, 2, obj);
        retVoid(ctx);
        return;
    }
    const uint32_t keyFrame = g.ld32(geo + 0x5C);
    const uint32_t positions = g.ld32(keyFrame + 0x14), normals = g.ld32(keyFrame + 0x18);
    const uint32_t colors = g.ld32(geo + 0x30), uvs = g.ld32(geo + 0x34);

    // walks a target's run list, calling apply(vertex, n) for each changed vertex (n counts them from 0)
    struct Walk
    {
        bool any = false;  // the list was not empty
        uint32_t done = 0; // vertices changed
        uint32_t end = 0;  // the bytes read
        uint32_t last = 0; // how far the last byte's run got (0 after a skip)
    };
    auto walk = [&](uint32_t runs, auto &&apply) {
        Walk w;
        uint32_t count = g.ld32(runs + 4);
        if (count == 0)
            return w;
        w.any = true;
        uint32_t vertex = 0;
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint8_t b = g.ld8(g.ld32(runs) + i);
            w.last = 0;
            if ((b & 0x80) == 0)
            {
                vertex += b & 0x7F;
                continue;
            }
            if ((b & 0x7F) == 0)
                continue;
            do
            {
                apply(vertex, w.done);
                ++vertex;
                ++w.done;
                ++w.last;
            } while (w.last < (g.ld8(g.ld32(runs) + i) & 0x7Fu));
            count = g.ld32(runs + 4);
        }
        w.end = count;
        return w;
    };
    // the registers a walk leaves (the unlock call reads them)
    auto leftovers = [&](const Walk &w) {
        setReg(ctx, 9, w.any ? w.end : 0); // t1
        if (!w.any)
            return;
        setReg(ctx, 10, w.last); // t2
        setReg(ctx, 11, w.end);  // t3
    };
    // adds delta times a list of float vectors (size floats each) onto the vertices' ones
    auto addVectors = [&](uint32_t runs, uint32_t from, uint32_t onto, uint32_t size, float delta) {
        return walk(runs, [&](uint32_t vertex, uint32_t n) {
            const uint32_t src = from + n * size * 4, dst = onto + vertex * size * 4;
            for (uint32_t c = 0; c < size; ++c)
                g.stf(dst + 4 * c, FPU_ADD_S(g.ldf(dst + 4 * c), FPU_MUL_S(delta, g.ldf(src + 4 * c))));
        });
    };

    for (uint32_t k = 0; k < g.ld32(morph); ++k)
    {
        const float now = g.ldf(g.ld32(weightsAt) + 4 * k);
        const float was = g.ldf(g.ld32(morph + 8) + 4 * k);
        if (!setCC(ctx, FPU_C_EQ_S(now, was)))
        {
            const float delta = FPU_SUB_S(now, was);
            const uint32_t target = g.ld32(morph + 4) + k * 0x40;
            const uint32_t runs = target + 0x10;
            const uint32_t movePos = g.ld32(target + 0x20), moveNormal = g.ld32(target + 0x24);
            const uint32_t moveColor = g.ld32(target + 0x28), moveUv = g.ld32(target + 0x2C);
            setReg(ctx, 6, k + 1); // a2: left from the loop
            call(rdram, ctx, runtime, 0x256620u, {geo, g.ld32(target + 0xC)});
            if (g.ld32(target + 8) & 0x2)
            {
                const Walk w = addVectors(runs, movePos, positions, 3, delta);
                leftovers(w);
                if (w.any)
                {
                    setReg(ctx, 7, 0xC);          // a3
                    setReg(ctx, 6, w.done * 0xC); // a2
                }
            }
            if (g.ld32(target + 8) & 0x10)
            {
                const Walk w = addVectors(runs, moveNormal, normals, 3, delta);
                leftovers(w);
                if (w.any)
                {
                    setReg(ctx, 7, 0xC);
                    setReg(ctx, 6, w.done * 0xC);
                }
            }
            if (g.ld32(target + 8) & 0x8)
            {
                // each byte: take off the old weight's share and add the new one's, both cut to whole numbers
                int32_t lastBlue = 0;
                uint32_t lastDst = 0;
                const Walk w = walk(runs, [&](uint32_t vertex, uint32_t n) {
                    const uint32_t src = moveColor + 4 * n, dst = colors + 4 * vertex;
                    const float oldW = g.ldf(g.ld32(morph + 8) + 4 * k), newW = g.ldf(g.ld32(weightsAt) + 4 * k);
                    int32_t out[4];
                    for (int c = 3; c >= 0; --c)
                        out[c] = g.ld8(dst + c) - cvtWS(FPU_MUL_S(oldW, FPU_CVT_S_W(g.ld8(src + c))));
                    for (int c = 3; c >= 0; --c)
                    {
                        out[c] += cvtWS(FPU_MUL_S(newW, FPU_CVT_S_W(g.ld8(src + c))));
                        g.st8(dst + c, static_cast<uint8_t>(out[c]));
                    }
                    lastBlue = out[0];
                    lastDst = dst + 4;
                });
                leftovers(w);
                if (w.done != 0)
                {
                    setReg(ctx, 6, static_cast<uint32_t>(lastBlue)); // a2
                    setReg(ctx, 7, lastDst);                         // a3
                    setReg(ctx, 8, moveColor + 4 * w.done);          // t0
                }
            }
            if (g.ld32(target + 8) & 0x4)
                leftovers(addVectors(runs, moveUv, uvs, 2, delta));
            call(rdram, ctx, runtime, 0x256670u, {geo});
        }
        // keep the weight as the last one
        ctx->f[0] = g.ldf(g.ld32(weightsAt) + 4 * k);
        g.stf(g.ld32(morph + 8) + 4 * k, ctx->f[0]);
    }
    setReg(ctx, 2, obj);
    retVoid(ctx);
}
