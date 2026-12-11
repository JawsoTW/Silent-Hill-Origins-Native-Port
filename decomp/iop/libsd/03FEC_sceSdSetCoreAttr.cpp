// libsd 0x3FEC sceSdSetCoreAttr(entry, value): sets a core attribute. entry & ~1: 0xA = S/PDIF mode (SetSpdifMode),
// 8 = noise clock (ATTR bits 8-13 = value & 0x3F, with interrupts off), anything else one ATTR bit (SetAttrBit).
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x3FEC, sceSdSetCoreAttr)
{
    const uint32_t entry = arg(c, 0), value = arg(c, 1);
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    const uint32_t which = entry & 0xFFFE;
    if (which == 0xA)
        call(c, mod(c, fn_SetSpdifMode), value & 0xFFFF);
    else if (which == 8)
    {
        call(c, mod(c, stub::CpuSuspendIntr), f + 0x10);
        const uint32_t reg = ((entry & 1) | 0x2300) & 0xFFFF;
        const uint32_t attr = call(c, mod(c, fn_sceSdGetParam), reg);
        call(c, mod(c, fn_sceSdSetParam), reg, ((attr & 0xFFFFC0FFu) | ((value & 0x3F) << 8)) & 0xFFFF);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x10));
    }
    else
        call(c, mod(c, fn_SetAttrBit), entry & 0xFFFF, value & 0xFFFF);
}
