// rwa 0x1A7D0 AudioSuspend(): gives the SPU2 interrupt back (Spu2IrqRestore) and parks the DMA channels
// (ChannelsFlush). v0 is left as ChannelsFlush's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t Spu2IrqRestore = 0xECA8, ChannelsFlush = 0xD2A8;

IOP_DECOMP(rwa, 0x1A7D0, AudioSuspend)
{
    frame(c, 0x18);
    call(c, mod(c, Spu2IrqRestore));
    call(c, mod(c, ChannelsFlush));
}
