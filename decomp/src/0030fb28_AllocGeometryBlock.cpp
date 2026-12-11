// 0x30FB28 AllocGeometryBlock (a, b, c): one allocation (alloc hook at 0x7310D0, flags 0x30900) holding a 0xA0-byte header and five arrays laid out
// from the 16-bit counts: a 12-byte entries (16-aligned), a + 1 halves (16-aligned), c 12-byte entries, c + 1 halves, b 12-byte
// entries (each 4-aligned) and b halves; the header gets the size (+0), pointers to each (+8 .. +0x18, +4 = header end),
// the counts (+0x1C a, +0x1E c, +0x20 b), +0x90 = 1, +0x94 = 0; returns it (no check for a failed allocation)
#include "decomp_d.h"

PS2X_DECOMP(0x30FB28, AllocGeometryBlock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0) & 0xFFFF, b = arg(ctx, 1) & 0xFFFF, c = arg(ctx, 2) & 0xFFFF;
    const uint32_t offA = ((((a * 12 + 0xA0) & 0xFFFF) + 0xF) & 0xFFF0);
    const uint32_t offA2 = ((((offA + (a + 1) * 2) & 0xFFFF) + 0xF) & 0xFFF0);
    const uint32_t offC = (offA2 + c * 12) & 0xFFFC;
    const uint32_t offC2 = ((((offC + (c + 1) * 2) & 0xFFFF) + 3) & 0xFFFC);
    const uint32_t offB = (offC2 + b * 12) & 0xFFFC;
    const uint32_t size = (offB + b * 2) & 0xFFFF;
    jal(rdram, ctx, runtime, g.ld32(0x7310D0u), {size, 0x30900u});
    const uint32_t p = reg(ctx, 2);
    g.st32(p, size);
    g.st32(p + 8, p + offA);
    g.st32(p + 0xC, p + offA2);
    g.st32(p + 0x10, p + offC);
    g.st32(p + 0x14, p + offC2);
    g.st32(p + 0x18, p + offB);
    g.st16(p + 0x1C, static_cast<uint16_t>(a));
    g.st16(p + 0x20, static_cast<uint16_t>(b));
    g.st16(p + 0x1E, static_cast<uint16_t>(c));
    g.st32(p + 4, p + 0xA0);
    g.st32(p + 0x90, 1);
    g.st32(p + 0x94, 0);
    retVoid(ctx); // v0: the allocation, as the hook returned it
}
