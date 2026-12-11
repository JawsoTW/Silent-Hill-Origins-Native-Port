// 0x25BC40 DestroySectorTree25BC40(node) (RenderWare world BSP teardown): type -2 does nothing. A plane (any type
// but -1) destroys its two children (+8, +0xC) first. A sector (-1) releases its +0x34 data (0x24CD58), every entry
// of its two rings (+0x38 with 0x25D378, +0x40 with 0x25D308; the next link is read before each call), runs the
// sector plugin destructors (0x24E5F8(0x5C1280, sector)) and frees its +0x78 data (0x258990, then cleared).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25BC40, DestroySectorTree25BC40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    const uint32_t node = arg(ctx, 0);
    const uint32_t type = g.ld32(node);
    setReg(ctx, 2, 0xFFFFFFFFu); // the branch's delay slot
    if (type == 0xFFFFFFFEu)
        return retVoid(ctx);
    if (type != 0xFFFFFFFFu)
    {
        if (g.ld32(node + 8u) != 0)
            call(rdram, ctx, runtime, 0x25BC40u, {g.ld32(node + 8u)});
        if (g.ld32(node + 0xCu) != 0)
            call(rdram, ctx, runtime, 0x25BC40u, {g.ld32(node + 0xCu)});
        else
            setReg(ctx, 4, 0);
        return retVoid(ctx);
    }
    if (g.ld32(node + 0x34u) != 0)
        call(rdram, ctx, runtime, 0x24CD58u, {g.ld32(node + 0x34u)});
    const auto drain = [&](uint32_t ring, uint32_t fn) {
        for (uint32_t e = g.ld32(ring); e != ring;)
        {
            const uint32_t next = g.ld32(e);
            call(rdram, ctx, runtime, fn, {e});
            e = next;
        }
    };
    drain(node + 0x38u, 0x25D378u);
    drain(node + 0x40u, 0x25D308u);
    call(rdram, ctx, runtime, 0x24E5F8u, {0x5C1280u, node});
    const uint32_t data = g.ld32(node + 0x78u);
    if (data != 0)
    {
        call(rdram, ctx, runtime, 0x258990u, {data});
        g.st32(node + 0x78u, 0);
    }
    else
        setReg(ctx, 4, 0);
    return retVoid(ctx);
}
