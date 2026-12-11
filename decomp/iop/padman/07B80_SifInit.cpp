// padman 0x7B80 SifInit(): creates and starts the two RPC threads (priority prio, 0x2E when 0). 1 when both were created.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x7B80, SifInit)
{
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x38); // next to the thread parameters given to CreateThread
    uint32_t prio = arg(c, 0);
    if (prio == 0)
        prio = 0x2E;
    const uint32_t th = f + 0x10; // {attr, option (left as it is), entry, stack size, priority}
    st32(c, th + 0x00, 0x2000000);
    st32(c, th + 0x08, mod(c, fn::RpcThread));
    st32(c, th + 0x10, prio);
    st32(c, th + 0x0C, 0x800);
    uint32_t id = call(c, mod(c, stub::CreateThread), th);
    st32(c, mod(c, g_rpcThreads), id);
    if (id == 0)
        return ret(c, 0);
    call(c, mod(c, stub::StartThread), id, 0);
    st32(c, th + 0x00, 0x2000000);
    st32(c, th + 0x08, mod(c, fn::Rpc2Thread));
    st32(c, th + 0x10, prio);
    st32(c, th + 0x0C, 0x800);
    id = call(c, mod(c, stub::CreateThread), th);
    st32(c, mod(c, g_rpcThreads) + 0xE0, id);
    if (id == 0)
        return ret(c, 0);
    call(c, mod(c, stub::StartThread), id, 0);
    ret(c, 1);
}
