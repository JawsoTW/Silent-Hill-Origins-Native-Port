// 0x327C60 GetTimer0TicksSafe (): as 0x327C10 with interrupts off (0x326E90; 0x326EE0 after when they were on)
#include "decomp_d.h"

PS2X_DECOMP(0x327C60, GetTimer0TicksSafe, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    jal(rdram, ctx, runtime, 0x326E90u);
    const bool wasOn = reg64(ctx, 2) != 0;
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
    if (wasOn)
        jal(rdram, ctx, runtime, 0x326EE0u);
    setReg64(ctx, 2, ticks);
    retVoid(ctx);
}
