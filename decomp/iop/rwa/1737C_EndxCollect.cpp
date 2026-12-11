// rwa 0x1737C EndxCollect(void): (from the SPU2 interrupt) when the audio thread waits for it (g_endxPending), adds
// each core's ENDX bits (sceSdGetSwitch 0x1700 / 0x1701) to g_endx (0x2760C / 0x27610), clears ENDX
// (sceSdSetSwitch(.., 1)), then drops the voices keyed on this frame (g_27540 / g_27544) from g_endx and wakes the
// audio thread (iSignalSema(g_endxSema)). Otherwise nothing; v0 untouched then.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_endxSema = 0x27A68, g_endxPending = 0x27A6C;
static constexpr uint32_t g_endx0 = 0x2760C, g_endx1 = 0x27610, g_keyed0 = 0x27540, g_keyed1 = 0x27544;

IOP_DECOMP(rwa, 0x1737C, EndxCollect)
{
    frame(c, 0x18);
    if (ld32(c, mod(c, g_endxPending)) == 0)
        return;
    const uint32_t e0 = call(c, mod(c, stub::sceSdGetSwitch), 0x1700);
    st32(c, mod(c, g_endx0), ld32(c, mod(c, g_endx0)) | e0);
    call(c, mod(c, stub::sceSdSetSwitch), 0x1700, 1);
    const uint32_t e1 = call(c, mod(c, stub::sceSdGetSwitch), 0x1701);
    st32(c, mod(c, g_endx1), ld32(c, mod(c, g_endx1)) | e1);
    call(c, mod(c, stub::sceSdSetSwitch), 0x1701, 1);
    st32(c, mod(c, g_endxPending), 0);
    st32(c, mod(c, g_endx0), ld32(c, mod(c, g_endx0)) & ~ld32(c, mod(c, g_keyed0)));
    st32(c, mod(c, g_endx1), ld32(c, mod(c, g_endx1)) & ~ld32(c, mod(c, g_keyed1)));
    call(c, mod(c, stub::iSignalSema), ld32(c, mod(c, g_endxSema)));
}
