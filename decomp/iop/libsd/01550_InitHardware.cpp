// libsd 0x1550 InitHardware(): points the SSBUS at the SPU2 (0xBF801404 = 0xBF900000, 0xBF80140C = 0xBF900800),
// enables DMA channels 4 and 7 (DPCR bit 19, DPCR2 bit 3, with interrupts held off) and sets both SSBUS delay
// registers (0xBF801014/0xBF801414) to 0x200B31E1. v0 is left as 0xBF801414.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x1550, InitHardware)
{
    const uint32_t intrState = frame(c, 0x20) + 0x10;
    saveRa(c, 0x18);
    st32(c, 0xBF801404u, 0xBF900000u);
    st32(c, 0xBF80140Cu, 0xBF900800u);
    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    st32(c, 0xBF8010F0u, ld32(c, 0xBF8010F0u) | 0x80000u);
    const uint32_t dpcr2 = ld32(c, 0xBF801570u) | 0x8u;
    const uint32_t state = ld32(c, intrState);
    st32(c, 0xBF801570u, dpcr2);
    call(c, mod(c, stub::CpuResumeIntr), state);
    st32(c, 0xBF801014u, 0x200B31E1u);
    st32(c, 0xBF801414u, 0x200B31E1u);
    c.v0 = 0xBF801414u;
}
