// padman 0x7AEC Rpc2Thread(): the second RPC thread: like RpcThread for 0x80000101 (Rpc2Dispatch, buffer 0x9E80).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x7AEC, Rpc2Thread)
{
    const uint32_t f = frame(c, 0x28);
    if (call(c, mod(c, stub::sceSifCheckInit)) == 0)
    {
        call(c, mod(c, stub::printf), mod(c, 0x08290)); // "yet sif hasn't been init\n"
        call(c, mod(c, stub::sceSifInit));
    }
    call(c, mod(c, stub::sceSifInitRpc), 0);
    const uint32_t q = mod(c, 0x09E24); // queue data, then the server data (+0x18) and its buffer (+0x5C)
    call(c, mod(c, stub::sceSifSetRpcQueue), q, call(c, mod(c, stub::GetThreadId)));
    st32(c, f + 0x10, 0);
    st32(c, f + 0x14, 0);
    st32(c, f + 0x18, q);
    call(c, mod(c, stub::sceSifRegisterRpc), q + 0x18, 0x80000101u, mod(c, 0x07ABC), q + 0x5C, 0, 0, q);
    call(c, mod(c, stub::sceSifRpcLoop), q);
}
