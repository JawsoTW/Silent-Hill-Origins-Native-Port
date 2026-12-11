// rwa 0xA0DC SysFree(void *p): FreeSysMemory(p) with interrupts off. v0 is CpuResumeIntr's.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xA0DC, SysFree)
{
    const uint32_t p = arg(c, 0);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::FreeSysMemory), p);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
