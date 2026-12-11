// rwa 0x1268 int RwsStreamSeekGuid(RwsStream *st, const GUID *guid): moves the read address to the data entry with
// that GUID (RwsStreamFindGuid; entries of 32 bytes from st[0x118] +0x10). Returns the index (-1 when there is
// none, which points the read address 32 bytes before the first entry).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t RwsStreamFindGuid = 0x12E0;

IOP_DECOMP(rwa, 0x1268, RwsStreamSeekGuid)
{
    const uint32_t st = arg(c, 0);
    frame(c, 0x18);
    const uint32_t i = call(c, mod(c, RwsStreamFindGuid), st, arg(c, 1), arg(c, 2), arg(c, 3));
    st32(c, st + 0x140, ld32(c, ld32(c, st + 0x118) + 0x10) + (i << 5));
}
