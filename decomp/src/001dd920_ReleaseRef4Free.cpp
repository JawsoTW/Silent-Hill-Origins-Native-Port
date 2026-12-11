// 0x1DD920 ReleaseRef4Free(obj): if the count at obj+4 is >= 2 it is decremented; else 0x276200(word at obj+0xC) if
// that is set, then obj is freed through the function at 0x7310D4. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD920, ReleaseRef4Free, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    const int32_t count = static_cast<int32_t>(g.ld32(o + 4u));
    if (count >= 2)
    {
        g.st32(o + 4u, static_cast<uint32_t>(count - 1));
        ret(ctx, 1);
        return;
    }
    const uint32_t data = g.ld32(o + 0xCu);
    setReg(ctx, 4, data);
    setReg(ctx, 3, 0x730000u);
    if (data != 0)
        call(rdram, ctx, runtime, 0x276200u);
    const uint32_t fn = g.ld32(0x7310D4u);
    setReg(ctx, 3, 0x730000u);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, fn);
    ret(ctx, 1);
}
