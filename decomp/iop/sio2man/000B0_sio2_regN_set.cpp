// sio2man 0x00B0 sio2_regN_set(n, value): entry n of the 16-word transfer command list.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x00B0, sio2_regN_set)
{
    st32(c, hw::REGN + arg(c, 0) * 4, arg(c, 1));
}
