// 0x25D178 SyncAndNotify25D178(obj): calls the function at +0x18 of obj's plugin data (offset at gp-0x7A08). If
// that returns 0, returns 0. Otherwise, when the plugin's +0xC object is set, calls 0x25DB28(that, obj) and then the
// device's standard function 22 (0x731068, read before the first call) with (0, 0, that +0xC == 1). Returns obj.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25D178, SyncAndNotify25D178, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t data = static_cast<uint32_t>(obj) + g.ld32(reg(ctx, 28) - 0x7A08u);
    const uint32_t fn = g.ld32(data + 0x18);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t other = g.ld32(data + 0xC);
    setReg(ctx, 2, 0x730000);
    if (other != 0)
    {
        const uint32_t notify = g.ld32(rw_engine::stdFunc(22));
        call(rdram, ctx, runtime, 0x25DB28u, {other, static_cast<uint32_t>(obj)});
        call(rdram, ctx, runtime, notify, {0, 0, g.ld32(other + 0xC) == 1 ? 1u : 0u});
    }
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
