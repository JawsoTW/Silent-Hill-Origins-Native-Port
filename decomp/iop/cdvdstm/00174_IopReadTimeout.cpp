// cdvdstm 0x0174 IopReadTimeout(clock): the IOP stream's read timeout alarm: reports the time (clock->lo / 0x9000
// = milliseconds) and breaks off the read. Returns 1 when sceCdBreak failed (the alarm then runs again), else 0.
#include "cdvdstm.h"
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x0174, IopReadTimeout)
{
    const uint32_t clock = arg(c, 0);
    frame(c, 0x18);
    saveRa(c, 0x10);
    const uint32_t hi = static_cast<uint32_t>((static_cast<uint64_t>(ld32(c, clock)) * 0x38E38E39u) >> 32);
    call(c, mod(c, stub::Kprintf), mod(c, str_IopTimeout), hi >> 13, hi); // (a2: what the division leaves there)
    ret(c, call(c, mod(c, stub::sceCdBreak)) == 0);
}
