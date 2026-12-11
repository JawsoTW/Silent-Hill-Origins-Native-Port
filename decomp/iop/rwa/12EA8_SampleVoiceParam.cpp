// rwa 0x12EA8 SampleVoiceParam(Object *o, const VoiceParam *v): sets one level of a voice. v = { voice index i,
// kind (0 left dry, 1 right dry, 2 left wet, 3 right wet), level (0x1000000 = full) }; levels are kept in o[0x7C]
// (4 words per voice). For the voice's side (kind & 1) the dry level, or the wet one when there is no dry, gives
// the SPU2 volume (level >> 10, less one when not 0), kept in the volume table p[0x40] (two halfwords per voice).
// With interrupts off the voice's dry / wet mix switches for that side (VMIXL 0x1800 / VMIXEL 0x1900, or VMIXR
// 0x1A00 / VMIXER 0x1B00) are set by which levels are not 0, and unless paused (request 3) the volume is set at
// once (VOLL / VOLR). v0 is CpuResumeIntr's.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SpuSwitchSetBit = 0x11E94;

IOP_DECOMP(rwa, 0x12EA8, SampleVoiceParam)
{
    const uint32_t o = arg(c, 0), v = arg(c, 1), p = o + 0x40;
    const uint32_t f = frame(c, 0x30);
    const uint32_t kind = ld32(c, v + 4), i = ld32(c, v + 0);
    st32(c, ld32(c, o + 0x7C) + ((i * 4 + kind) << 2), ld32(c, v + 8));
    const uint32_t side = ld32(c, o + 0x7C) + ((i * 4 + (kind & 1)) << 2);
    const uint32_t dry = ld32(c, side), wet = ld32(c, side + 8);
    const uint32_t dryOn = dry != 0 ? 1 : 0, wetOn = wet != 0 ? 1 : 0;
    uint32_t volume = (dry != 0 ? dry : wet) >> 10;
    if (volume != 0)
        volume--;
    st16(c, ld32(c, p + 0x40) + ((ld32(c, v + 0) * 2 + (ld32(c, v + 4) & 1)) << 1), volume);
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x2C);
    auto entry = [&]() { return ld32(c, p + 0x44) + (ld32(c, v + 0) << 4); };
    if (ld32(c, v + 4) & 1)
    {
        call(c, mod(c, SpuSwitchSetBit), ld32(c, entry() + 4) | 0x1A00, dryOn, ld32(c, entry() + 8));
        call(c, mod(c, SpuSwitchSetBit), ld32(c, entry() + 4) | 0x1B00, wetOn, ld32(c, entry() + 8));
        if (ld32(c, p + 0x20) != 3)
            call(c, mod(c, stub::sceSdSetParam), (ld32(c, entry() + 0xC) | 0x100) & 0xFFFF, volume & 0xFFFF);
    }
    else
    {
        call(c, mod(c, SpuSwitchSetBit), ld32(c, entry() + 4) | 0x1800, dryOn, ld32(c, entry() + 8));
        call(c, mod(c, SpuSwitchSetBit), ld32(c, entry() + 4) | 0x1900, wetOn, ld32(c, entry() + 8));
        if (ld32(c, p + 0x20) != 3)
            call(c, mod(c, stub::sceSdSetParam), ld16(c, entry() + 0xC), volume & 0xFFFF);
    }
    ret(c, call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x2C)));
}
