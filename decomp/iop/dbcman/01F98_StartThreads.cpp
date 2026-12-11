// dbcman 0x1F98 StartThreads(): creates and starts the four RPC threads (priority 0x14; stacks 0x800, 0x800, 0x400, 0x400; the
// last two get 0 and 1 as their argument). Returns 1, or 0 as soon as one cannot be created.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1F98, StartThreads)
{
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x3C); // next to the thread parameters CreateThread is given
    const uint32_t p = f + 0x10; // iop_thread_t {attr, option, thread, stacksize, priority}
    st32(c, p + 0x00, 0x02000000);
    st32(c, p + 0x08, mod(c, fn::RpcThread));
    st32(c, p + 0x10, 0x14);
    st32(c, p + 0x0C, 0x800);
    uint32_t id = call(c, mod(c, stub::CreateThread), p);
    st32(c, mod(c, g_threadId), id);
    if (id == 0)
        return ret(c, 0);
    call(c, mod(c, stub::StartThread), id, 0);
    st32(c, p + 0x00, 0x02000000);
    st32(c, p + 0x08, mod(c, fn::RpcThread2));
    st32(c, p + 0x10, 0x14);
    st32(c, p + 0x0C, 0x800);
    id = call(c, mod(c, stub::CreateThread), p);
    st32(c, mod(c, g_threadId2), id);
    if (id == 0)
        return ret(c, 0);
    call(c, mod(c, stub::StartThread), id, 0);
    for (uint32_t i = 0; i < 2; ++i)
    {
        st32(c, p + 0x00, 0x02000000);
        st32(c, p + 0x08, mod(c, fn::RpcThread3));
        st32(c, p + 0x10, 0x14);
        st32(c, p + 0x0C, 0x400);
        id = call(c, mod(c, stub::CreateThread), p);
        st32(c, mod(c, g_threadId3) + i * 4, id);
        if (id == 0)
            return ret(c, 0);
        call(c, mod(c, stub::StartThread), id, i);
    }
    ret(c, 1);
}
