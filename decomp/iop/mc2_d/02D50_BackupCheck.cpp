// mc2_d 0x2D50 BackupCheck(): (port, slot, out): looks at the backup block's first two pages, which hold the number of
// the block being rewritten (-1 when none). *out = -1; 2 (and *out = that block) when both pages hold the same
// valid block number; 1 when the backup is empty, or half written (it is then erased); 0 when a read fails or the
// number is past the card.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x2D50, BackupCheck)
{
    frame(c, 0x38);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), out = arg(c, 2), page = mod(c, g_page);
    st32(c, out, 0xFFFFFFFF);
    uint32_t q = ld32(c, mod(c, g_request));
    if (call(c, mod(c, fn::ReadPage), port, slot, ld32(c, q + req::backupBlock2) * ld32(c, q + req::blockSize),
             ld32(c, mod(c, g_pageSize)), page) == 0)
        return ret(c, 0);
    const uint32_t block = ld32(c, page);
    if (block == 0xFFFFFFFF)
        return ret(c, 1);
    q = ld32(c, mod(c, g_request));
    const uint32_t pages = ld32(c, q + req::blockSize);
    if (static_cast<int32_t>(ld32(c, q + req::cardSize)) < static_cast<int32_t>((block + 1) * pages))
        return ret(c, 0);
    if (call(c, mod(c, fn::ReadPage), port, slot, ld32(c, q + req::backupBlock2) * pages + 1,
             ld32(c, mod(c, g_pageSize)), page) == 0)
        return ret(c, 0);
    const uint32_t again = ld32(c, page);
    if (again != 0xFFFFFFFF && block == again)
    {
        st32(c, out, block);
        return ret(c, 2);
    }
    q = ld32(c, mod(c, g_request));
    call(c, mod(c, fn::EraseBlock), port, slot, ld32(c, q + req::backupBlock2) * ld32(c, q + req::blockSize));
    ret(c, 1);
}
