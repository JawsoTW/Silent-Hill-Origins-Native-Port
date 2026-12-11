// rwa 0x5B10 MemAllocAligned(size, hint): allocates size + 64 bytes through g_allocHook and returns the first
// 64-byte aligned address inside it at least 1 byte in, with the real block pointer stored just before it (for
// MemFreeAligned). 0 when the allocation failed.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x5B10, MemAllocAligned)
{
    frame(c, 0x18);
    const uint32_t hook = ld32(c, mod(c, g_allocHook));
    c.v0 = hook; // jalr v0
    const uint32_t block = call(c, hook, arg(c, 0) + 0x40, arg(c, 1), arg(c, 2), arg(c, 3));
    if (block == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t aligned = (block + 0x40) & ~0x3Fu;
    st32(c, aligned - 4, block);
    ret(c, aligned);
}
