// 0x303370 StackAllocTop (n): takes (n + 3) & ~3 bytes off the top of the arena (top at gp-0x7320, floor at 0x6B3D54) and
// returns the new top; when it would pass the floor: puts the top back, DebugPrintf(0x80000013, size), reports
// {1, that print's result} with 0x24A068 (on its 0x20-byte frame) and returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x303370, StackAllocTop, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28), n = arg(ctx, 0);
    const uint32_t top = g.ld32(gp - 0x7320), size = (n + 3) & 0xFFFFFFFCu;
    const uint32_t floor = g.ld32(0x6B3D54u), nt = top - size;
    g.st32(gp - 0x7320, nt);
    if (!(nt < floor))
    {
        ret(ctx, nt);
        return;
    }
    const Frame frame(ctx, 0x20);
    const uint32_t sp = frame.at(0);
    g.st32(sp, 1);
    g.st32(gp - 0x7320, nt + size);
    const uint32_t r = jal(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size});
    g.st32(sp + 4, r);
    jal(rdram, ctx, runtime, 0x24A068u, {sp});
    ret(ctx, 0);
}
