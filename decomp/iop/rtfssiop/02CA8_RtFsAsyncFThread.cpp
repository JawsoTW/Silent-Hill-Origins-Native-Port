// rtfssiop 0x2CA8 _RtFsAsyncFThread(): the async file thread. While the async file system is open: takes the oldest
// queued op and runs it through the TkSky interface (open "rb", read, seek), then signals the op done and calls its
// callback(handle, result, errors, op, cbData) unless it was cancelled. errors: 1 short read, 2 open failed,
// 4 seek failed. A failed open calls the callback at once, destroys the op's semaphore and skips the rest.
// Returns 0 once the file system is closed.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t QueueWait = 0x3528, QueueGet = 0x33A8, SemaWait = 0x3BD4, SemaSignal = 0x3C34,
                          RtFsSemaphoreDestroy = 0x3B6C, TkSkyOpen = 0x2548, TkSkyRead = 0x27C4, TkSkySeek = 0x29D8;

IOP_DECOMP(rtfssiop, 0x2CA8, RtFsAsyncFThread)
{
    frame(c, 0x30);
    do
    {
        call(c, mod(c, QueueWait), mod(c, g_asyncQueue));
        c.v0 = ld32(c, mod(c, g_asyncActive));
        if (c.v0 == 0)
            continue;
        uint32_t errors = 0, result = 0;
        call(c, mod(c, SemaWait), mod(c, g_queueSemaB));
        const uint32_t op = call(c, mod(c, QueueGet), mod(c, g_asyncQueue), mod(c, g_asyncRequest));
        st32(c, mod(c, g_asyncCurrent), op);
        if (op == 0)
        {
            call(c, mod(c, SemaSignal), mod(c, g_queueSemaB));
            continue;
        }
        call(c, mod(c, SemaSignal), mod(c, g_queueSemaB));

        const uint32_t type = ld32(c, op + fileop::op);
        const uint32_t afile = ld32(c, op + file::self);
        if (type == 5) // read
        {
            c.v0 = 5;
            result = call(c, mod(c, TkSkyRead), ld32(c, op + fileop::addr), 1, ld32(c, op + fileop::size),
                          ld32(c, op + file::handle), 0, 0);
            if (result != ld32(c, op + fileop::size))
                errors |= 1;
            c.v0 = ld32(c, afile + fileop::status) + (result != 0 ? result : 0);
            st32(c, afile + fileop::status, c.v0);
        }
        else if (type == 4) // seek
        {
            c.v0 = 4;
            if (call(c, mod(c, TkSkySeek), ld32(c, op + file::handle), ld32(c, op + fileop::offset), 0, 0, 0) == 0)
            {
                result = ld32(c, op + fileop::offset);
                st32(c, afile + fileop::status, result);
            }
            else
                errors |= 4;
        }
        else if (type == 2) // open
        {
            c.v0 = 2;
            st32(c, afile + file::handle,
                 call(c, mod(c, TkSkyOpen), ld32(c, op + fileop::filename), mod(c, s_rb), 0, 0, afile));
            st32(c, op + fileop::status, 0);
            st32(c, afile + file::async, 1);
            c.v0 = ld32(c, afile + file::handle);
            if (c.v0 == 0)
            {
                errors |= 2;
                c.v0 = ld32(c, op + fileop::callback); // jalr v0
                call(c, c.v0, ld32(c, afile + file::handle), result, errors, ld32(c, op + fileop::op),
                     ld32(c, op + fileop::cbData));
                call(c, mod(c, RtFsSemaphoreDestroy), afile + fileop::done);
                continue;
            }
        }
        else
        {
            ASYNC_ASSERT(c, false, s_invalidFileOp);
        }

        call(c, mod(c, SemaWait), mod(c, g_queueSemaA));
        call(c, mod(c, SemaSignal), afile + fileop::done);
        call(c, mod(c, SemaWait), mod(c, g_queueSemaB));
        c.v0 = ld32(c, mod(c, g_asyncCurrentCb));
        if (c.v0 != 0)
        {
            c.v0 = ld32(c, op + fileop::callback);
            if (c.v0 != 0)
                call(c, c.v0, ld32(c, afile + file::handle), result, errors, ld32(c, op + fileop::op),
                     ld32(c, op + fileop::cbData));
        }
        st32(c, mod(c, g_asyncCurrent), 0);
        call(c, mod(c, SemaSignal), mod(c, g_queueSemaB));
        call(c, mod(c, SemaSignal), mod(c, g_queueSemaA));
    } while (ld32(c, mod(c, g_asyncActive)) != 0);
    ret(c, 0);
}
