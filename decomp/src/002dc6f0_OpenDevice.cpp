// 0x2DC6F0 OpenDevice (...): 1 when the open flag at gp-0x7438 is set; else h = 0x225C98(the device at gp-0x7448, 0, 0x400) (0 when
// that fails), then with {h} in a 0x20-byte stack frame: 0x225B80(&it), 0x225A70(); returns 1 when both work, else
// closes again (0x225B20 when only the second failed, then 0x225C50) and returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x2DC6F0, OpenDevice, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    if (g.ld32(gp - 0x7438) != 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t h = jal(rdram, ctx, runtime, 0x225C98u, {g.ld32(gp - 0x7448), 0u, 0x400u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x20);
    g.st32(frame.at(0), h);
    jal(rdram, ctx, runtime, 0x225B80u, {frame.at(0)});
    if (reg64(ctx, 2) != 0)
    {
        jal(rdram, ctx, runtime, 0x225A70u);
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, 1);
            return;
        }
        jal(rdram, ctx, runtime, 0x225B20u);
    }
    jal(rdram, ctx, runtime, 0x225C50u);
    ret(ctx, 0);
}
