// rwa 0xA094 void *SysAlloc(uint32_t size): AllocSysMemory(0, size, 0) with interrupts off.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xA094, SysAlloc)
{
    const uint32_t size = arg(c, 0);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const uint32_t p = call(c, mod(c, stub::AllocSysMemory), 0, size, 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    ret(c, p);
}
