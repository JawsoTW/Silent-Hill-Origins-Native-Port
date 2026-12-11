// rwa 0x6044 void *ObjectAllocate(Class *cls, const uint32_t *flags, void *settings, uint32_t size): memory for
// an object from its class (ClassAlloc), making the class's pool first when it has none yet (ClassPoolOpen; a
// FreeList when the object is pooled, flag 4). Returns 0 when the pool can't be made.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ClassPoolOpen = 0x4550, ClassAlloc = 0x4654;

IOP_DECOMP(rwa, 0x6044, ObjectAllocate)
{
    const uint32_t klass = arg(c, 0), flags = ld32(c, arg(c, 1)), size = arg(c, 3);
    frame(c, 0x20);
    if (ld32(c, klass + rwclass::pool) == 0 && call(c, mod(c, ClassPoolOpen), klass, size, (flags & 4) != 0) == 0)
    {
        ret(c, 0);
        return;
    }
    ret(c, call(c, mod(c, ClassAlloc), klass, size));
}
