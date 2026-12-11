// 0x21A758 PartitionPolygons(list, plane, outA, outB, freeOn): sorts a polygon list (+0 head linked by +0xC, +4
// count) by ClassifyPolygon 0x21A288 against the plane into two new lists (8 bytes from 0x2023C0, stored at outA /
// outB): 0 goes to A, 1 to B, 2 (on the plane) to A or, with freeOn, is freed (0x21B318); 3 (straddling) is copied
// (0x21B2D8; vertices from 0x21B348 in a fresh circular list), the original clipped by the plane and the copy by
// the negated plane (0x21A468), then the original goes to A and the copy to B. Returns 1.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x21A758, PartitionPolygons, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), plane = arg(ctx, 1), outA = arg(ctx, 2), outB = arg(ctx, 3);
    const uint32_t freeOn = arg(ctx, 4);
    const Frame frame(ctx, 0xD0);
    std::memcpy(mem(rdram, frame.at(0xC0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    g.st32(frame.at(0x20), freeOn);
    const uint32_t flipped = frame.at(0);

    // the two new lists
    setReg(ctx, 4, 8);
    setReg(ctx, 5, 2);
    call(rdram, ctx, runtime, 0x2023C0u, {});
    uint32_t l = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(outA, l);
    g.st32(l + 4u, 0);
    g.st32(l + 0u, 0);
    call(rdram, ctx, runtime, 0x2023C0u, {8u, 2u});
    l = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(outB, l);
    g.st32(l + 4u, 0);
    g.st32(l + 0u, 0);

    // push a polygon on the list at out (when there is one)
    const auto push = [&](uint32_t out, uint32_t p) {
        const uint32_t dst = g.ld32(out);
        if (p == 0)
            return;
        g.st32(p + 0xCu, g.ld32(dst));
        g.st32(dst, p);
        g.st32(dst + 4u, g.ld32(dst + 4u) + 1u);
    };

    while (g.ld32(list) != 0)
    {
        const uint32_t p = g.ld32(list);
        if (p != 0)
        {
            g.st32(list, g.ld32(p + 0xCu));
            g.st32(p + 0xCu, 0);
            g.st32(list + 4u, g.ld32(list + 4u) - 1u);
        }
        call(rdram, ctx, runtime, 0x21A288u, {p, plane}); // ClassifyPolygon
        const int32_t where = static_cast<int32_t>(reg64(ctx, 2));
        if (where == 0)
            push(outA, p);
        else if (where == 1)
            push(outB, p);
        else if (where == 2)
        {
            if (g.ld32(frame.at(0x20)) != 0)
                call(rdram, ctx, runtime, 0x21B318u, {p}); // free it
            else
                push(outA, p);
        }
        else if (where == 3)
        {
            call(rdram, ctx, runtime, 0x21B2D8u); // a new polygon
            const uint32_t copy = static_cast<uint32_t>(reg64(ctx, 2));
            uint32_t other = 0;
            if (copy != 0)
            {
                g.st32(copy + 8u, g.ld32(p + 8u));
                g.st32(copy + 0u, g.ld32(p + 0u));
                g.st32(copy + 0x14u, g.ld32(p + 0x14u));
                other = copy;
                uint32_t v = g.ld32(p + 4u), prev = 0;
                for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(p + 8u)); ++i, v = g.ld32(v + 0x10u))
                {
                    call(rdram, ctx, runtime, 0x21B348u); // a new vertex
                    const uint32_t nv = static_cast<uint32_t>(reg64(ctx, 2));
                    if (nv == 0)
                    {
                        other = 0;
                        break;
                    }
                    const uint64_t xy = g.ldu64(v);
                    const uint32_t z = g.ld32(v + 8u);
                    g.stu64(nv, xy);
                    g.st32(nv + 8u, z);
                    setReg64(ctx, 4, xy);
                    setReg(ctx, 5, z);
                    g.st32(nv + 0xCu, g.ld32(v + 0xCu));
                    if (prev == 0)
                    {
                        g.st32(copy + 4u, nv);
                        g.st32(nv + 0x10u, nv);
                    }
                    else
                    {
                        g.st32(nv + 0x10u, g.ld32(prev + 0x10u));
                        g.st32(prev + 0x10u, nv);
                    }
                    prev = nv;
                }
            }
            // the plane turned round, on the stack
            g.stu64(flipped, g.ldu64(plane));
            g.stu64(flipped + 8u, g.ldu64(plane + 8u));
            g.stu64(flipped + 0x10u, g.ldu64(plane + 0x10u));
            for (uint32_t k = 0; k < 4; ++k)
            {
                const float f = neg_s(g.ldf(flipped + k * 4u));
                ctx->f[k == 3 ? 0 : k + 1] = f;
                g.stf(flipped + k * 4u, f);
            }
            call(rdram, ctx, runtime, 0x21A468u, {p, plane});       // ClipPolygonBehind
            call(rdram, ctx, runtime, 0x21A468u, {other, flipped}); // ClipPolygonBehind
            push(outA, p);
            push(outB, other);
        }
    }
    ret(ctx, 1u);
}
