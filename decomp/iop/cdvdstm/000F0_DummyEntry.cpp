// cdvdstm 0x00F0 DummyEntry(): export 4 (and Sony's "dummy" slot): a debug message; returns 0.
#include "cdvdstm.h"
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x00F0, DummyEntry)
{
    frame(c, 0x18);
    saveRa(c, 0x10);
    if (Verbose(c))
        call(c, mod(c, stub::printf), mod(c, str_DummyEntry));
    ret(c, 0);
}
