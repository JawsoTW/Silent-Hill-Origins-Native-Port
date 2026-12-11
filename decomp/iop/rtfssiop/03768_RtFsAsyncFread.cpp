// rtfssiop 0x3768 RtFsAsyncFread(afile, addr, size, callback, cbData): waits for afile's last op to finish, then
// queues a read of size bytes into addr. Returns _RtFsAsyncFileOpQueueAdd's result.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t FileOpWait = 0x3598, QueueAdd = 0x3220;

IOP_DECOMP(rtfssiop, 0x3768, RtFsAsyncFread)
{
    const uint32_t afile = arg(c, 0), addr = arg(c, 1), size = arg(c, 2), callback = arg(c, 3);
    frame(c, 0x28);
    ASYNC_ASSERT(c, afile != 0, s_file);
    ASYNC_ASSERT(c, ld32(c, afile + file::handle) != 0, s_afileFile);
    ASYNC_ASSERT(c, addr != 0, s_addr);
    ASYNC_ASSERT(c, size != 0, s_size);
    ASYNC_ASSERT(c, callback != 0, s_callback);
    call(c, mod(c, FileOpWait), mod(c, g_asyncQueue), afile);
    st32(c, afile + fileop::op, 5);
    st32(c, afile + fileop::addr, addr);
    st32(c, afile + fileop::size, size);
    st32(c, afile + fileop::callback, callback);
    st32(c, afile + fileop::cbData, arg(c, 4));
    call(c, mod(c, QueueAdd), mod(c, g_asyncQueue), afile);
}
