// 0x21B4B8 ReleaseSlot21B798(obj, offset): when the word at obj+offset is set, 0x21B798(it); the word is cleared.
// Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21B4B8, ReleaseSlot21B798, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t slot = obj + arg(ctx, 1);
    const uint32_t entry = ld32(rdram, slot);
    setReg(ctx, 4, entry);
    if (entry != 0)
        call(rdram, ctx, runtime, 0x21B798u);
    st32(rdram, slot, 0);
    ret(ctx, obj);
}
