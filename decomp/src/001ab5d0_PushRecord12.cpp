// 0x1AB5D0 PushRecord12(queue, rec): appends the 12-byte record rec to queue (8 slots of 16 bytes, count at +0x80).
// When full, +0x90 = queue and the oldest record is dropped (the others move down one slot). Returns the new count.
// The original copies through a 16-byte frame on the guest stack (when full, slot 7 briefly gets what that frame
// held); this does the same there.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AB5D0, PushRecord12, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t q = arg(ctx, 0), rec = arg(ctx, 1);
    const Frame f(ctx, 0x10);
    const uint32_t sp = f.base;
    auto copy12 = [&](uint32_t to, uint32_t from) // 12 bytes read, then written
    {
        uint8_t b[12];
        for (uint32_t i = 0; i < 12; ++i)
            b[i] = g.ld8(from + i);
        for (uint32_t i = 0; i < 12; ++i)
            g.st8(to + i, b[i]);
    };
    if (g.ld32(q + 0x80) == 8)
    {
        g.st32(q + 0x90, q);
        for (uint32_t p = q + 0x10; p != q + 0x80; p += 0x10)
            copy12(p - 0x10, p);
        copy12(q + 0x70, sp);
        g.st32(q + 0x80, g.ld32(q + 0x80) - 1);
    }
    const uint32_t n = g.ld32(q + 0x80);
    copy12(sp, rec);
    g.st32(q + 0x80, n + 1);
    copy12(q + n * 16, sp);
    ret(ctx, n + 1);
}
