// 0x280DD8 SetState2SlotWordC(obj, value): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), sets the word
// at +0xC of the first whose +0x20 is 2 to value (when neither is: the word at address 0xC, as the original), then
// 0x2817C8 SetSlotMode(obj). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x280DD8, SetState2SlotWordC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t slots = g.ld32(obj + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t slot = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 2)
        {
            slot = slots + (i << 6);
            break;
        }
    g.st32(slot + 0xC, value);
    call(rdram, ctx, runtime, 0x2817C8u, {obj, value, slots, 2});
    ret(ctx, obj);
}
