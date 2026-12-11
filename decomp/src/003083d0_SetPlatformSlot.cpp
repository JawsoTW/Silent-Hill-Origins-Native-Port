// 0x3083D0 SetPlatformSlot (obj, item, n): puts item in slot n (0-9) of obj's slot table (0x304358(obj); made with 0x308368(obj) when
// missing) when item's platform name (+0xC) is "PS2" by the compare hook at 0x7310B0 (0 = same); slots 0-5 (the game's table at 0x6B0E10)
// first need item->+8 to have one of the bits 0x68000000 / 0x6C000000 / 0x64000000 / 0x6C000000 / 0x6E000000 (+ bit 0x4000) /
// 0x6E000000 and one compare more before (0 when it differs); returns obj, or 0 when obj / item is 0, n > 9, the bits are missing or the
// table can't be made; a different name on the last compare returns obj unchanged
#include "decomp_d.h"

PS2X_DECOMP(0x3083D0, SetPlatformSlot, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1), n = arg(ctx, 2);
    const Frame frame(ctx, 0x40);
    const uint32_t kCompareHook = 0x7310B0u, kPS2 = 0x6B36C8u;
    const auto compare = [&] { return jal(rdram, ctx, runtime, g.ld32(kCompareHook), {g.ld32(item + 0xC), kPS2}); };

    if (obj == 0 || item == 0 || n >= 10)
    {
        ret(ctx, 0);
        return;
    }
    if (n < 6)
    {
        static const uint32_t kNeed[6] = {0x68000000u, 0x6C000000u, 0x64000000u, 0x6C000000u, 0x6E000000u, 0x6E000000u};
        const uint32_t flags = g.ld32(item + 8);
        if ((flags & kNeed[n]) == 0 || (n == 4 && (flags & 0x4000) == 0))
        {
            ret(ctx, 0);
            return;
        }
        if (compare() != 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    if (compare() != 0)
    {
        ret(ctx, obj);
        return;
    }
    uint32_t table = jal(rdram, ctx, runtime, 0x304358u, {obj});
    if (table == 0)
    {
        if (jal(rdram, ctx, runtime, 0x308368u, {obj}) == 0)
        {
            ret(ctx, 0);
            return;
        }
        table = jal(rdram, ctx, runtime, 0x304358u, {obj});
    }
    g.st32(table + n * 4, item);
    ret(ctx, obj);
}
