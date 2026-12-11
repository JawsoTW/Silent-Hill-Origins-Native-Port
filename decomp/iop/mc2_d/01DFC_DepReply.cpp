// mc2_d 0x1DFC DepReply(): (id, data, size): sends the EE an answer (DbcSignalData with the alternating 0/1 word),
// then flips the word.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1DFC, DepReply)
{
    frame(c, 0x18);
    const uint32_t flip = mod(c, g_signalFlip);
    call(c, mod(c, stub::DbcSignalData), arg(c, 0), ld32(c, flip), arg(c, 1), arg(c, 2));
    st32(c, flip, ld32(c, flip) == 0);
}
