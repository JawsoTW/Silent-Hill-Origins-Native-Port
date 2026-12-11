// padman 0x7724 RpcSetActAlign(): RPC: padSetActAlign(port, slot, the 6 bytes at buf+0xC); the result goes to buf+0x14. Returns buf.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x7724, RpcSetActAlign)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0x14, call(c, mod(c, 0x045EC), ld32(c, buf + 0x4), ld32(c, buf + 0x8), buf + 0xC)); // PadRequestActAlign
    ret(c, buf);
}
