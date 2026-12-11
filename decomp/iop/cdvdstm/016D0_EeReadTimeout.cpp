// cdvdstm 0x16D0 EeReadTimeout(clock): the EE stream's read timeout alarm: reports the time (clock->lo / 0x9000 =
// milliseconds), hands it to cdvdman (sceCdSC(-18)) and breaks off the read. Returns 1 when sceCdBreak failed.
#include "cdvdstm.h"
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x16D0, EeReadTimeout)
{
    const uint32_t clock = arg(c, 0);
    const uint32_t f = frame(c, 0x20);
    saveRa(c, 0x18);
    const uint32_t hi = static_cast<uint32_t>((static_cast<uint64_t>(ld32(c, clock)) * 0x38E38E39u) >> 32);
    const uint32_t ms = hi >> 13;
    st32(c, f + 0x10, ms);
    call(c, mod(c, stub::Kprintf), mod(c, str_EeTimeout), ms, hi); // (a2: what the division leaves there)
    call(c, mod(c, stub::sceCdSC), 0xFFFFFFEEu, f + 0x10);
    ret(c, call(c, mod(c, stub::sceCdBreak)) == 0);
}
