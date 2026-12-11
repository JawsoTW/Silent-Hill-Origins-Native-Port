// rtfssiop 0x3EA4 malloc(size): AllocSysMemory(0 = first fit, size, 0) with interrupts held off around it.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x3EA4, malloc)
{
    const uint32_t size = arg(c, 0);
    const uint32_t oldState = frame(c, 0x20) + 0x1C; // int oldState
    call(c, mod(c, stub::CpuSuspendIntr), oldState);
    const uint32_t block = call(c, mod(c, stub::AllocSysMemory), 0, size, 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, oldState));
    ret(c, block);
}
