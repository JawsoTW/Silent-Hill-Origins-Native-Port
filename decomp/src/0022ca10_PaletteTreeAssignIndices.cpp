// 0x22CA10 PaletteTreeAssignIndices(node, palette, index, depth) (RenderWare palette quantizer): gives each node at
// the given depth below node (16 children at +0x1C) the next palette index: at depth 0 (or below) the node's
// colour goes into palette entry index (0x22BC38(palette + index*4, node)), the node remembers its index (byte
// +0x18) and index + 1 is returned; deeper, the children are done in order. A NULL node returns index unchanged.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22CA10, PaletteTreeAssignIndices, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t node = arg(ctx, 0);
    const uint64_t palette = reg64(ctx, 5);
    uint64_t index = reg64(ctx, 6);
    const int64_t depth = static_cast<int64_t>(reg64(ctx, 7));
    if (node == 0)
    {
        setReg64(ctx, 2, index);
        ctx->pc = reg(ctx, 31);
        return;
    }
    if (depth > 0)
    {
        for (uint32_t child = node + 0x1Cu, left = 16; left != 0; child += 4u, --left)
        {
            setReg(ctx, 4, g.ld32(child));
            setReg64(ctx, 5, palette);
            setReg64(ctx, 6, index);
            setReg(ctx, 7, static_cast<uint32_t>(depth) - 1u);
            call(rdram, ctx, runtime, 0x22CA10u);
            index = reg64(ctx, 2);
        }
        setReg64(ctx, 2, index);
        ctx->pc = reg(ctx, 31);
        return;
    }
    setReg(ctx, 4, static_cast<uint32_t>(palette) + (static_cast<uint32_t>(index) << 2));
    setReg(ctx, 5, node);
    call(rdram, ctx, runtime, 0x22BC38u);
    g.st8(node + 0x18u, static_cast<uint8_t>(index));
    return ret(ctx, static_cast<uint32_t>(index) + 1u);
}
