// 0x23A588 LinkDrawBuffers23A588(): attaches this frame's pair of 16-byte buffer records (0x7355C0/0x7355D0 on odd
// frames, gp-0x7B4C bit 0, else 0x7355E0/0x7355F0) to the two rasters at gp-0x7B68 and gp-0x7B64. For each set
// raster (ext at raster + engine raster-plugin offset, gp-0x6F04) the old record loses its back-link, the new one
// gets the raster and becomes ext+0x58, and the record's base (+4 >> 6) goes into the 14-bit fields of ext+8 (bits
// 0-13) and ext+0xC (bits 5-18, plus ext+0x10).
#include "ps2x_decomp.h"

namespace
{
// One raster: returns the last value the game leaves in v0.
uint32_t linkBuffer(const ps2x_decomp::Guest& g, uint32_t gp, uint32_t slot, uint32_t record)
{
    const uint32_t raster = g.ld32(gp + slot);
    const uint32_t extOffset = g.ld32(gp - 0x6F04u);
    if (raster == 0)
        return extOffset;
    const uint32_t ext = raster + extOffset;
    const uint32_t old = g.ld32(ext + 0x58u);
    if (old != 0)
    {
        g.st32(old, 0);
        g.st32(ext + 0x58u, 0);
    }
    g.st32(record, g.ld32(gp + slot));
    g.st32(ext + 0x58u, record);
    const uint32_t extra = g.ld32(ext + 0x10u);
    const uint32_t base = g.ld32(record + 4u) >> 6;
    const uint32_t word8 = (g.ld32(ext + 8u) & 0xFFFFC000u) | (base & 0x3FFFu);
    const uint32_t field = ((base + extra) & 0x3FFFu) << 5;
    const uint32_t wordC = (g.ld32(ext + 0xCu) & 0xFFF8001Fu) | field;
    g.st32(ext + 8u, word8);
    g.st32(ext + 0xCu, wordC);
    return field;
}
} // namespace

PS2X_DECOMP(0x23A588, LinkDrawBuffers23A588, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const bool odd = (g.ld32(gp - 0x7B4Cu) & 1u) != 0;
    const uint32_t first = odd ? 0x7355C0u : 0x7355E0u, second = odd ? 0x7355D0u : 0x7355F0u;
    linkBuffer(g, gp, static_cast<uint32_t>(-0x7B68), first);
    return ret(ctx, linkBuffer(g, gp, static_cast<uint32_t>(-0x7B64), second));
}
