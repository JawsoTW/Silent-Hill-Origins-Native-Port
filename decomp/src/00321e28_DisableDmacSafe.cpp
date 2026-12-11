// 0x321E28 DisableDmacSafe (channel): DisableDmac (0x321090, syscall 0x17) with interrupts off (0x326E90 / 0x326EE0 when they were on); returns its result
#include "decomp_d.h"

PS2X_DECOMP(0x321E28, DisableDmacSafe, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t channel = reg64(ctx, 4); // kept whole in s1
    const Frame frame(ctx, 0x30);
    const bool wasOn = (ctx->cop0_status & 0x10000u) != 0;
    if (wasOn)
        jal(rdram, ctx, runtime, 0x326E90u);
    setReg64(ctx, 4, channel);
    jal(rdram, ctx, runtime, 0x321090u);
    const uint64_t result = reg64(ctx, 2);
    // sync
    if (wasOn)
        jal(rdram, ctx, runtime, 0x326EE0u);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
