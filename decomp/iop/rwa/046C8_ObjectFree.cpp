// rwa 0x46C8 ObjectFree(Object *o, freeFn, param): gives an object's memory back. The allocation address is
// o itself, the word before it (flag 8) or the word after it (flag 0x10). Memory from the caller's allocator
// (flag 0x20) goes to freeFn(memory, param); other memory goes back to the class's pool. Quirk kept: with no
// class pool at all (pool 0) the memory only goes to freeFn, when there is one.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ObjectSize = 0x60A8, FreeListFree = 0x3B40, BlockPoolFree = 0x8FA8, MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x46C8, ObjectFree)
{
    const uint32_t o = arg(c, 0), freeFn = arg(c, 1), param = arg(c, 2);
    const uint32_t f = frame(c, 0x30);
    const uint32_t klass = ld32(c, o + rwobj::cls);
    const uint32_t flags = ld32(c, o + rwobj::flags);
    uint32_t memory = o;
    if (flags & 8)
        memory = ld32(c, o - 4);
    else if (flags & 0x10)
        memory = ld32(c, o + call(c, mod(c, ObjectSize), klass, flags & 7, f + 0x2C));

    const uint32_t pool = ld32(c, klass + rwclass::pool);
    if (pool != 0 && (freeFn == 0 || (ld32(c, o + rwobj::flags) & 0x20) == 0))
    {
        const uint32_t cflags = ld32(c, klass + rwclass::flags);
        if (cflags & 0x40)
            call(c, mod(c, FreeListFree), pool, memory);
        else if (cflags & 0x80)
            call(c, mod(c, BlockPoolFree), pool, memory);
        else
            call(c, mod(c, MemFree), memory);
        return;
    }
    if (freeFn != 0)
        call(c, freeFn, memory, param);
}
