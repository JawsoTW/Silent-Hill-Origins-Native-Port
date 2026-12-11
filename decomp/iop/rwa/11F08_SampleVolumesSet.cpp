// rwa 0x11F08 void SampleVolumesSet(Obj *o, const uint16_t *vols): with interrupts off, sets each of the object's
// voices' left and right volume (sceSdSetParam(voice) and (voice | 0x100)) from vols, two halfwords per voice. Then
// clears s+0x110 (s = o + 0x40).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x11F08, SampleVolumesSet)
{
    const uint32_t s = arg(c, 0) + 0x40;
    uint32_t vols = arg(c, 1);
    const uint32_t f = frame(c, 0x30);
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x2C);
    for (uint32_t i = 0; i < ld32(c, s + 0x8C); i++)
    {
        call(c, mod(c, stub::sceSdSetParam), ld16(c, ld32(c, s + 0x44) + (i << 4) + 0xC), ld16(c, vols));
        vols += 2;
        const uint32_t voice = ld32(c, ld32(c, s + 0x44) + (i << 4) + 0xC);
        call(c, mod(c, stub::sceSdSetParam), (voice | 0x100) & 0xFFFF, ld16(c, vols));
        vols += 2;
    }
    const uint32_t r = call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x2C));
    st32(c, s + 0x110, 0);
    ret(c, r);
}
