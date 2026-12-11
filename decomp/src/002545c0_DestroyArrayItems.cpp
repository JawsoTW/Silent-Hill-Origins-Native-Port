// 0x2545C0 DestroyArrayItems(array): array = {items, count}. Destroys each item with 0x256C20 (count re-read every
// pass), then frees the items block with the engine's free hook (0x7310D4) and clears the pointer. Returns array.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2545C0, DestroyArrayItems, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t array = reg64(ctx, 4);
    const uint32_t a = static_cast<uint32_t>(array);
    if (static_cast<int32_t>(g.ld32(a + 4)) > 0)
    {
        int32_t i = 0;
        do
        {
            const uint32_t at = (static_cast<uint32_t>(i) << 2) + g.ld32(a);
            ++i;
            setReg(ctx, 2, at);
            call(rdram, ctx, runtime, 0x256C20u, {g.ld32(at)});
        } while (i < static_cast<int32_t>(g.ld32(a + 4)));
    }
    const uint32_t items = g.ld32(a);
    setReg(ctx, 3, 0x730000);
    if (items != 0)
    {
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {items});
        g.st32(a, 0);
    }
    setReg64(ctx, 2, array);
    ctx->pc = reg(ctx, 31);
}
