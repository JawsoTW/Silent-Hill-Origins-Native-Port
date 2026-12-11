// rwa 0xC82C int DmaStart(int16_t channel, Block *b): starts the block's sceSdVoiceTrans on the channel (kind 1:
// IOP to SPU2 RAM, mode 0; otherwise SPU2 to IOP, mode 1, the addresses swapped) and marks it running. Returns 1.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xC82C, DmaStart)
{
    const uint32_t channel = arg(c, 0), b = arg(c, 1);
    frame(c, 0x20);
    const uint32_t bytes = ld32(c, b + dmaq::bBytes);
    const bool write = ld32(c, b + dmaq::bKind) == 1;
    const uint32_t mode = write ? 0 : 1;
    const uint32_t iop = write ? ld32(c, b + dmaq::bIop) : ld32(c, b + dmaq::bSpu);
    const uint32_t spu2 = write ? ld32(c, b + dmaq::bSpu) : ld32(c, b + dmaq::bIop);
    call(c, mod(c, stub::sceSdVoiceTrans), static_cast<uint32_t>(static_cast<int16_t>(channel)), mode & 0xFFFF, iop, spu2,
         bytes);
    st32(c, b + dmaq::bState, 4);
    ret(c, 1);
}
