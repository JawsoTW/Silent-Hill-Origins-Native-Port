// rwa 0x11D64 int SampleVoicesSilent(Obj *o): with interrupts off, ORs together the envelope level
// (sceSdGetParam(voice | 0x500)) of each of the object's voices. Returns 1 when all of them are 0.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x11D64, SampleVoicesSilent)
{
    const uint32_t s = arg(c, 0) + 0x40;
    const uint32_t f = frame(c, 0x28);
    uint32_t env = 0;
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x24);
    for (uint32_t i = 0; i < ld32(c, s + 0x8C); i++)
    {
        const uint32_t voice = ld32(c, ld32(c, s + 0x44) + (i << 4) + 0xC);
        env = (env | call(c, mod(c, stub::sceSdGetParam), (voice | 0x500) & 0xFFFF)) & 0xFFFF;
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x24));
    ret(c, env == 0 ? 1 : 0);
}
