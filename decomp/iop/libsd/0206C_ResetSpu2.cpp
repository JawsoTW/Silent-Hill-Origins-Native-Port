// libsd 0x206C ResetSpu2(): resets the SPU2: control register 0x7C0 to 0, then 0x8000; volumes, ATTR and auto-DMA
// off on both cores, then ATTR 0x8000 (on) and waits (at most 0xF00 short waits) for both cores' status registers
// (0x344/0x744) to clear their low 11 bits. Then every voice's key-off switches set (0x1A4/0x1A6, 0x5A4/0x5A6) and
// the key-on/pitch-modulation switches (0x180-0x186, 0x580-0x586) cleared. Returns 0.
#include "libsd.h"
#include <initializer_list>
using namespace libsd;

IOP_DECOMP(libsd, 0x206C, ResetSpu2)
{
    const uint32_t r = 0xBF900000u;
    frame(c, 0x30);
    st16(c, r + 0x7C0, 0);
    call(c, mod(c, fn_Wait), 2);
    st16(c, r + 0x7C0, 0x8000);
    call(c, mod(c, fn_Wait), 1);
    for (uint32_t reg : {0x760u, 0x762u, 0x788u, 0x78Au, 0x1B0u, 0x5B0u, 0x19Au, 0x59Au})
        st16(c, r + reg, 0);
    call(c, mod(c, fn_Wait), 1);
    st16(c, r + 0x19A, 0x8000);
    st16(c, r + 0x59A, 0x8000);
    for (uint32_t reg : {0x760u, 0x762u, 0x788u, 0x78Au})
        st16(c, r + reg, 0);
    for (uint32_t tries = 0;;)
    {
        if ((ld16(c, r + 0x344) & 0x7FF) == 0 && (ld16(c, r + 0x744) & 0x7FF) == 0)
            break;
        if (!(++tries < 0xF01))
            break;
        call(c, mod(c, fn_Wait), 1);
    }
    st16(c, r + 0x1A4, 0xFFFF);
    st16(c, r + 0x1A6, 0xFF);
    st16(c, r + 0x5A4, 0xFFFF);
    st16(c, r + 0x5A6, 0xFF);
    for (uint32_t reg : {0x180u, 0x182u, 0x580u, 0x582u, 0x184u, 0x186u, 0x584u, 0x586u})
        st16(c, r + reg, 0);
    ret(c, 0);
}
