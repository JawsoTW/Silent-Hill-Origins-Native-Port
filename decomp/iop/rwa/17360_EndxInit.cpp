// rwa 0x17360 EndxInit(void): clears g_endxPending (0x27A6C) and tail-calls SemaphoreCreate(0x27A68, 0, 1);
// returns its result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SemaphoreCreate = 0x1A8B0, g_endxSema = 0x27A68, g_endxPending = 0x27A6C;

IOP_DECOMP(rwa, 0x17360, EndxInit)
{
    st32(c, mod(c, g_endxPending), 0);
    call(c, mod(c, SemaphoreCreate), mod(c, g_endxSema), 0, 1);
}
