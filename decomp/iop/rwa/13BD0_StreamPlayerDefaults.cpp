// rwa 0x13BD0 Object *StreamPlayerDefaults(Object *o, StreamPlayerSettings *s): the stream player class's default
// settings: the player's defaults (PlayerDefaults), s[0] = 0, then StreamSettingsInit's defaults copied into
// s[0x1C..0x54] (every word but s[0x4C], which keeps what it had). Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PlayerDefaults = 0x99F4, StreamSettingsInit = 0x14;

IOP_DECOMP(rwa, 0x13BD0, StreamPlayerDefaults)
{
    const uint32_t o = arg(c, 0), s = arg(c, 1);
    const uint32_t f = frame(c, 0x68);
    const uint32_t b = f + 0x24;
    call(c, mod(c, PlayerDefaults), o, s);
    st32(c, s + 0, 0);
    call(c, mod(c, StreamSettingsInit), b);
    static const uint8_t order[][2] = {{0x1C, 0x00}, {0x34, 0x18}, {0x38, 0x1C}, {0x24, 0x08}, {0x2C, 0x10},
                                       {0x30, 0x14}, {0x28, 0x0C}, {0x20, 0x04}, {0x54, 0x38}, {0x50, 0x34},
                                       {0x3C, 0x20}, {0x40, 0x24}, {0x48, 0x2C}, {0x44, 0x28}};
    for (const auto &w : order)
        st32(c, s + w[0], ld32(c, b + w[1]));
    ret(c, o);
}
