// 0x27C500 WorldForAllSectorIntersections(world, intersection, callback, data) (RenderWare
// RpWorldForAllWorldSectorIntersections): calls callback(intersection, sector, data) for the world sectors the
// intersection (type at +0x18, jump table 0x6ACBE0) touches:
//   1 line: 0x276B70 WorldForAllSectorsOnLine(world, intersection, callback, data);
//   2 point: a box of zero size at the point; 4 box: the box (+0 sup, +0xC inf); both walk the sector tree from
//     world[0x1C] with a stack in the frame (point: box +0x20, stack +0x38, top pointer at +0x13C; box: +0x140,
//     +0x158, +0x25C). A plane node {type +0 (axis offset 0 / 4 / 8; negative for a leaf sector), left +8,
//     right +0xC, right value +0x10, left value +0x14} goes left when sup[axis] < the left value, else right,
//     and left too (pushed on top) when inf[axis] <= the right value. A callback returning 0 stops;
//   3 sphere: 0x276EC0 WorldForAllSectorsInSphere(world, sphere = intersection, intersection, callback, data);
//   5 atomic: its world bounding sphere (0x254CF0, copied to the frame +0x260) through 0x276EC0;
//   others: nothing.
// Returns world.
// PS2RECOMP-QUIRK: c.lt.s / c.le.s (through the upper_fpu helpers); f0 / f1 as the game leaves them.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x27C500, WorldForAllSectorIntersections, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x2E0); // the game's stack frame: point / box walk areas, the atomic's sphere
    const uint32_t world = arg(ctx, 0), intersection = arg(ctx, 1), callback = arg(ctx, 2), data = arg(ctx, 3);
    auto at = [&](uint32_t offset) { return stackFrame.at(offset); };
    auto copy = [&](uint32_t to, uint32_t from, uint32_t bytes) {
        for (uint32_t i = 0; i < bytes; ++i)
            g.st8(to + i, g.ld8(from + i));
    };
    auto ldf = [&](uint32_t a) { return fbits(g.ld32(a)); };

    // the sector tree walk for a box at `box`: the stack from `bottom`, its top pointer kept at `topAt`
    auto walk = [&](uint32_t box, uint32_t bottom, uint32_t topAt) {
        g.st32(topAt, bottom + 4u);
        g.st32(bottom, g.ld32(world + 0x1Cu));
        uint32_t top = g.ld32(topAt);
        while (bottom < top)
        {
            const uint32_t popped = g.ld32(top - 4u);
            g.st32(topAt, top - 4u);
            if (static_cast<int32_t>(g.ld32(popped)) >= 0)
                do
                {
                    const uint32_t slot = g.ld32(topAt);
                    const uint32_t node = g.ld32(slot);
                    const uint32_t axis = box + g.ld32(node);
                    ctx->f[1] = ldf(node + 0x14u);
                    ctx->f[0] = ldf(axis);
                    if (lt_s(ctx->f[0], ctx->f[1]))
                        g.st32(slot, g.ld32(node + 8u)); // left only
                    else
                    {
                        ctx->f[0] = ldf(axis + 0xCu);
                        ctx->f[1] = ldf(node + 0x10u);
                        const bool both = le_s(ctx->f[0], ctx->f[1]);
                        g.st32(slot, g.ld32(node + 0xCu)); // right
                        if (both)
                        {
                            const uint32_t left = g.ld32(node + 8u);
                            g.st32(topAt, slot + 4u);
                            g.st32(slot + 4u, left);
                        }
                    }
                } while (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(topAt)))) >= 0);
            // a leaf sector
            if (call(rdram, ctx, runtime, callback, {intersection, g.ld32(g.ld32(topAt)), data}) == 0)
                return;
            top = g.ld32(topAt);
        }
    };

    switch (g.ld32(intersection + 0x18u))
    {
    case 1: // line
        call(rdram, ctx, runtime, 0x276B70u, {world, intersection, callback, data});
        break;
    case 2: // point: a box {point, point}
        copy(at(0xC), intersection, 12);
        copy(at(0), intersection, 12);
        copy(at(0x20), at(0), 0x18);
        walk(at(0x20), at(0x38), at(0x13C));
        break;
    case 3: // sphere
        call(rdram, ctx, runtime, 0x276EC0u, {world, intersection, intersection, callback, data});
        break;
    case 4: // box
        copy(at(0x140), intersection, 0x18);
        walk(at(0x140), at(0x158), at(0x25C));
        break;
    case 5: // atomic: its world bounding sphere
    {
        const uint32_t sphere = call(rdram, ctx, runtime, 0x254CF0u, {g.ld32(intersection)});
        copy(at(0x260), sphere, 0x10);
        call(rdram, ctx, runtime, 0x276EC0u, {world, at(0x260), intersection, callback, data});
        break;
    }
    default:
        break;
    }
    return ret(ctx, world);
}
