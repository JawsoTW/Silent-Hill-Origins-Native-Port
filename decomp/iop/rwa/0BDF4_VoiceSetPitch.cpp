// rwa 0xBDF4 VoiceSetPitch(Voice *v): sets the voice's pitch to its slot's sample rate * 4096 / 48000 (a tail jump
// to sceSdSetParam; a2/a3 pass through).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xBDF4, VoiceSetPitch)
{
    const uint32_t v = arg(c, 0);
    const int32_t rate = static_cast<int32_t>(ld32(c, ld32(c, v + voice::slot) + voice::sRate) << 12);
    const uint32_t pitch = static_cast<uint32_t>(rate / 48000);
    c.v0 = pitch;
    call(c, mod(c, stub::sceSdSetParam), (ld32(c, v + voice::sdVoice) | 0x200) & 0xFFFF, pitch & 0xFFFF, c.a[2],
         c.a[3]);
}
