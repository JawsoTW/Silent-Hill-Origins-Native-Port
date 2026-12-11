// rwa 0xDF04 uint32_t SpuSlotAddress(uint32_t slot): SPU2 RAM address of a 1 KB buffer slot. Slots 0-2 share
// 0x4000, slots 3-6 follow it (0x4000 + (slot - 3) * 0x400), slots 7 and up start at 0x800.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xDF04, SpuSlotAddress)
{
    const uint32_t slot = arg(c, 0);
    if (slot >= 7)
        c.v0 = ((slot - 7) << 10) + 0x800;
    else if (slot >= 3)
        c.v0 = ((slot - 3) << 10) + 0x4000;
    else
        c.v0 = 0x4000;
}
