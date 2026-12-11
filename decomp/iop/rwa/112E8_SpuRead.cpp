// rwa 0x112E8 SpuRead(uint32_t iop, uint32_t spu, uint32_t bytes, int wait): reads SPU2 memory into IOP memory with
// sceSdVoiceTrans (channel 0, mode 1) and, with wait, waits for it. v0 is whatever the last call left.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x112E8, SpuRead)
{
    const uint32_t iop = arg(c, 0), spu = arg(c, 1), bytes = arg(c, 2), wait = arg(c, 3);
    frame(c, 0x20);
    call(c, mod(c, stub::sceSdVoiceTrans), 0, 1, iop, spu, bytes);
    if (wait != 0)
        call(c, mod(c, stub::sceSdVoiceTransStatus), 0, 1);
}
