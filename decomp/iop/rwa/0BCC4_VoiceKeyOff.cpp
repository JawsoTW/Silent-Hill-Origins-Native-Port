// rwa 0xBCC4 VoiceKeyOff(Voice *v): adds the voice to its device's key-off mask for its core (sent by SpuUpdate).
// Leaf; v0 untouched.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xBCC4, VoiceKeyOff)
{
    const uint32_t v = arg(c, 0);
    const int32_t sdv = static_cast<int32_t>(ld32(c, v + voice::sdVoice));
    const uint32_t mask = ld32(c, v + voice::device) + spu::keyOff + (sdv & 1) * 4;
    st32(c, mask, ld32(c, mask) | 1u << (sdv >> 1));
}
