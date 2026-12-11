// rwa 0xA08C: returns 1 (one of five identical one-line functions here).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xA08C, Return1_A08C)
{
    ret(c, 1);
}
