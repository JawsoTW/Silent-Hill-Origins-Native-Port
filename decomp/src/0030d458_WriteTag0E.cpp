// 0x30D458 WriteTag0E (unused, out): writes the 4-byte tag 0xE (from the bottom of a 0x30-byte stack frame) with
// 0x249E08(out->file, &tag, 4) when out->file (+0) is set (0 when that fails), then out->size (+4) += 4 when out != 0;
// returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x30D458, WriteTag0E, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t out = arg(ctx, 1);
    const uint64_t out64 = reg64(ctx, 5);
    const uint32_t file = g.ld32(out);
    g.st32(frame.at(0), 0xE);
    if (file != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {file, frame.at(0), 4u});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    if (out64 != 0)
        g.st32(out + 4, g.ld32(out + 4) + 4);
    ret(ctx, 1);
}
