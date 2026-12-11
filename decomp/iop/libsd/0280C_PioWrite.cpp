// libsd 0x280C PioWrite(iopAddr, size, channel): a voice transfer done by the CPU (sceSdVoiceTrans mode 8): copies
// size bytes to the core's data port 0x40 bytes (32 halfwords) at a time, each time switching the core to manual
// write (ATTR bits 4-5 = 1) and waiting (at most 0xF00 short waits) for its status bit 10 (busy) to clear. Then
// leaves manual mode and marks the channel idle. Returns 0.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x280C, PioWrite)
{
    uint32_t src = arg(c, 0), size = arg(c, 1);
    const uint32_t channel = arg(c, 2);
    st32(c, c.sp + 8, channel); // spilled to its argument slot, read back at the end
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x3C);
    const uint32_t intrState = f + 0x14, local = f + 0x10;
    const uint32_t core = channel << 10;
    while (size != 0)
    {
        const uint32_t chunk = size < 0x41 ? size : 0x40;
        for (int32_t i = 0; i < static_cast<int32_t>(chunk); i += 2, src += 2)
            st16(c, SPU2_DATA + core, ld16(c, src));
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        const uint32_t attr = ld16(c, SPU2_ATTR + core);
        const uint32_t state = ld32(c, intrState);
        st16(c, SPU2_ATTR + core, (attr & 0xFFCF) | 0x10);
        call(c, mod(c, stub::CpuResumeIntr), state);
        if (ld16(c, SPU2_STAT + core) & 0x400)
            for (uint32_t tries = 1; tries < 0xF01; ++tries)
            {
                call(c, mod(c, fn_Wait), 1);
                if ((ld16(c, SPU2_STAT + core) & 0x400) == 0)
                    break;
            }
        size -= chunk;
    }
    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    const uint32_t attr = ld16(c, SPU2_ATTR + (channel << 10));
    const uint32_t state = ld32(c, intrState);
    st16(c, SPU2_ATTR + (channel << 10), attr & 0xFFCF);
    call(c, mod(c, stub::CpuResumeIntr), state);
    const uint32_t idle = mod(c, g_dmaIdle) + 4 * ld32(c, c.sp + 8);
    st32(c, idle, 1);
    st32(c, local, ld32(c, idle));
    ret(c, 0);
}
