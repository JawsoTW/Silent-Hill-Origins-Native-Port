// rwa 0xA06C: returns 1 (one of five identical one-line functions here).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xA06C, Return1_A06C)
{
    ret(c, 1);
}
