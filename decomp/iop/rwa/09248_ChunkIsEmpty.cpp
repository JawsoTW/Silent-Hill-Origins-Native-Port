// rwa 0x9248 int ChunkIsEmpty(const Chunk *ch): 1 when the first block is the only one (its next is the end).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9248, ChunkIsEmpty) { ret(c, ld32(c, ld32(c, arg(c, 0) + 8)) == ld32(c, arg(c, 0) + 0xC)); }
