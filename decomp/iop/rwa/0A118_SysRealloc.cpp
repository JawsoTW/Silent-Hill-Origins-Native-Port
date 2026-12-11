// rwa 0xA118 void *SysRealloc(void *old, uint32_t size): no old block: a plain allocation. Otherwise a new block of
// size bytes gets size bytes copied from the old one (not the old size), and the old one is freed. Quirk kept: size
// 0 frees the old block first and then still allocates 0 bytes, copies and frees the old block a second time when
// that allocation succeeds.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xA118, SysRealloc)
{
    const uint32_t old = arg(c, 0), size = arg(c, 1);
    const uint32_t f = frame(c, 0x30);
    if (old == 0)
    {
        call(c, mod(c, stub::CpuSuspendIntr), f + 0x2C);
        const uint32_t p = call(c, mod(c, stub::AllocSysMemory), 0, size, 0);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x2C));
        ret(c, p);
        return;
    }
    if (size == 0)
    {
        call(c, mod(c, stub::CpuSuspendIntr), f + 0x28);
        call(c, mod(c, stub::FreeSysMemory), old);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x28));
    }
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x24);
    const uint32_t p = call(c, mod(c, stub::AllocSysMemory), 0, size, 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x24));
    if (p != 0)
    {
        call(c, mod(c, stub::memcpy), p, old, size);
        call(c, mod(c, stub::CpuSuspendIntr), f + 0x20);
        call(c, mod(c, stub::FreeSysMemory), old);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x20));
    }
    ret(c, p);
}
