// sio2d 0x0AE4 Sio2dThread(): once per vblank, under g_sema, looks at one port: on tick % 60 == 0, 30 it probes
// ports 0 and 1 for a controller, on 15, 45 ports 2 and 3 for a memory card (only while a driver of that kind is
// registered and the device is not attached yet), and offers what answers to the drivers. Never returns.
//
// The port and slot it works on are locals in its frame (f+0x14, f+0x18) that it reads back each round: the port
// is only set on the four probing ticks (on the others it keeps the last round's value), and the slot is never
// set at all, so it is whatever the stack held (0 in practice). Both are kept in the frame here too.
#include "sio2d.h"
using namespace sio2d;

static int32_t TickPhase(Ctx &c)
{
    return static_cast<int32_t>(ld32(c, mod(c, g_tick))) % 60; // signed, as the original's division
}

IOP_DECOMP(sio2d, 0x0AE4, Sio2dThread)
{
    const uint32_t f = frame(c, 0x48);
    const uint32_t result = f + 0x10, portVar = f + 0x14, slotVar = f + 0x18, deviceVar = f + 0x1C;
    const uint32_t answer = f + 0x20;
    for (;;)
    {
        call(c, mod(c, stub::WaitVblankEnd));
        call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
        switch (TickPhase(c))
        {
        case 0: st32(c, portVar, 0); break;
        case 15: st32(c, portVar, 2); break;
        case 30: st32(c, portVar, 1); break;
        case 45: st32(c, portVar, 3); break;
        default: break;
        }
        st32(c, deviceVar, device(c, ld32(c, portVar), ld32(c, slotVar)));
        switch (TickPhase(c))
        {
        case 0:
        case 30:
            if (call(c, mod(c, fn::Sio2dHasDriverType), TYPE_PAD) == 0)
                break;
            if (ld32(c, ld32(c, deviceVar) + dev::attached) != 0)
                break;
            st32(c, result, call(c, mod(c, fn::Sio2dPadProbe), ld32(c, portVar), ld32(c, slotVar), answer));
            if (static_cast<int32_t>(ld32(c, result)) <= 0)
                break;
            st32(c, ld32(c, deviceVar) + dev::type, ld8(c, answer + 1));
            if (call(c, mod(c, fn::Sio2dProbeAttach), ld32(c, deviceVar), TYPE_PAD) == 1)
                st32(c, ld32(c, deviceVar) + dev::attached, 1);
            break;
        case 15:
        case 45:
            if (call(c, mod(c, fn::Sio2dHasDriverType), TYPE_MC) == 0)
                break;
            if (ld32(c, ld32(c, deviceVar) + dev::attached) != 0)
                break;
            st32(c, result, call(c, mod(c, fn::Sio2dMcProbe), ld32(c, portVar), ld32(c, slotVar)));
            if (ld32(c, result) == 0)
                break;
            st32(c, ld32(c, deviceVar) + dev::type, TYPE_MC);
            if (call(c, mod(c, fn::Sio2dProbeAttach), ld32(c, deviceVar), TYPE_MC) == 1)
                st32(c, ld32(c, deviceVar) + dev::attached, 1);
            break;
        default:
            break;
        }
        st32(c, mod(c, g_tick), ld32(c, mod(c, g_tick)) + 1);
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    }
}
