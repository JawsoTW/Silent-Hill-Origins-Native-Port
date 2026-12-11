// 0x2DC258 AllocAligned64 (size): p = alloc hook (0x7310D0)(size + 0x40); returns 0 if that failed, else the first 64-byte
// boundary after p, with p stored in the word just before it (for the matching free)
#include "decomp_d.h"

PS2X_DECOMP(0x2DC258, AllocAligned64, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kHook3 = 0x7310DCu;
    const uint32_t raw = jal(rdram, ctx, runtime, g.ld32(kAllocHook), {arg(ctx, 0) + 0x40});
    if (raw == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t aligned = (raw + 0x40) & ~0x3Fu;
    g.st32(aligned - 4, raw);
    ret(ctx, aligned);
}
