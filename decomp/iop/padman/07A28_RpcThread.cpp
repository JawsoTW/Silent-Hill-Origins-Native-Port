// padman 0x7A28 RpcThread(): the RPC thread: initialises the SIF when nobody has yet, then serves 0x80000100 (RpcDispatch,
// buffer 0x9DA0) until the server ends.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x7A28, RpcThread)
{
    const uint32_t f = frame(c, 0x28);
    if (call(c, mod(c, stub::sceSifCheckInit)) == 0)
    {
        call(c, mod(c, stub::printf), mod(c, 0x08290)); // "yet sif hasn't been init\n"
        call(c, mod(c, stub::sceSifInit));
    }
    call(c, mod(c, stub::sceSifInitRpc), 0);
    const uint32_t q = mod(c, 0x09D44); // queue data, then the server data (+0x18) and its buffer (+0x5C)
    call(c, mod(c, stub::sceSifSetRpcQueue), q, call(c, mod(c, stub::GetThreadId)));
    st32(c, f + 0x10, 0);
    st32(c, f + 0x14, 0);
    st32(c, f + 0x18, q);
    call(c, mod(c, stub::sceSifRegisterRpc), q + 0x18, 0x80000100u, mod(c, 0x0789C), q + 0x5C, 0, 0, q);
    call(c, mod(c, stub::sceSifRpcLoop), q);
}
