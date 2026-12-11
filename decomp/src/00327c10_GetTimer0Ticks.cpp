// 0x327C10 GetTimer0Ticks (): the 64-bit tick count of timer 0: (wraps (0x688590, one more when T0_MODE's overflow flag is set and
// the count is read again) << 16 | T0_COUNT) shifted by 0, 4, 8 or 16 for the clock select (T0_MODE & 3)
#include "decomp_d.h"

PS2X_DECOMP(0x327C10, GetTimer0Ticks, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint64_t count = static_cast<uint32_t>(g.ld32(0x10001000u)); // T0_COUNT (lwu)
    const uint32_t mode = g.ld32(0x10001010u);                     // T0_MODE
    uint64_t wraps = g.ld64(0x688590u);
    if ((mode & 0x800u) != 0) // OVFF: it wrapped while being read
    {
        count = static_cast<uint32_t>(g.ld32(0x10001000u));
        ++wraps;
    }
    const uint32_t clock = mode & 3;
    const uint32_t shift = clock == 0 ? 0 : 2u << clock;
    const uint64_t ticks = (count | (wraps << 16)) << shift;
    setReg64(ctx, 2, ticks);
    retVoid(ctx);
}
