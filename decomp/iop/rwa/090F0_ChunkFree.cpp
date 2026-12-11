// rwa 0x90F0 ChunkFree(Chunk *ch): a tail call of MemFree (a1-a3 pass through as they came).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x90F0, ChunkFree) { call(c, mod(c, MemFree), c.a[0], c.a[1], c.a[2], c.a[3]); }
