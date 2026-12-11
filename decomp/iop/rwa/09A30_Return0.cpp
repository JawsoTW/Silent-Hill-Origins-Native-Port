// rwa 0x9A30 int Return0(): returns 0 (a do-nothing callback).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9A30, Return0) { ret(c, 0); }
