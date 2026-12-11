// 0x146C98 StartSlotOnOwnerReturnFirst_146C98(slot, member): StartSlotMode4_1DCF10 (0x1DCF10)(slot,
// member + 0x44, or 0 when member is 0); returns slot
#include "ps2x_decomp.h"

PS2X_DECOMP(0x146C98, StartSlotOnOwnerReturnFirst_146C98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t slot = reg64(ctx, 4), member = reg64(ctx, 5);
    setReg(ctx, 5, member != 0 ? static_cast<uint32_t>(member) + 0x44u : 0u);
    call(rdram, ctx, runtime, 0x1DCF10u);
    setReg64(ctx, 2, slot);
    retVoid(ctx);
}
