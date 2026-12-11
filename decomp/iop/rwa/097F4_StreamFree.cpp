// rwa 0x97F4 StreamFree(void *p): a tail call of MemFree (a1-a3 pass through).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x97F4, StreamFree) { call(c, mod(c, MemFree), c.a[0], c.a[1], c.a[2], c.a[3]); }
