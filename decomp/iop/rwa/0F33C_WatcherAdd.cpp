// rwa 0xF33C WatcherAdd(int core, Watcher *n): adds a watcher to the core's watch list (g_irqWatches + core * 16),
// kept in falling order of kind (+8): n goes in before the first watcher whose kind is lower. Quirk kept: with two or
// more watchers the search stops on coming back to the first watcher instead of the list head, so it walks through
// the head too (reading the watch's own +8 word as a kind) and, when nothing is lower, n goes in before the first
// watcher. v0 is CpuResumeIntr's.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_irqWatches = 0x21AB4;

IOP_DECOMP(rwa, 0xF33C, WatcherAdd)
{
    const uint32_t core = arg(c, 0), n = arg(c, 1);
    const uint32_t state = frame(c, 0x28) + 0x24;
    const uint32_t head = mod(c, g_irqWatches) + core * 16;
    const uint32_t first = ld32(c, head);
    auto insertAfter = [&](uint32_t at) {
        call(c, mod(c, stub::CpuSuspendIntr), state);
        st32(c, n, ld32(c, at));
        st32(c, n + 4, at);
        st32(c, ld32(c, at) + 4, n);
        st32(c, at, n);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    };
    if (first == head)
        return insertAfter(head);
    if (ld32(c, first) == head) // one watcher
    {
        if (ld32(c, first + 8) < ld32(c, n + 8))
            insertAfter(head);
        else
            insertAfter(first);
        return;
    }
    uint32_t at = first;
    do
    {
        if (ld32(c, at + 8) < ld32(c, n + 8))
            break;
        at = ld32(c, at);
    } while (at != first);
    call(c, mod(c, stub::CpuSuspendIntr), state); // insert before at
    st32(c, n + 4, ld32(c, at + 4));
    st32(c, n, at);
    st32(c, ld32(c, at + 4), n);
    st32(c, at + 4, n);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
