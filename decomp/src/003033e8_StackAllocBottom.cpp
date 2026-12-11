// 0x3033E8 StackAllocBottom (n): the same arena from the bottom (0x6B3D54 goes up by (n + 3) & ~3, limit gp-0x7320); returns the
// old bottom; when it would pass the top: puts it back, DebugPrintf(0x80000013, size), reports {1, that print's result}
// with 0x24A068 and returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x3033E8, StackAllocBottom, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28), n = arg(ctx, 0);
    const uint32_t bottom = g.ld32(0x6B3D54u), size = (n + 3) & 0xFFFFFFFCu;
    const uint32_t top = g.ld32(gp - 0x7320), nb = bottom + size;
    g.st32(0x6B3D54u, nb);
    if (!(top < nb))
    {
        ret(ctx, nb - size);
        return;
    }
    const Frame frame(ctx, 0x20);
    const uint32_t sp = frame.at(0);
    g.st32(sp, 1);
    g.st32(0x6B3D54u, nb - size);
    const uint32_t r = jal(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size});
    g.st32(sp + 4, r);
    jal(rdram, ctx, runtime, 0x24A068u, {sp});
    ret(ctx, 0);
}
