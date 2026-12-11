// 0x22A958 FindInRegistry22A958(key): searches the registry in the engine-globals block at the offset in 0x6B3EA0.
// If its +0x10 shortcut is set, returns 0x22AFD8(shortcut, key). Otherwise walks the circular list headed at the
// block (links 0x10 bytes into each entry) and returns the first non-zero 0x22AFD8(entry, key), else 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x22A958, FindInRegistry22A958, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t key = arg(ctx, 0);
    const uint32_t head = g.ld32(0x6B3EA0u) + rw_engine::kGlobals;
    const uint32_t shortcut = g.ld32(head + 0x10);
    if (shortcut != 0)
    {
        call(rdram, ctx, runtime, 0x22AFD8u, {shortcut, key});
        ctx->pc = reg(ctx, 31);
        return;
    }
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
    {
        call(rdram, ctx, runtime, 0x22AFD8u, {link - 0x10, key});
        if (reg64(ctx, 2) != 0)
        {
            ctx->pc = reg(ctx, 31);
            return;
        }
    }
    ret(ctx, 0);
}
