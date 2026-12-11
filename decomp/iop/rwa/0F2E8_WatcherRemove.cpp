// rwa 0xF2E8 WatcherRemove(Watcher *node): unlinks a watcher from its core's watch list. v0 is CpuResumeIntr's.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xF2E8, WatcherRemove)
{
    const uint32_t node = arg(c, 0);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    st32(c, ld32(c, node + 4), ld32(c, node));
    st32(c, ld32(c, node) + 4, ld32(c, node + 4));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
