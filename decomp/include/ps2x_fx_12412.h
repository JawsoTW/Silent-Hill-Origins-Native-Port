// port 12412 (step 4a, second group): the screen effects (blur, glow, letterbox, noise, fog, tint: the PostFX manager
// 0x1E43B0) are drawn on the PC from the effect objects' own settings (0175 / 0178), not from their GS packets. With
// the GS front end off (5527 / 9605, the normal mode) FlushEffectPacket (0x1E7280) still closes each packet as before
// (the map screen's background, 4416, reads it there), but no longer asks the PS2 driver for room and copies it into
// the DMA buffer, where it was only parsed for GS register writes nothing reads and dropped. Chained display-list
// packets (a pending DMA tag) are closed exactly as before. PS2X_12412_OFF=1: copied as before.
#pragma once
#include <cstdlib>

bool ps2xGsFrontOff5527(); // port 5527 (ps2_runtime.cpp)

namespace ps2x_fx_12412
{
    inline bool skipEffectPacketCopy()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_12412_OFF");
            return !(e && e[0] == '1');
        }();
        return on && ps2xGsFrontOff5527();
    }
}
