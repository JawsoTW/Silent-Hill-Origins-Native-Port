// libsd 0x3F50 SetAttrBit(entry, on): sets or clears one bit of core (entry & 1)'s ATTR register (sceSdSetParam
// entry 0x2300), the bit g_attrBits[(entry >> 1) & 7] names, with interrupts off. The generic sceSdSetCoreAttr case.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x3F50, SetAttrBit)
{
    const uint32_t entry = arg(c, 0), on = arg(c, 1);
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x24);
    const uint32_t bit = ld16(c, mod(c, g_attrBits) + (entry & 0xE));
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x10);
    const uint32_t reg = ((entry & 1) | 0x2300) & 0xFFFF;
    const uint32_t value = call(c, mod(c, fn_sceSdGetParam), reg);
    const uint32_t shift = static_cast<uint32_t>(static_cast<int16_t>(bit)) & 31;
    call(c, mod(c, fn_sceSdSetParam), reg, ((value & ~(1u << shift)) | ((on & 1) << shift)) & 0xFFFF);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x10));
}
