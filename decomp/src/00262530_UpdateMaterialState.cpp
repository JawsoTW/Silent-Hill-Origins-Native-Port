// 0x262530 UpdateMaterialState(obj): unless the current camera (0x730FCC) has flag 0x1000000 (+8), clears bit 0 of
// obj +0x14 and stores the state word (the camera's flag byte & 0x9D) << 16 | halfword +6 of obj +0xC at obj +0x18.
// Compares it with +0x28 of the object at (obj +0x10) -> +4: equal leaves things; same upper byte sets bit 2 of
// +0x14, else bit 3. v0 is left as the game leaves it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x262530, UpdateMaterialState, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t camera = g.ld32(0x730FCCu);
    const uint32_t big = g.ld32(camera + 8) & 0x1000000u;
    if (big != 0)
        return ret(ctx, big);
    const uint32_t mode = g.ld8(camera + 8) & 0x9D;
    const uint32_t flags = g.ld32(obj + 0x14) & 0xFFFFFFFEu;
    const uint32_t state = g.ld16(g.ld32(obj + 0xC) + 6) | (mode << 16);
    g.st32(obj + 0x14, flags);
    g.st32(obj + 0x18, state);
    const uint32_t other = g.ld32(g.ld32(obj + 0x10) + 4);
    if (other == 0)
        return ret(ctx, 0);
    const uint32_t old = g.ld32(other + 0x28);
    if (state == old)
        return ret(ctx, old >> 16);
    const uint32_t result = (state >> 16) == ((old >> 16) & 0xFF) ? (flags | 4) : (flags | 8);
    g.st32(obj + 0x14, result);
    ret(ctx, result);
}
