// 0x137550 StopAfter_137550(...): func_126518 (0x126518)(...), then stops the sound handle at 0x6B4620
#include "ps2x_decomp.h"

PS2X_DECOMP(0x137550, StopAfter_137550, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x126518u);
    const uint32_t handle = g.ld32(0x6B4620u);
    setReg(ctx, 2, 0x6B0000u);
    if (handle != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) != 0)
        {
            const Frame frame(ctx, 0x20);
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    retVoid(ctx);
}
