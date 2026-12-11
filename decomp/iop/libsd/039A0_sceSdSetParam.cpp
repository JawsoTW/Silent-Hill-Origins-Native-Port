// libsd 0x39A0 sceSdSetParam(entry, value): writes a 16-bit voice or core parameter. entry: bit 0 core, bits 1-5
// voice, bit 7 "extra core register" (cores 0x28 apart instead of 0x400), bits 8-15 which register (g_paramRegs).
// v0 is left as the register's address.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x39A0, sceSdSetParam)
{
    const uint32_t entry = arg(c, 0);
    const uint32_t stride = (entry & 0x80) ? 0x28u : 0x400u;
    const uint32_t reg = ParamReg(c, entry) + (entry & 1) * stride + (entry & 0x3E) * 8;
    st16(c, reg, arg(c, 1));
    c.v0 = reg;
}
