// libsd 0x4344 InitSpu2Registers(): sets the SPU2 up after a reset: writes the 8 halfwords at g_initSound to sound
// RAM 0x5000 (TSA 0x2800, through the data port), runs a manual DMA write and waits (at most 0x1000000 Waits) for
// the transfer to finish, then clears all 24 voices of both cores (volume 0, pitch 0x3FFF, envelope 0, start
// 0x5000) and sets the key-off and the voice mix registers. Each register is written on core 1 first and core 0
// given the value read back. v0 is left as the last value read.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x4344, InitSpu2Registers)
{
    const uint32_t f = frame(c, 0x38);
    saveRa(c, 0x30);
    const uint32_t local = f + 0x10; // the loop counters are volatile locals
    const auto mirror = [&c](uint32_t core1, uint32_t core0, uint32_t value) {
        st16(c, core1, value);
        const uint32_t back = ld16(c, core1);
        st16(c, core0, back);
        return back;
    };

    st16(c, SPU2_ATTR, ld16(c, SPU2_ATTR) & 0xFFCF);
    st16(c, SPU2_TSA, 0);
    st16(c, SPU2_TSA + 2, 0x2800);
    uint32_t src = mod(c, g_initSound);
    for (st32(c, local, 0); static_cast<int32_t>(ld32(c, local)) < 8; st32(c, local, ld32(c, local) + 1), src += 2)
        st16(c, SPU2_DATA, ld16(c, src));
    st16(c, SPU2_ATTR, (ld16(c, SPU2_ATTR) & 0xFFCF) | 0x10);
    st32(c, local, 0);
    if (ld16(c, SPU2_STAT) & 0x400)
        do
        {
            call(c, mod(c, fn_Wait), 1);
            st32(c, local, ld32(c, local) + 1);
            if (0x01000000 < static_cast<int32_t>(ld32(c, local)))
                break;
        } while (ld16(c, SPU2_STAT) & 0x400);
    st16(c, SPU2_ATTR, ld16(c, SPU2_ATTR) & 0xFFCF);

    uint32_t voice1 = 0xBF900400u, voice0 = 0xBF900000u, addr1 = 0xBF9005C0u, addr0 = 0xBF9001C0u;
    for (st32(c, local, 0); static_cast<int32_t>(ld32(c, local)) < 0x18; st32(c, local, ld32(c, local) + 1))
    {
        mirror(voice1 + 0, voice0 + 0, 0);      // volume left
        mirror(voice1 + 2, voice0 + 2, 0);      // volume right
        mirror(voice1 + 4, voice0 + 4, 0x3FFF); // pitch
        mirror(voice1 + 6, voice0 + 6, 0);      // envelope 1
        mirror(voice1 + 8, voice0 + 8, 0);      // envelope 2
        voice1 += 0x10;
        voice0 += 0x10;
        mirror(addr1 + 0, addr0 + 0, 0); // start address high
        mirror(addr1 + 2, addr0 + 2, 0x2800); //   and low
        addr1 += 0xC;
        addr0 += 0xC;
    }
    mirror(0xBF9005A0u, 0xBF9001A0u, 0xFFFF); // key off
    mirror(0xBF9005A2u, 0xBF9001A2u, 0xFF);
    call(c, mod(c, fn_Wait), 3);
    mirror(0xBF9005A4u, 0xBF9001A4u, 0xFFFF);
    mirror(0xBF9005A6u, 0xBF9001A6u, 0xFF);
    call(c, mod(c, fn_Wait), 3);
    mirror(0xBF900342u, 0xBF900340u, 0);
    c.v0 = mirror(0xBF900742u, 0xBF900740u, 0);
}
