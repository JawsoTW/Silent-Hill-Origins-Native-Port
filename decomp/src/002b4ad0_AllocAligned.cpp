// 0x2B4AD0 AllocAligned (size, align, tag): raw = alloc hook (0x7310D0)(size + align, tag); 0 if that failed. Else
// pad = (align - raw % align) & 0xFF, or align & 0xFF when that is 0 (align 0: break 7); returns raw + pad with pad in
// the byte just before it (for the matching free)
#include "decomp_d.h"

PS2X_DECOMP(0x2B4AD0, AllocAligned, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kAllocTagged = 0x7310DCu;
    const uint32_t align = arg(ctx, 1);
    const uint32_t raw = jal(rdram, ctx, runtime, g.ld32(kAllocHook), {arg(ctx, 0) + align, arg(ctx, 2)});
    if (raw == 0)
    {
        ret(ctx, 0);
        return;
    }
    divuLo(ctx, raw, align);
    if (align == 0)
        divZeroBreak(rdram, ctx, runtime);
    uint32_t pad = (align - static_cast<uint32_t>(ctx->hi)) & 0xFF;
    if (pad == 0)
        pad = align & 0xFF;
    const uint32_t aligned = raw + pad;
    g.st8(aligned - 1, static_cast<uint8_t>(pad));
    ret(ctx, aligned);
}
