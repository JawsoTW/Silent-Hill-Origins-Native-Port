// rwa 0xB4F4 SpuSetOutputMode(SpuDevice *d, uint32_t mode): notes it as sent and sets core attribute 0xA to
// (mode == 5), with interrupts off.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xB4F4, SpuSetOutputMode)
{
    const uint32_t d = arg(c, 0), mode = arg(c, 1);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    st32(c, d + spu::outputModeSent, mode);
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::sceSdSetCoreAttr), 0xA, mode == 5 ? 1 : 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
