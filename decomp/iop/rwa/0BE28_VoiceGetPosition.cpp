// rwa 0xBE28 int VoiceGetPosition(Voice *v): how far the voice has played in samples: the slot's size for a slot
// still starting (state 2), else (current address - start, at least 0) * 28 / 16.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xBE28, VoiceGetPosition)
{
    const uint32_t v = arg(c, 0);
    frame(c, 0x18);
    const uint32_t slot = ld32(c, v + voice::slot);
    if (ld32(c, slot + voice::sState) == 2)
    {
        ret(c, ld32(c, slot + voice::sSize));
        return;
    }
    const uint32_t now = call(c, mod(c, stub::sceSdGetAddr), (ld32(c, v + voice::sdVoice) | 0x2240) & 0xFFFF);
    int32_t played = static_cast<int32_t>(now - ld32(c, slot + voice::sStart));
    if (played < 0)
        played = 0;
    ret(c, static_cast<uint32_t>(static_cast<int32_t>(static_cast<uint32_t>(played) * 28) / 16));
}
