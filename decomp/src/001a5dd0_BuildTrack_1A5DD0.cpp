// 0x1A5DD0 BuildTrack_1A5DD0(self, path): turns a found path into a track (AddTrack_1AA390 of the track singleton;
// its +0x1C = self+0x80, 0 when there is none). path is a list of nodes {+0 polygon, +4 next, +0x1C edge}; each one
// gets a point (Find_1AA770 of the singleton; +0x10 position, +0x20 polygon index, +0x22 edge) handed to the track
// (virtual +0x20 of the vtable at +0x18). The first point is self's start (+0x70) on its polygon; the others sit on
// the middle of the edge they cross (the edge's two corners of the polygon's 12-byte vertices from +4, the next one
// wrapping after 2), pushed off it (PushFromEdge_1A7E40); a node with no edge (-1) gives a point with no position
// set, also passed to virtual +0x28. A polygon index is (polygon - mesh base) / 0x30 for a polygon in the mesh
// (self+0x14: +4 count, +8 base), else 0xFFFF. Then SmoothPath_1A6818(self, track). Returns the track.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1A5DD0, BuildTrack_1A5DD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x100);
    static const struct { int reg; uint32_t at; } saves[] = {{18, 0xC0}, {22, 0x80}, {23, 0x70}, {30, 0x60}, {16, 0xE0}, {17, 0xD0}, {20, 0xA0}, {21, 0x90}, {19, 0xB0}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x50u)), &ctx->r[31], 8);
    g.stf(frame.at(0xF0u), ctx->f[20]);
    const uint32_t sp = frame.at(0u);
    const uint64_t selfReg = reg64(ctx, 4), pathReg = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0);
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x50u)), 8);
        ctx->f[20] = g.ldf(frame.at(0xF0u));
        retVoid(ctx);
    };
    const auto copy12 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t xy = g.ldu64(src);
        const uint32_t z = g.ld32(src + 8u);
        setReg64(ctx, lo, xy);
        setReg(ctx, hi, z);
        g.stu64(dst, xy);
        g.st32(dst + 8u, z);
    };
    const auto divu = [ctx](uint32_t a, uint32_t b) {
        ctx->lo = sext(a / b);
        ctx->hi = sext(a % b);
        return sext(a / b);
    };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    // The track's virtual function at `slot` (vtable at track+0x18) with the point.
    const auto trackCall = [&](uint64_t trackReg, uint32_t slot, uint64_t point) {
        const uint32_t track = static_cast<uint32_t>(trackReg);
        const uint32_t vtable = g.ld32(track + 0x18u);
        setReg(ctx, 2, vtable);
        setReg64(ctx, 5, point);
        const int32_t adjust = static_cast<int16_t>(g.ld16(vtable + slot));
        const uint32_t fn = g.ld32(vtable + slot + 4u);
        setReg(ctx, 3, fn);
        setReg(ctx, 4, track + static_cast<uint32_t>(adjust));
        call(rdram, ctx, runtime, fn, {});
    };
    setReg64(ctx, 22, selfReg);
    setReg(ctx, 23, 0u);
    setReg64(ctx, 30, pathReg);
    const uint32_t mesh = g.ld32(self + 0x14u); // {+4 count, +8 base}
    setReg(ctx, 19, mesh);
    call(rdram, ctx, runtime, 0x1AA4A0u, {}); // GetSingleton_1AA4A0()
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0u);
    call(rdram, ctx, runtime, 0x1AA390u, {}); // AddTrack_1AA390(singleton, 0, 0)
    const uint64_t trackReg = reg64(ctx, 2);
    const uint32_t track = static_cast<uint32_t>(trackReg);
    setReg64(ctx, 18, trackReg);
    setReg64(ctx, 17, pathReg);
    if (trackReg == 0)
        return finish(0);
    setReg(ctx, 2, g.ld16(self + 0x80u));
    g.st16(track + 0x1Cu, g.ld16(self + 0x80u));
    if (pathReg != 0)
    {
        ctx->f[20] = fbits(0x3F000000u); // 0.5
        setReg(ctx, 20, 0x30u);
        setReg(ctx, 21, sp + 0x10u);
        for (uint32_t node = static_cast<uint32_t>(pathReg); node != 0;)
        {
            call(rdram, ctx, runtime, 0x1AA4A0u, {}); // GetSingleton_1AA4A0()
            setReg64(ctx, 4, reg64(ctx, 2));
            setReg(ctx, 5, 0u);
            call(rdram, ctx, runtime, 0x1AA770u, {}); // Find_1AA770(singleton, 0): a new point
            const uint64_t pointReg = reg64(ctx, 2);
            const uint32_t point = static_cast<uint32_t>(pointReg);
            setReg64(ctx, 16, pointReg);
            if (sext(node) == pathReg)
            {
                // The start: self's position on its polygon.
                copy12(point + 0x10u, self + 0x70u, 2, 3);
                const uint32_t polygon = g.ld32(node);
                setReg(ctx, 3, polygon);
                uint32_t index = 0xFFFFu;
                if (polygon != 0)
                {
                    const uint32_t base = g.ld32(mesh + 8u);
                    setReg(ctx, 2, polygon - base);
                    if (base != 0)
                    {
                        const uint64_t q = divu(polygon - base, 0x30u);
                        setReg64(ctx, 3, q);
                        setReg(ctx, 2, g.ld32(mesh + 4u));
                        if (static_cast<int64_t>(q) >= 0 && q < static_cast<uint64_t>(sext(g.ld32(mesh + 4u))))
                            index = static_cast<uint32_t>(q);
                    }
                }
                setReg(ctx, 3, index);
                setReg(ctx, 2, 0xFFFFu);
                g.st16(point + 0x20u, static_cast<uint16_t>(index));
                g.st16(point + 0x22u, 0xFFFFu);
                trackCall(trackReg, 0x20u, pointReg); // track->virtual +0x20(point): add it
                node = g.ld32(node + 4u);
                setReg(ctx, 17, node);
                continue;
            }
            setReg(ctx, 2, 0xFFFFFFFFu);
            const uint32_t edge = g.ld32(node + 0x1Cu);
            setReg(ctx, 6, edge);
            setReg(ctx, 4, edge + 1u);
            bool noEdge = edge == 0xFFFFFFFFu;
            if (!noEdge)
            {
                // The middle of the edge, pushed off it.
                uint32_t next = edge + 1u;
                const bool wrap = 2u < next;
                setReg(ctx, 2, wrap ? 1u : 0u);
                setReg(ctx, 7, 0xCu);
                if (wrap)
                    next = 0;
                const uint32_t polygon = g.ld32(node);
                const uint32_t a = mult(edge, 0xCu) + polygon;
                const uint32_t b = mult(next, 0xCu) + polygon;
                setReg(ctx, 3, a);
                setReg(ctx, 4, b);
                copy12(sp + 0x10u, a + 4u, 5, 7);
                copy12(sp + 0x20u, b + 4u, 3, 5);
                ctx->f[0] = g.ldf(sp + 0x20u);
                ctx->f[2] = g.ldf(sp + 0x24u);
                ctx->f[1] = add_s(g.ldf(sp + 0x10u), ctx->f[0]);
                ctx->f[3] = g.ldf(sp + 0x28u);
                g.stf(sp + 0x40u, ctx->f[1]);
                ctx->f[0] = add_s(g.ldf(sp + 0x14u), ctx->f[2]);
                g.stf(sp + 0x44u, ctx->f[0]);
                ctx->f[1] = add_s(g.ldf(sp + 0x18u), ctx->f[3]);
                g.stf(sp + 0x48u, ctx->f[1]);
                copy12(sp + 0x30u, sp + 0x40u, 2, 3);
                ctx->f[1] = mul_s(g.ldf(sp + 0x30u), ctx->f[20]);
                ctx->f[2] = mul_s(g.ldf(sp + 0x34u), ctx->f[20]);
                ctx->f[0] = mul_s(g.ldf(sp + 0x38u), ctx->f[20]);
                g.stf(sp + 0x40u, ctx->f[1]);
                g.stf(sp + 0x44u, ctx->f[2]);
                g.stf(sp + 0x48u, ctx->f[0]);
                copy12(sp, sp + 0x40u, 7, 8);
                copy12(point + 0x10u, sp, 4, 5);
                g.st16(point + 0x22u, static_cast<uint16_t>(edge));

                // The polygon's index.
                const uint32_t poly = g.ld32(node);
                setReg(ctx, 3, poly);
                uint32_t index = 0xFFFFu;
                setReg(ctx, 2, 0xFFFFu);
                if (poly != 0)
                {
                    const uint32_t base = g.ld32(mesh + 8u);
                    setReg(ctx, 2, poly - base);
                    if (base != 0)
                    {
                        const uint64_t q = divu(poly - base, 0x30u);
                        setReg64(ctx, 3, q);
                        setReg(ctx, 2, 0xFFFFu);
                        if (static_cast<int64_t>(q) >= 0)
                        {
                            setReg(ctx, 2, g.ld32(mesh + 4u));
                            if (q < static_cast<uint64_t>(sext(g.ld32(mesh + 4u))))
                                index = static_cast<uint32_t>(q);
                        }
                    }
                }
                setReg64(ctx, 2, index == 0xFFFFu ? 0xFFFFu : reg64(ctx, 3));
                g.st16(point + 0x20u, static_cast<uint16_t>(index));
                const uint32_t base = g.ld32(mesh + 8u);
                setReg(ctx, 4, base);
                const uint32_t index16 = static_cast<uint32_t>(reg64(ctx, 2)) & 0xFFFFu;
                setReg(ctx, 3, index16);
                uint32_t polygonAt = 0;
                if (base != 0)
                {
                    const bool inMesh = static_cast<uint64_t>(index16) < static_cast<uint64_t>(sext(g.ld32(mesh + 4u)));
                    const uint32_t at = mult(index16, 0x30u);
                    setReg(ctx, 2, at);
                    if (inMesh)
                        polygonAt = at + base;
                }
                setReg(ctx, 4, polygonAt);
                const uint32_t xz = sp;
                ctx->f[1] = g.ldf(point + 0x10u);
                setReg(ctx, 5, edge);
                setReg(ctx, 6, xz);
                g.stf(xz, ctx->f[1]);
                ctx->f[0] = g.ldf(point + 0x18u);
                g.stf(xz + 4u, ctx->f[0]);
                call(rdram, ctx, runtime, 0x1A7E40u, {}); // PushFromEdge_1A7E40(polygon, edge, &(x, z))
                ctx->f[0] = g.ldf(xz);
                g.stf(point + 0x10u, ctx->f[0]);
                ctx->f[1] = g.ldf(xz + 4u);
                g.stf(point + 0x18u, ctx->f[1]);
            }
            trackCall(trackReg, 0x20u, pointReg); // track->virtual +0x20(point): add it
            if (noEdge)
            {
                setReg(ctx, 23, 1u);
                trackCall(trackReg, 0x28u, pointReg); // track->virtual +0x28(point)
            }
            node = g.ld32(node + 4u);
            setReg(ctx, 17, node);
            setReg(ctx, 23, 0u);
        }
    }
    setReg64(ctx, 4, selfReg);
    setReg64(ctx, 5, trackReg);
    call(rdram, ctx, runtime, 0x1A6818u, {}); // SmoothPath_1A6818(self, track)
    finish(trackReg);
}
