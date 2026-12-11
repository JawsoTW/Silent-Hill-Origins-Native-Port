// mc2_d 0x2FB8 CopyBlock(): (port, slot, to, from, unused): erases block `to` and copies block `from` into it page by
// page, reading each page back to compare. 0 when a block is past the card or a step fails or differs.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x2FB8, CopyBlock)
{
    frame(c, 0x40);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), to = arg(c, 2), from = arg(c, 3);
    const uint32_t page = mod(c, g_page), verify = mod(c, g_verify), pageSize = mod(c, g_pageSize);
    uint32_t q = ld32(c, mod(c, g_request));
    const uint32_t pages = ld32(c, q + req::blockSize);
    const int32_t cardSize = static_cast<int32_t>(ld32(c, q + req::cardSize));
    if (cardSize < static_cast<int32_t>((to + 1) * pages) || static_cast<int32_t>(to) < 0)
        return ret(c, 0);
    if (cardSize < static_cast<int32_t>((from + 1) * pages) || static_cast<int32_t>(from) < 0)
        return ret(c, 0);
    if (call(c, mod(c, fn::EraseBlock), port, slot, to * pages) == 0)
        return ret(c, 0);
    uint32_t r = 1;
    q = ld32(c, mod(c, g_request));
    for (uint32_t k = 0; static_cast<int32_t>(k) < static_cast<int32_t>(ld32(c, q + req::blockSize));)
    {
        r = call(c, mod(c, fn::ReadPage), port, slot, from * ld32(c, q + req::blockSize) + k, ld32(c, pageSize), page);
        if (r == 0)
            break;
        r = call(c, mod(c, fn::WritePage), port, slot, to * ld32(c, ld32(c, mod(c, g_request)) + req::blockSize) + k,
                 page, ld32(c, pageSize));
        if (r == 0)
            break;
        r = call(c, mod(c, fn::ReadPage), port, slot, to * ld32(c, ld32(c, mod(c, g_request)) + req::blockSize) + k,
                 ld32(c, pageSize), verify);
        if (r == 0)
            break;
        ++k;
        if (call(c, mod(c, stub::memcmp), page, verify, ld32(c, pageSize)) != 0)
            return ret(c, 0);
        q = ld32(c, mod(c, g_request));
    }
    ret(c, r);
}
