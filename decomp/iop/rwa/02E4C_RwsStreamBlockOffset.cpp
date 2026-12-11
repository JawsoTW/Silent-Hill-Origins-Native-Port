// rwa 0x2E4C uint32_t RwsStreamBlockOffset(RwsStream *st, Block *block, uint32_t channel): where a block's data
// starts in one channel: the channel's units per block (chan[0x20] / chan[0x1A]) times chan[0xC], for each whole
// block before it (block +4) plus the block's fill fraction (block +8) of one, divided by the channels sharing
// its rows (group +0xD, or 1 when group flag 4).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MulTo64 = 0x59F4;

IOP_DECOMP(rwa, 0x2E4C, RwsStreamBlockOffset)
{
    const uint32_t st = arg(c, 0), block = arg(c, 1), channel = arg(c, 2);
    const uint32_t f = frame(c, 0x28);
    const uint32_t index = ld32(c, block + 0x4);
    const uint32_t chan = ld32(c, ld32(c, st + 0x118) + 0x18) + channel * 40;
    const uint32_t fill = ld32(c, block + 0x8);
    const uint32_t perBlock = ld32(c, chan + 0xC) * divu(ld32(c, chan + 0x20), ld16(c, chan + 0x1A));
    uint32_t offset = index * perBlock;
    call(c, mod(c, MulTo64), fill, perBlock, f + 0x24, f + 0x20);
    const uint32_t group = ld32(c, chan + 0x14);
    offset += ld32(c, f + 0x24);
    const uint32_t ways = (ld8(c, group + 0x18) & 4) ? 1 : ld8(c, group + 0xD);
    ret(c, divu(offset, ways));
}
