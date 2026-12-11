// 0x260438 OpenInstanceBuffer(object, out, size, user): when object+0x24 is set, or the geometry
// (*(object+8)+0x18) lacks flag 0x2000000 at +8, *out = 0x24CE90(that object or geometry, out, size, user).
// Otherwise *out = a new block of size + 0x18 bytes (RwMalloc, hint 0x3050D) holding {0, 0, size, geometry,
// out, user}. Returns *out.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x260438, OpenInstanceBuffer260438, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0), out = arg(ctx, 1), size = arg(ctx, 2), user = arg(ctx, 3);
    if (g.ld32(object + 0x24u) != 0) {
        g.st32(out, call(rdram, ctx, runtime, 0x24CE90u, {g.ld32(object + 8u)}));
        return ret(ctx, g.ld32(out));
    }
    const uint32_t geometry = g.ld32(g.ld32(object + 8u) + 0x18u);
    if ((g.ld32(geometry + 8u) & 0x2000000u) == 0) {
        const uint32_t r = call(rdram, ctx, runtime, 0x24CE90u, {geometry, out, size, user});
        g.st32(out, r);
        return ret(ctx, r);
    }
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc),
                                {size + 0x18u, 0x3050Du});
    g.st32(out, block);
    g.st32(block, 0);
    g.st32(g.ld32(out) + 4u, 0);
    g.st32(g.ld32(out) + 0xCu, geometry);
    g.st32(g.ld32(out) + 8u, size);
    g.st32(g.ld32(out) + 0x10u, out);
    const uint32_t result = g.ld32(out);
    g.st32(result + 0x14u, user);
    return ret(ctx, result);
}
