// 0x2FDAC8 SetTexturePacket (obj, reg, data, w, x): (64-bit) the key for GS register reg (below 10): data shifted into place by the register's mask
// (0x6866E8 table: 16 bytes per register, mask at +8: 0xFFFF000000 = by 24, 0xFFFFFFFFFF = by 0, 0xFF00000000 = by 32,
// others give key 0) or'd with its base; 0 for other registers; looks the key up in obj->+0x40's table (+0x60, 32-byte
// entries, count +0x64), keeping the found entry's +0x10 word as the result; then the entry at the index reached (when
// below 64) gets the key, w (+0x10), x (+0x14), the mask (+8), gp (+0x18), and the count goes up by one
#include "decomp_d.h"

PS2X_DECOMP(0x2FDAC8, SetTexturePacket, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), w = arg(ctx, 3), x = arg(ctx, 4);
    const uint64_t r = reg64(ctx, 5), data = reg64(ctx, 6);
    const uint32_t state = g.ld32(obj + 0x40), table = g.ld32(state + 0x60), regs = 0x6866E8u;
    const uint32_t regAt = regs + (static_cast<uint32_t>(r) << 4);
    uint32_t result = 0;
    uint64_t key = 0;
    if (r < 10)
    {
        const uint64_t mask = g.ld64(regAt + 8);
        int shift = -1;
        if (mask == 0xFFFF000000ull)
            shift = 24;
        else if (mask == 0xFFFFFFFFFFull)
            shift = 0;
        else if (mask == 0xFF00000000ull)
            shift = 32;
        if (shift >= 0)
            key = (data << shift) | g.ld64(regAt);
    }
    const int32_t count = static_cast<int32_t>(g.ld32(state + 0x64));
    int32_t at = 0;
    for (; at < count; ++at)
        if (key == g.ld64(table + (static_cast<uint32_t>(at) << 5)))
        {
            result = g.ld32(table + (static_cast<uint32_t>(at) << 5) + 0x10);
            break;
        }
    if (at < 0x40)
    {
        const uint32_t e = table + (static_cast<uint32_t>(at) << 5);
        g.st64(e, key);
        g.st32(e + 0x10, w);
        const uint64_t mask = g.ld64(regAt + 8);
        g.st32(e + 0x14, x);
        g.st64(e + 8, mask);
        g.st32(e + 0x18, reg(ctx, 28));
        g.st32(state + 0x64, g.ld32(state + 0x64) + 1);
    }
    ret(ctx, result);
}
