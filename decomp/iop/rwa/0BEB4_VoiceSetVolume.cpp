// rwa 0xBEB4 VoiceSetVolume(Voice *v): sends the voice's left and right volume (halved, inverted when the slot
// says so, with flags 4/2 noting that) and notes them as sent (flags 8/0x10 cleared).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xBEB4, VoiceSetVolume)
{
    const uint32_t v = arg(c, 0);
    frame(c, 0x18);
    const uint32_t flags = v + voice::flags;
    uint32_t left = ld32(c, v + voice::volumeL);
    if ((ld32(c, ld32(c, v + voice::slot) + voice::sFlags) & 4) != 0)
    {
        left = 0u - left;
        st32(c, flags, ld32(c, flags) | 4);
    }
    else
        st32(c, flags, ld32(c, flags) & ~4u);
    call(c, mod(c, stub::sceSdSetParam), ld16(c, v + voice::sdVoice),
         static_cast<uint32_t>(static_cast<int32_t>(left) >> 1) & 0x7FFF);
    st32(c, v + voice::volumeLSent, ld32(c, v + voice::volumeL));
    st32(c, flags, ld32(c, flags) & ~8u);
    uint32_t right = ld32(c, v + voice::volumeR);
    if ((ld32(c, ld32(c, v + voice::slot) + voice::sFlags) & 2) != 0)
    {
        right = 0u - right;
        st32(c, flags, ld32(c, flags) | 2);
    }
    else
        st32(c, flags, ld32(c, flags) & ~2u);
    call(c, mod(c, stub::sceSdSetParam), (ld32(c, v + voice::sdVoice) | 0x100) & 0xFFFF,
         static_cast<uint32_t>(static_cast<int32_t>(right) >> 1) & 0x7FFF);
    st32(c, v + voice::volumeRSent, ld32(c, v + voice::volumeR));
    st32(c, flags, ld32(c, flags) & ~0x10u);
}
