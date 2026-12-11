// rwa 0xAE70 SpuSetMasterVolume(SpuDevice *d, uint32_t volume): notes it as sent and sets core 1's master volume
// left and right to volume / 4.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xAE70, SpuSetMasterVolume)
{
    const uint32_t d = arg(c, 0), volume = arg(c, 1);
    frame(c, 0x18);
    st32(c, d + spu::masterVolumeSent, volume);
    const uint32_t v = volume >> 2;
    call(c, mod(c, stub::sceSdSetParam), 0x981, v & 0xFFFF);
    call(c, mod(c, stub::sceSdSetParam), 0xA81, v & 0xFFFF);
}
