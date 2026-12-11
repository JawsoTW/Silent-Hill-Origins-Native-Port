// rwa 0x4550 Class *ClassPoolOpen(Class *cls, uint32_t size, int useFreeList): makes the class's object pool:
// none (pool = 1, objects come from MemAlloc) when the class wants fewer than 2 per block, else a FreeList
// (flag 0x40) or a block pool (0x8C9C, flag 0x80) of poolCount objects of size, aligned to the class's data
// alignment. Returns cls, or 0 when the pool already existed or could not be made.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListCreate = 0x3650, BlockPoolCreate = 0x8C9C;

IOP_DECOMP(rwa, 0x4550, ClassPoolOpen)
{
    const uint32_t klass = arg(c, 0), size = arg(c, 1), useFreeList = arg(c, 2);
    frame(c, 0x20);
    if (ld32(c, klass + rwclass::pool) != 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t count = ld16(c, klass + rwclass::poolCount);
    if (count < 2)
        st32(c, klass + rwclass::pool, 1);
    else if (useFreeList != 0)
    {
        const uint32_t align = rwclass::dataAlign(ld32(c, klass + rwclass::layout));
        st32(c, klass + rwclass::pool, call(c, mod(c, FreeListCreate), size, count, align, 1, 0, 0x30809));
        st32(c, klass + rwclass::flags, ld32(c, klass + rwclass::flags) | 0x40);
    }
    else
    {
        const uint32_t align = rwclass::dataAlign(ld32(c, klass + rwclass::layout));
        st32(c, klass + rwclass::pool, call(c, mod(c, BlockPoolCreate), size, count, align, 1, 0));
        st32(c, klass + rwclass::flags, ld32(c, klass + rwclass::flags) | 0x80);
    }
    ret(c, ld32(c, klass + rwclass::pool) != 0 ? klass : 0);
}
