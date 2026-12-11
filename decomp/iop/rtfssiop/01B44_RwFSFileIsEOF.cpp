// rtfssiop 0x1B44 RwFSFileIsEOF(file): 1 when the file's position has reached its size (in sectors).
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x1B44, RwFSFileIsEOF)
{
    const uint32_t f = arg(c, 0);
    ret(c, ld32(c, f + file::position) == ld32(c, f + file::sectors) ? 1 : 0);
}
