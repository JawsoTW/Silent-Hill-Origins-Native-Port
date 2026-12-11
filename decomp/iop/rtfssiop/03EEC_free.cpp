// rtfssiop 0x3EEC free(block): FreeSysMemory(block) with interrupts held off around it. Returns
// CpuResumeIntr's result.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x3EEC, free)
{
    const uint32_t block = arg(c, 0);
    const uint32_t oldState = frame(c, 0x20) + 0x1C; // int oldState
    call(c, mod(c, stub::CpuSuspendIntr), oldState);
    call(c, mod(c, stub::FreeSysMemory), block);
    ret(c, call(c, mod(c, stub::CpuResumeIntr), ld32(c, oldState)));
}
