// rwa 0xA084: returns 1 (one of five identical one-line functions here).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xA084, Return1_A084)
{
    ret(c, 1);
}
