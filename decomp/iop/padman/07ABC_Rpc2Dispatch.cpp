// padman 0x7ABC Rpc2Dispatch(): the RPC server function of 0x80000101 (the extended service): only prints that it is not
// supported. Returns buf.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x7ABC, Rpc2Dispatch)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 1);
    call(c, mod(c, stub::printf), mod(c, 0x082AC)); // "Extend Service : this service ..."
    ret(c, buf);
}
