// rwa 0xA204 void *SysCalloc(uint32_t count, uint32_t size): count*size bytes from AllocSysMemory (interrupts
// off), zeroed. Returns it, or 0.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xA204, SysCalloc)
{
    const uint32_t count = arg(c, 0), size = arg(c, 1);
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const uint32_t bytes = count * size;
    const uint32_t p = call(c, mod(c, stub::AllocSysMemory), 0, bytes, 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    if (p != 0)
        call(c, mod(c, stub::memset), p, 0, bytes);
    ret(c, p);
}
