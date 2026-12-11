// rwa 0xA074: returns 1 (one of five identical one-line functions here).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xA074, Return1_A074)
{
    ret(c, 1);
}
