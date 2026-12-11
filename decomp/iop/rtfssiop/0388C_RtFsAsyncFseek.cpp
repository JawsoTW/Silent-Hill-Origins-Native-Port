// rtfssiop 0x388C RtFsAsyncFseek(afile, offset, whence, callback): waits for afile's last op to finish, then queues
// a seek. Returns _RtFsAsyncFileOpQueueAdd's result.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t FileOpWait = 0x3598, QueueAdd = 0x3220;

IOP_DECOMP(rtfssiop, 0x388C, RtFsAsyncFseek)
{
    const uint32_t afile = arg(c, 0), offset = arg(c, 1), whence = arg(c, 2), callback = arg(c, 3);
    frame(c, 0x28);
    ASYNC_ASSERT(c, afile != 0, s_file);
    ASYNC_ASSERT(c, ld32(c, afile + file::handle) != 0, s_fileFile);
    call(c, mod(c, FileOpWait), mod(c, g_asyncQueue), afile);
    st32(c, afile + fileop::op, 4);
    st32(c, afile + fileop::offset, offset);
    st32(c, afile + fileop::callback, whence);
    st32(c, afile + fileop::cbData, callback);
    call(c, mod(c, QueueAdd), mod(c, g_asyncQueue), afile);
}
