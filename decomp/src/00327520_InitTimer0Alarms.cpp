// 0x327520 InitTimer0Alarms (mode): unless already done (0x688598 not negative: 0x80008001): clears the tick count (0x688590) and
// +0x10, zeroes the 128 alarm slots of 64 bytes at 0x72D740 (memset 0x3124F4) and links them in a free list (+0x14 the
// head, each slot's first word the next, the last 0); 0x3280D0; adds the timer-0 interrupt handler 0x327968 (0x321010,
// cause 0xB; a negative answer: 0x80009021), keeps its id at +8, then with interrupts off: T0_MODE gets mode's bits
// added and 0x300 set (when it was not counting: T0_COUNT = 0 (0x3274F0), T0_COMP = 0xFFFF (0x327510) and 0xC80 too)
// (0x327500), EnableIntc(0xB) (0x321DC0); returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x327520, InitTimer0Alarms, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t mode = reg64(ctx, 4);
    const Frame frame(ctx, 0x60);
    const uint32_t state = 0x688590u, slots = 0x72D740u;
    if (static_cast<int32_t>(g.ld32(state + 8)) >= 0)
    {
        ret(ctx, 0x80008001u);
        return;
    }
    g.st64(state, 0);
    g.st32(state + 0x10, 0);
    jal(rdram, ctx, runtime, 0x3124F4u, {slots, 0, 0x2000});
    g.st32(state + 0x14, slots);
    for (int32_t i = 0x7F; i >= 0; --i)
        g.st32(slots + i * 0x40, slots + (i + 1) * 0x40);
    g.st32(slots + 0x1FC0, 0);
    jal(rdram, ctx, runtime, 0x3280D0u);
    jal(rdram, ctx, runtime, 0x321010u, {0xB, 0x327968u, 0, 0});
    const uint64_t handler = reg64(ctx, 2);
    // PS2RECOMP-QUIRK: bgezl on the handler id tests only its low 32 bits here; the real EE tests the whole 64-bit register
    if (static_cast<int32_t>(handler) < 0)
    {
        ret(ctx, 0x80009021u);
        return;
    }
    g.st32(state + 8, static_cast<uint32_t>(handler));
    jal(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasOn = reg64(ctx, 2);
    uint64_t t0Mode = ((sext(g.ld32(0x10001010u)) & ~3ull) | mode) | 0x300u;
    if ((t0Mode & 0x80u) == 0)
    {
        t0Mode |= 0xC80u;
        jal(rdram, ctx, runtime, 0x3274F0u, {0});
        jal(rdram, ctx, runtime, 0x327510u, {0xFFFF});
    }
    setReg64(ctx, 4, t0Mode);
    jal(rdram, ctx, runtime, 0x327500u);
    jal(rdram, ctx, runtime, 0x321DC0u, {0xB});
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, 0);
}
