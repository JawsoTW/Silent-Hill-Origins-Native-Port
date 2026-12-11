// 0x11F4E8 GetPart40Of(owner, part): GetPart40Matrix10 (0x13C3F8)(part ? part : 0x40, owner (the whole
// register), a2 and a3 as they came) (part - 0x40 + 0x40, as the game works it out); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11F4E8, GetPart40Of, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t ownerWhole = reg64(ctx, 4), partWhole = reg64(ctx, 5);
    const uint32_t base = partWhole == 0 ? 0u : arg(ctx, 1) - 0x40u;
    setReg(ctx, 4, base + 0x40u);
    setReg64(ctx, 5, ownerWhole);
    call(rdram, ctx, runtime, 0x13C3F8u);
    retVoid(ctx);
}
