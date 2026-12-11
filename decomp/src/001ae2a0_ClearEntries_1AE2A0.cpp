// 0x1AE2A0 ClearEntries_1AE2A0(obj): for each of the obj+0xBC 0x1C-byte entries at obj+0x4C: clears +0, frees +4
// (0x2022E0), clears +4 and +8; then the count is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AE2A0, ClearEntries_1AE2A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t e = obj + 0x4Cu;
    const uint32_t count = g.ld32(obj + 0xBCu);
    setReg(ctx, 2, static_cast<int32_t>(count) <= 0 ? count : 0u); // what the loop test leaves in v0
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0xBCu)); ++i, e += 0x1Cu)
    {
        g.st32(e, 0);
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(e + 4u)});
        g.st32(e + 4u, 0);
        g.st32(e + 8u, 0);
        setReg(ctx, 2, 0);
    }
    g.st32(obj + 0xBCu, 0);
    retVoid(ctx);
}
