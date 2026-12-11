// 0x172E08 PlaySlotSound_172E08(obj, i): when slot i of the sound handles at obj + 0x94 is set, plays the
// sound at 0x6B42D8 at obj's position: func_1FF460 (0x1FF460)(&{sound, &{handle, the 12-byte position from
// GetPart40_13C330 (0x13C330)(obj)}}), unless the sound is the "none" handle (the word at 0x701A70) or sound->+0 is 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x172E08, PlaySlotSound_172E08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t base = obj + 0x94;
    const uint32_t slot = base + (arg(ctx, 1) << 2);
    setReg(ctx, 5, arg(ctx, 1) << 2);
    setReg(ctx, 2, base);
    if (g.ld32(slot) == 0)
    {
        retVoid(ctx);
        return;
    }
    const Frame frame(ctx, 0x40);
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u);
    // frame: +0 handle, +4..+0xF the position, +0x10 sound, +0x14 = &frame
    g.st32(frame.at(0), g.ld32(slot));
    for (uint32_t k = 0; k < 12; ++k)
        g.st8(frame.at(4 + k), g.ld8(pos + k));
    const uint32_t sound = g.ld32(0x6B42D8u), none = g.ld32(0x701A70u);
    setReg(ctx, 5, sound);
    setReg(ctx, 4, none);
    g.st32(frame.at(0x10), sound);
    g.st32(frame.at(0x14), frame.at(0));
    if (sound != none)
    {
        setReg(ctx, 2, g.ld32(sound));
        if (g.ld32(sound) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x10)});
    }
    retVoid(ctx);
}
