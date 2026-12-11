// 0x1F5F18 KeepSettingsCopy: once (while 0x5BEB14 is 0) and only when the settings block at 0x33EB10 has data (its
// size at +0x14 is not 0): a 3 MB block is taken first (0x202490(0x300000, 2)) so that the copies land below it,
// then a copy of the data (+0x38, size bytes) goes in a new block kept at 0x5BEB10 (0x202490(size, 2), memcpy) and
// a copy of the block's 0x3C-byte head in a new block kept at 0x5BEB14 (0x2023C0(0x3C, 2)); the 3 MB block is given
// back (OperatorDeleteArray). Returns the settings block (0x33EB10).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F5F18, KeepSettingsCopy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kSettings = 0x33EB10u, kDataCopy = 0x5BEB10u, kHeadCopy = 0x5BEB14u;
    const Frame frame(ctx, 0x60);

    if (g.ld32(kHeadCopy) == 0 && g.ld32(kSettings + 0x14u) != 0)
    {
        const uint32_t spacer = call(rdram, ctx, runtime, 0x202490u, {0x300000u, 2u});
        const uint32_t data = call(rdram, ctx, runtime, 0x202490u, {g.ld32(kSettings + 0x14u), 2u});
        g.st32(kDataCopy, data);
        call(rdram, ctx, runtime, 0x1D7F70u, {data, kSettings + 0x38u, g.ld32(kSettings + 0x14u)}); // memcpy
        const uint32_t head = call(rdram, ctx, runtime, 0x2023C0u, {0x3Cu, 2u});
        g.st32(kHeadCopy, head);
        for (uint32_t off = 0; off < 0x38u; off += 8)
            g.stu64(head + off, g.ldu64(kSettings + off));
        g.st32(head + 0x38u, g.ld32(kSettings + 0x38u));
        if (spacer != 0)
            call(rdram, ctx, runtime, 0x202350u, {spacer}); // OperatorDeleteArray
    }
    ret(ctx, kSettings);
}
