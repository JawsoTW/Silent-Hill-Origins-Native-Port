// rwa 0xB45C SpuSetEffectVolume(SpuDevice *d, int16_t left, int16_t right): notes it as sent and sets the effect
// return volume of each core in use.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xB45C, SpuSetEffectVolume)
{
    const uint32_t d = arg(c, 0), left = arg(c, 1), right = arg(c, 2);
    frame(c, 0x28);
    st16(c, d + spu::effectVolumeSent, left);
    st16(c, d + spu::effectVolumeSent + 2, right);
    for (uint32_t core = 0; core < 2; ++core)
        if ((ld32(c, d + spu::cores) & (1u << core)) != 0)
        {
            call(c, mod(c, stub::sceSdSetParam), (core | 0xB80) & 0xFFFF, left & 0xFFFF);
            call(c, mod(c, stub::sceSdSetParam), (core | 0xC80) & 0xFFFF, right & 0xFFFF);
        }
}
