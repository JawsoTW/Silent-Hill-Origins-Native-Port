// 0x2EDE10 CreateBitmapPool2EDE10 (tag, total, unit, pool, buffer): sets up a unit allocator over `total` bytes in units of `unit` (see
// FindFreeRun2EE028): the header comes from the pool 0x70F0D0 when not given (bit 0 of +9 then), its bitmap of
// (total / unit) rounded up to 8 bits is `buffer` or allocated with 0x2DC1D8(.., 0x30000) (bit 1), cleared (0x3124F4 =
// memset). +8 = the bit length of the rounded count (table 0x5C0300), +0 bitmap, +4 its bytes, +0xC tag, +0x10 total,
// +0x14 unit. A failed bitmap allocation gives the header back to 0x70F0D0 (even a given one) and returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x2EDE10, CreateBitmapPool2EDE10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tag = arg(ctx, 0), total = arg(ctx, 1), unit = arg(ctx, 2), buffer = arg(ctx, 4);
    uint32_t pool = arg(ctx, 3);
    const Frame frame(ctx, 0xB0);
    g.st32(frame.at(0), tag);
    g.st32(frame.at(4), 0);
    if (pool == 0)
    {
        pool = jal(rdram, ctx, runtime, 0x2E0600u, {0x70F0D0u, 0x30800u});
        g.st32(frame.at(4), 1);
        if (pool == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t units = (total / unit + 7) & 0xFFFFFFF8u; // unit 0 traps (break 7) in the game
    const uint32_t bitLength = 0x5C0300u; // u8 table: the number of bits in an 8-bit value
    uint32_t shift;
    if (units & 0xFFFF0000u)
        shift = (units >> 16) & 0xFF00 ? (g.ld8(bitLength + (units >> 24)) + 24) & 0xFF : (g.ld8(bitLength + (units >> 16)) + 16) & 0xFF;
    else
        shift = units & 0xFF00 ? (g.ld8(bitLength + (units >> 8)) + 8) & 0xFF : g.ld8(bitLength + units);
    const uint32_t bytes = units >> 3;
    uint32_t bitmap = buffer, owned = 0;
    if (bitmap == 0)
    {
        bitmap = jal(rdram, ctx, runtime, 0x2DC1D8u, {bytes, 0x30000u});
        owned = 2;
        if (bitmap == 0)
        {
            jal(rdram, ctx, runtime, 0x2E07A8u, {0x70F0D0u, pool});
            ret(ctx, 0);
            return;
        }
    }
    g.st8(pool + 8, static_cast<uint8_t>(shift));
    g.st32(pool + 0, bitmap);
    jal(rdram, ctx, runtime, 0x3124F4u, {bitmap, 0, bytes});
    g.st32(pool + 4, bytes);
    g.st8(pool + 9, static_cast<uint8_t>(owned));
    g.st32(pool + 0x14, unit);
    g.st8(pool + 9, static_cast<uint8_t>(g.ld8(pool + 9) | g.ld32(frame.at(4))));
    g.st32(pool + 0xC, g.ld32(frame.at(0)));
    g.st32(pool + 0x10, total);
    ret(ctx, pool);
}
