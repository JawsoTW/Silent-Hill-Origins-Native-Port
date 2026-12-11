// sio2man 0x00C8 sio2_regN_get(n): entry n of the 16-word transfer command list.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x00C8, sio2_regN_get)
{
    ret(c, ld32(c, hw::REGN + arg(c, 0) * 4));
}
