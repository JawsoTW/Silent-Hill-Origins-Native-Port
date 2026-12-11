// rwa 0x52A4 SetMinWorkSize(size): g_minWorkSize = size, at least 16. Returns the value stored.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x52A4, SetMinWorkSize)
{
    const uint32_t size = arg(c, 0) < 16 ? 16 : arg(c, 0);
    st32(c, mod(c, g_minWorkSize), size);
    ret(c, size);
}
