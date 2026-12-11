// rwa 0xA07C: returns 1 (one of five identical one-line functions here).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xA07C, Return1_A07C)
{
    ret(c, 1);
}
