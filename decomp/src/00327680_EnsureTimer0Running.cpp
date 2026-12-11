// 0x327680 EnsureTimer0Running (): with interrupts off: when timer 0 counts (T0_MODE bit 7) returns 1; else 0x327500 (the mode with
// bits 10-11 clear and 7 set), 0x327718(0x327C10()) and returns 0; interrupts back on when they were
#include "decomp_d.h"

PS2X_DECOMP(0x327680, EnsureTimer0Running, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    jal(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasOn = reg64(ctx, 2);
    const uint32_t mode = g.ld32(0x10001010u);
    if ((mode & 0x80u) != 0)
    {
        if (wasOn != 0)
            jal(rdram, ctx, runtime, 0x326EE0u);
        ret(ctx, 1);
        return;
    }
    setReg64(ctx, 4, (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(mode))) & 0xFFFFFFFFFFFFF3FFull) | 0x80u);
    jal(rdram, ctx, runtime, 0x327500u);
    jal(rdram, ctx, runtime, 0x327C10u);
    setReg64(ctx, 4, reg64(ctx, 2));
    jal(rdram, ctx, runtime, 0x327718u);
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, 0);
}
