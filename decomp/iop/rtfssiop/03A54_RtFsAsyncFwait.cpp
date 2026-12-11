// rtfssiop 0x3A54 RtFsAsyncFwait(afile): waits until afile's op is done (takes and gives back its done semaphore),
// then passes through the queue semaphore the same way. Returns the last call's result.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t SemaWait = 0x3BD4, SemaSignal = 0x3C34;

IOP_DECOMP(rtfssiop, 0x3A54, RtFsAsyncFwait)
{
    const uint32_t afile = arg(c, 0);
    frame(c, 0x18);
    ASYNC_ASSERT(c, afile != 0, s_file);
    ASYNC_ASSERT(c, ld32(c, afile + file::handle) != 0, s_afileFile);
    c.v0 = ld32(c, afile + file::handle); // the assert loaded it into v0; the semaphore calls may hand it back
    call(c, mod(c, SemaWait), afile + fileop::done);
    call(c, mod(c, SemaSignal), afile + fileop::done);
    call(c, mod(c, SemaWait), mod(c, g_queueSemaA));
    call(c, mod(c, SemaSignal), mod(c, g_queueSemaA));
}
