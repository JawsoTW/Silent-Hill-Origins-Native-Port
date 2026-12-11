// rwa 0x67FC Object *MainScheduler(): the root object everything is made under.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x67FC, MainScheduler) { ret(c, ld32(c, mod(c, g_mainScheduler))); }
