// cdvdstm 0x0358 sceCdStream0(sectors, buffer, mode, error): Stream0Bytes in 2048-byte sectors (the byte count
// returned is divided rounding toward 0).
#include "cdvdstm.h"
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x0358, sceCdStream0)
{
    frame(c, 0x18);
    saveRa(c, 0x10);
    const int32_t bytes = static_cast<int32_t>(
        call(c, mod(c, fn_Stream0Bytes), arg(c, 0) << 11, arg(c, 1), arg(c, 2), arg(c, 3)));
    ret(c, static_cast<uint32_t>(bytes / 2048));
}
