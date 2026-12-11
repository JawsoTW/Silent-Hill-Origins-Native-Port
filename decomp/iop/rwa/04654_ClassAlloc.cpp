// rwa 0x4654 void *ClassAlloc(Class *cls, uint32_t size): memory for one object of cls: from its FreeList
// (flag 0x40), its block pool (flag 0x80), or MemAlloc(size) with the class's memory hint.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListAlloc = 0x3970, BlockPoolAlloc = 0x8EC8, MemAlloc = 0x5AFC;

IOP_DECOMP(rwa, 0x4654, ClassAlloc)
{
    const uint32_t klass = arg(c, 0), size = arg(c, 1);
    frame(c, 0x18);
    const uint32_t flags = ld32(c, klass + rwclass::flags);
    if (flags & 0x40)
        ret(c, call(c, mod(c, FreeListAlloc), ld32(c, klass + rwclass::pool), ld32(c, klass + rwclass::memHint)));
    else if (flags & 0x80)
        ret(c, call(c, mod(c, BlockPoolAlloc), ld32(c, klass + rwclass::pool), size));
    else
        ret(c, call(c, mod(c, MemAlloc), size, ld32(c, klass + rwclass::memHint)));
}
