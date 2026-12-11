// mc2_d 0x2F54 BackupRecover(): (port, slot): finishes a rewrite that was cut off: when the backup names a block
// (BackupCheck 2), restores it: 2 when that worked, else 0. Otherwise BackupCheck's result.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x2F54, BackupRecover)
{
    const uint32_t f = frame(c, 0x28);
    const uint32_t port = arg(c, 0), slot = arg(c, 1);
    const uint32_t r = call(c, mod(c, fn::BackupCheck), port, slot, f + 0x10);
    if (r != 2)
        return ret(c, r);
    ret(c, call(c, mod(c, fn::BackupRestore), port, slot, ld32(c, f + 0x10)) != 0 ? 2 : 0);
}
