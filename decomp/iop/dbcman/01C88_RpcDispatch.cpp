// dbcman 0x1C88 RpcDispatch(): the RPC server function of thread 1 (0x80001300): runs the handler of RPC function fno (a switch
// on fno - 0x80001301 through a jump table; unknown numbers do nothing) and returns data as the reply.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1C88, RpcDispatch)
{
    frame(c, 0x18);
    const uint32_t fno = arg(c, 0), data = arg(c, 1), size = arg(c, 2);
    uint32_t handler = 0;
    switch (fno - 0x80001301u)
    {
    case 0x00: handler = fn::RpcCreateSocket; break;  // 0x80001301
    case 0x01: handler = fn::RpcDeleteSocket; break;  // 0x80001302
    case 0x02: handler = fn::RpcGetDep; break;        // 0x80001303
    case 0x03: handler = fn::RpcSetEeLinkAddr; break; // 0x80001304
    case 0x14: handler = fn::RpcInitDevice; break;    // 0x80001315
    case 0x15: handler = fn::RpcEndDevice; break;     // 0x80001316
    case 0x16: handler = fn::RpcGetStatus; break;     // 0x80001317
    case 0x17: handler = fn::RpcSendData; break;      // 0x80001318
    case 0x18: handler = fn::RpcSendData2; break;     // 0x80001319
    case 0x19: handler = fn::RpcSetWorkData; break;   // 0x8000131A
    case 0x1C: handler = fn::RpcFindSocketDep; break; // 0x8000131D
    case 0x62: handler = fn::RpcGetModVersion; break; // 0x80001363
    default: break;
    }
    if (handler != 0)
        call(c, mod(c, handler), fno, data, size);
    ret(c, data);
}
