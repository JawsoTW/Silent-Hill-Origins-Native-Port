// mc2_d 0x0648 Mc2SecrHandlersOff(): takes the authentication handlers back from secrman.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0648, Mc2SecrHandlersOff)
{
    frame(c, 0x18);
    call(c, mod(c, stub::SecrSetMcCommandHandler), 0);
    call(c, mod(c, stub::SecrSetMcDevIDHandler), 0);
}
