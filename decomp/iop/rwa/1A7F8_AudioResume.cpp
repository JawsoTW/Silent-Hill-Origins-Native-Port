// rwa 0x1A7F8 AudioResume(): the other half of AudioSuspend: the DMA channels go back (ChannelsUnflush) and the
// SPU2 interrupt is taken again (Spu2IrqHook). v0 is left as Spu2IrqHook's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ChannelsUnflush = 0xD334, Spu2IrqHook = 0xED64;

IOP_DECOMP(rwa, 0x1A7F8, AudioResume)
{
    frame(c, 0x18);
    call(c, mod(c, ChannelsUnflush));
    call(c, mod(c, Spu2IrqHook));
}
