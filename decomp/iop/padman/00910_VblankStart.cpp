// padman 0x0910 VblankStart(): the vblank-start handler: marks the vblank busy. Returns 1 (keep the handler).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x0910, VblankStart)
{
    st32(c, mod(c, g_vblankBusy), 1);
    ret(c, 1);
}
