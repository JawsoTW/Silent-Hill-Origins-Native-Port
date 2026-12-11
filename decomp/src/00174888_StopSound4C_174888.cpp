// 0x174888 StopSound4C_174888(obj): when the half-word at obj + 0x52 is set, stops the sound handle at
// obj + 0x4C
#include "ps2x_decomp.h"

PS2X_DECOMP(0x174888, StopSound4C_174888, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t on = static_cast<uint32_t>(static_cast<int16_t>(g.ld16(obj + 0x52)));
    setReg(ctx, 2, on);
    if (on != 0)
    {
        const uint32_t handle = g.ld32(obj + 0x4C);
        setReg(ctx, 2, g.ld32(0x701A70u));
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
    }
    retVoid(ctx);
}
