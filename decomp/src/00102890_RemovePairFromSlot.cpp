// 0x102890 RemovePairFromSlot(obj, i, j, slot): slot -1 means obj->+0x1A0; in entry slot of the array
// obj->+0xD8 (0x60 bytes each: words at +0x28, halfwords at +0x48, count at +0x58) removes index max(i, j) and then
// min(i, j) (unsigned) by moving the last one into its place (only when the count is 2 or more), the count going down
// by one each time either way; returns the count left
#include "ps2x_decomp.h"

PS2X_DECOMP(0x102890, RemovePairFromSlot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t i = reg64(ctx, 5), j = reg64(ctx, 6);
    const uint64_t kNone = sext(0xFFFFFFFFu);
    uint64_t slot = reg64(ctx, 7);
    if (slot == kNone)
        slot = sext(g.ld32(obj + 0x1A0));
    const uint32_t first = static_cast<uint32_t>(j < i ? i : j), second = static_cast<uint32_t>(j < i ? j : i);
    uint32_t count = 0;
    for (int pass = 0; pass < 2; ++pass)
    {
        if (pass == 1 && slot == kNone)
            slot = sext(g.ld32(obj + 0x1A0));
        const uint32_t at = pass == 0 ? first : second;
        const uint32_t off = static_cast<uint32_t>(slot) * 0x60u;
        const uint32_t e = g.ld32(obj + 0xD8) + off;
        const uint32_t n = g.ld32(e + 0x58);
        if (n >= 2)
        {
            g.st32(e + 0x28 + at * 4, g.ld32(e + 0x28 + (n - 1) * 4));
            const uint32_t e2 = g.ld32(obj + 0xD8) + off;
            g.st16(e2 + 0x48 + at * 2, g.ld16(e2 + 0x48 + (n - 1) * 2));
        }
        const uint32_t e3 = g.ld32(obj + 0xD8) + off;
        count = g.ld32(e3 + 0x58) - 1;
        g.st32(e3 + 0x58, count);
    }
    ret(ctx, count);
}
