// libsd 0x39FC sceSdGetParam(entry): reads a 16-bit voice or core parameter (entry as for sceSdSetParam).
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x39FC, sceSdGetParam)
{
    const uint32_t entry = arg(c, 0);
    const uint32_t stride = (entry & 0x80) ? 0x28u : 0x400u;
    ret(c, ld16(c, ParamReg(c, entry) + (entry & 1) * stride + (entry & 0x3E) * 8));
}
