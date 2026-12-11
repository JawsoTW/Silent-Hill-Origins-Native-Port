// rtfssiop 0x35FC RtFsAsyncFopen(filename, mode, callback, cbData, device, afile): queues an async open of filename
// into afile (a g_files entry). With no afile, or if its done semaphore can't be made, calls
// callback(afile, 0, 2, afile->op, cbData) at once instead. mode is only checked for 0. Returns the last call's
// result.
#include <initializer_list>
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RtFsSemaphoreCreate = 0x3AE0, QueueAdd = 0x3220;

IOP_DECOMP(rtfssiop, 0x35FC, RtFsAsyncFopen)
{
    const uint32_t filename = arg(c, 0), mode = arg(c, 1), callback = arg(c, 2), cbData = arg(c, 3);
    const uint32_t device = arg(c, 4), afile = arg(c, 5);
    frame(c, 0x30);
    ASYNC_ASSERT(c, filename != 0, s_filename);
    ASYNC_ASSERT(c, mode != 0, s_mode);
    ASYNC_ASSERT(c, callback != 0, s_callback);
    if (afile != 0)
    {
        st32(c, afile + file::self, afile);
        for (uint32_t field : {fileop::op, fileop::filename, fileop::offset, fileop::size, fileop::addr,
                               fileop::callback, fileop::cbData, fileop::node + 4, fileop::node + 0, fileop::status})
            st32(c, afile + field, 0);
        if (call(c, mod(c, RtFsSemaphoreCreate), afile + fileop::done, 0, 1) != 0)
        {
            st32(c, afile + fileop::callback, callback);
            st32(c, afile + fileop::cbData, cbData);
            st32(c, afile + fileop::filename, filename);
            st32(c, afile + fileop::op, 2);
            st32(c, afile + file::async, 1);
            st32(c, afile + file::device, device);
            call(c, mod(c, QueueAdd), mod(c, g_asyncQueue), afile);
            return;
        }
    }
    // reads afile->op even when afile is 0 (IOP address 0x64)
    call(c, callback, afile, 0, 2, ld32(c, afile + fileop::op), cbData);
}
