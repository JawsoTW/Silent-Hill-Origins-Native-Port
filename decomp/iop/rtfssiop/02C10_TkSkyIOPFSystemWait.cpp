// rtfssiop 0x2C10 TkSkyIOPFSystemWait(handle): waits for an async file's pending operation. Does nothing for a bad
// handle or a file that isn't async. Returns nothing (v0 is RtFsAsyncFwait's result, else as it was).
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RtFsAsyncFwait = 0x3A54;

IOP_DECOMP(rtfssiop, 0x2C10, TkSkyIOPFSystemWait)
{
    const int32_t index = static_cast<int32_t>(arg(c, 0)) - 1;
    frame(c, 0x18);
    if (index < 0)
        return;
    const uint32_t f = ld32(c, mod(c, g_files)) + index * 0x90;
    if (ld32(c, f + file::async) != 0)
        ret(c, call(c, mod(c, RtFsAsyncFwait), f, arg(c, 1), arg(c, 2), arg(c, 3))); // a1-a3 passed on unchanged
}
