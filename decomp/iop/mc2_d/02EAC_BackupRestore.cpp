// mc2_d 0x2EAC BackupRestore(): (port, slot, block): copies the backup copy back over the block, then erases the backup's
// first block. 0 when the block is past the card or the copy fails, else the erase's result.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x2EAC, BackupRestore)
{
    frame(c, 0x28);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), block = arg(c, 2);
    uint32_t q = ld32(c, mod(c, g_request));
    if (static_cast<int32_t>(ld32(c, q + req::cardSize)) < static_cast<int32_t>((block + 1) * ld32(c, q + req::blockSize)))
        return ret(c, 0);
    if (static_cast<int32_t>(block) < 0)
        return ret(c, 0);
    if (call(c, mod(c, fn::CopyBlock), port, slot, block, ld32(c, q + req::backupBlock), 1) == 0)
        return ret(c, 0);
    q = ld32(c, mod(c, g_request));
    call(c, mod(c, fn::EraseBlock), port, slot, ld32(c, q + req::backupBlock2) * ld32(c, q + req::blockSize));
}
