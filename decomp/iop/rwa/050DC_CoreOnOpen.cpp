// rwa 0x50DC int CoreOnOpen(Pair *, i): CoreOpen's onOpen for SubsystemsOpen: returns 1 (keep going).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x50DC, CoreOnOpen)
{
    ret(c, 1);
}
