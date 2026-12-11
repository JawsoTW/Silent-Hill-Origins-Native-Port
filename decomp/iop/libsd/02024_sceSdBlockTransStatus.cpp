// libsd 0x2024 sceSdBlockTransStatus(channel, flag): BlockTransStatus with the channel as a signed 16-bit number.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x2024, sceSdBlockTransStatus)
{
    frame(c, 0x18);
    call(c, mod(c, fn_BlockTransStatus), static_cast<int32_t>(static_cast<int16_t>(arg(c, 0))), arg(c, 1), arg(c, 2),
         arg(c, 3));
}
