// 0x17DE08 StopSoundOnMessage_17DE08(obj, msg): DoNothing_13C2F0 (0x13C2F0)(obj); when msg->+0 is obj->+0x44,
// stops the sound handle at the word 0x6BF950 with func_1FF460 (0x1FF460)(&{handle, obj->+0x40 + 0x10}) (not for
// the "none" handle at 0x701A70 or when handle->+0 is 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17DE08, StopSoundOnMessage_17DE08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(obj + 0x44);
    setReg(ctx, 2, id);
    if (g.ld32(msg) == id)
    {
        const uint32_t value = g.ld32(obj + 0x40) + 0x10;
        const uint32_t handle = g.ld32(0x6BF950u);
        const uint32_t none = g.ld32(0x701A70u);
        setReg(ctx, 2, none);
        if (handle != none)
        {
            setReg(ctx, 2, g.ld32(handle));
            if (g.ld32(handle) != 0)
            {
                g.st32(frame.at(0), handle);
                g.st32(frame.at(4), value);
                call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
            }
        }
    }
    retVoid(ctx);
}
