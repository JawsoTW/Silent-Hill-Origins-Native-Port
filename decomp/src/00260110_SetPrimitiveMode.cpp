// 0x260110 SetPrimitiveMode(obj, kind): picks a primitive mode for obj from the flags word at *obj->info (+0xC)
// and writes it to obj+0x29, with a flag byte built from the global byte at 0x6B3550 at obj+0x28:
//   bit 0 -> 4 / g; low byte 0 or bit 1 -> 3 / g|4; bit 4 -> 4 / g; bit 3 -> 2 / g|0x10;
//   otherwise (bit 5 ? 6 : 1) / g|0x14. Unless kind == 2, bit 1 is then ORed into obj+0x28. Returns 2 when
// kind == 2, else the new +0x28 byte.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x260110, SetPrimitiveMode, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flags = g.ld32(g.ld32(obj + 0xCu));
    const uint8_t global = g.ld8(0x6B3550u);
    uint8_t mode, bits;
    if (flags & 1u) {
        mode = 4; bits = global;
    } else if ((flags & 0xFFu) == 0 || (flags & 2u)) {
        mode = 3; bits = global | 4u;
    } else if (flags & 0x10u) {
        mode = 4; bits = global;
    } else if (flags & 8u) {
        mode = 2; bits = global | 0x10u;
    } else {
        mode = (flags & 0x20u) ? 6 : 1; bits = global | 0x14u;
    }
    g.st8(obj + 0x29u, mode);
    g.st8(obj + 0x28u, bits);
    if (reg64(ctx, 5) == 2)
        return ret(ctx, 2);
    const uint8_t updated = g.ld8(obj + 0x28u) | 2u;
    g.st8(obj + 0x28u, updated);
    return ret(ctx, updated);
}
