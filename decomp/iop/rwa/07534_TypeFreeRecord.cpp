// rwa 0x7534 TypeFreeRecord(Type *t): gives the record back to g_typePool (unless it is the caller's, flag 1).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListFree = 0x3B40;

IOP_DECOMP(rwa, 0x7534, TypeFreeRecord)
{
    const uint32_t t = arg(c, 0);
    frame(c, 0x18);
    if ((ld32(c, t + type::flags) & 1) == 0)
        call(c, mod(c, FreeListFree), mod(c, g_typePool), t);
}
