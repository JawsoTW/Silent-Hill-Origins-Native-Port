// 0x2ED948 LookupWithOverride (key): under the lock (0x326E90 / 0x326EE0, each called with the registers as they are),
// returns hook(key) if the hook at 0x686280 is set, else the value 0x2EE028(0x70E890, key, &out) leaves in a stack word
#include "decomp_d.h"

PS2X_DECOMP(0x2ED948, LookupWithOverride, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kLock = 0x326E90u, kUnlock = 0x326EE0u, kTable = 0x70E890u;
    const uint32_t key = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    jal(rdram, ctx, runtime, kLock);
    const uint32_t hook = g.ld32(0x686280u);
    if (hook == 0)
    {
        jal(rdram, ctx, runtime, 0x2EE028u, {kTable, key, frame.at(0)});
        jal(rdram, ctx, runtime, kUnlock);
        ret(ctx, g.ld32(frame.at(0)));
        return;
    }
    const uint32_t result = jal(rdram, ctx, runtime, hook, {key});
    jal(rdram, ctx, runtime, kUnlock);
    ret(ctx, result);
}
