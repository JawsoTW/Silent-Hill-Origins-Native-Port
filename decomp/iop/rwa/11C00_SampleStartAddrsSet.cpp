// rwa 0x11C00 void SampleStartAddrsSet(Obj *o): with interrupts off, sets each voice's start address
// (sceSdSetAddr(voice | 0x2040)) to the buffer start (s+0x68) plus played slot (s+0xFC) * slot size (s+0x90),
// stepping s+0x94 per voice. s = o + 0x40.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x11C00, SampleStartAddrsSet)
{
    const uint32_t o = arg(c, 0), s = o + 0x40;
    const uint32_t f = frame(c, 0x28);
    uint32_t addr = ld32(c, o + 0xA8) + ld32(c, o + 0x13C) * ld32(c, o + 0xD0);
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x24);
    for (uint32_t i = 0; i < ld32(c, s + 0x8C); i++)
    {
        const uint32_t voice = ld32(c, ld32(c, s + 0x44) + (i << 4) + 0xC);
        call(c, mod(c, stub::sceSdSetAddr), (voice | 0x2040) & 0xFFFF, addr);
        addr += ld32(c, s + 0x94);
    }
    ret(c, call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x24)));
}
