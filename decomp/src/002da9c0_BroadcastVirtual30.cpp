// 0x2DA9C0 BroadcastVirtual30 (obj, childrenOnly): calls the vtable slot +0x30 (when set) on obj itself (unless childrenOnly) and then on
// each child of the ring at obj + 0xC (the child object sits 0x14 before its link); returns obj, or 0 once any call gave 0
// (an unset slot re-checks the last result instead, which on obj itself is the caller's v1)
#include "decomp_d.h"

PS2X_DECOMP(0x2DA9C0, BroadcastVirtual30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t head = static_cast<uint32_t>(obj64) + 0xC;
    uint64_t result = obj64;
    uint64_t last = reg64(ctx, 3); // v1: the last call's result
    if (reg64(ctx, 5) == 0)
    {
        const uint32_t fn = g.ld32(g.ld32(static_cast<uint32_t>(obj64)) + 0x30);
        if (fn != 0)
        {
            setReg64(ctx, 4, obj64);
            jal(rdram, ctx, runtime, fn);
            last = reg64(ctx, 2);
        }
        if (last == 0)
            result = 0;
    }
    for (uint32_t link = g.ld32(head); link != head;)
    {
        const uint32_t child = link - 0x14;
        const uint32_t fn = g.ld32(g.ld32(child) + 0x30);
        link = g.ld32(link);
        if (fn != 0)
        {
            jal(rdram, ctx, runtime, fn, {child});
            last = reg64(ctx, 2);
        }
        if (last == 0)
            result = 0;
    }
    setReg64(ctx, 3, last);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
