// rwa 0x97E8 void *StreamAlloc(uint32_t size): a tail call of MemAlloc(size, 0x3080F).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemAlloc = 0x5AFC;

IOP_DECOMP(rwa, 0x97E8, StreamAlloc) { call(c, mod(c, MemAlloc), c.a[0], 0x3080F, c.a[2], c.a[3]); }
