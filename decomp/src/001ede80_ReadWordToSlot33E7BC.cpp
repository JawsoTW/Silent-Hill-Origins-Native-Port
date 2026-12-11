// 0x1EDE80 ReadWordToSlot33E7BC(stream, ?, obj): 0x249EF8(stream, obj + (offset at 0x33E7BC), 4) (reads 4 bytes); if
// that returned 0 returns 0; else if the word at 0x33E7C8 is 0 it becomes the word at obj+0x48, and returns stream
// (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EDE80, ReadWordToSlot33E7BC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t obj = arg(ctx, 2);
    setReg(ctx, 5, obj + g.ld32(0x33E7BCu));
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249EF8u);
    setReg(ctx, 3, 0x340000u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(0x33E7C8u) == 0)
        g.st32(0x33E7C8u, g.ld32(obj + 0x48u));
    setReg64(ctx, 2, stream);
    retVoid(ctx);
}
