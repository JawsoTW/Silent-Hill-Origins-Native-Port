// 0x313338 FileNo313338 (fp): newlib-style: fp->+0x54 (its reent) = _impure_ptr (0x686CCC) when 0; if that reent's +0x38 is 0,
// 0x3133F8(reent) (its init); returns fp->+0xE (16-bit, signed: the file number)
#include "decomp_d.h"

PS2X_DECOMP(0x313338, FileNo313338, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0);
    if (g.ld32(fp + 0x54) == 0)
        g.st32(fp + 0x54, g.ld32(0x686CCCu));
    const uint32_t reent = g.ld32(fp + 0x54);
    if (g.ld32(reent + 0x38) == 0)
        jal(rdram, ctx, runtime, 0x3133F8u, {reent});
    ret(ctx, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(fp + 0xE)))));
}
