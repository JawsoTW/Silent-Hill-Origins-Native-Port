// libsd 0x1638 InitCoreRegisters(hot): puts both cores' registers to their start values: ATTR (0xC000/0xC001, or
// with effects on 0xC080/0xC081 when hot is non-zero), every voice's sound switches on (0x188-0x196: 0xFFFF/0xFF),
// the mixer settings (0x198 = 0xFF0, 0x598 = 0xFFC). A cold start (hot 0) also clears the master and effect volumes
// and sets the effect area end registers (0x33C = 0xE, 0x73C = 0xF). Always clears the external/CD input volumes
// and sets 0x790/0x792 (core 0 input volume, master volume of core 1 - Sony names) to 0x7FFF. v0 is left as 0x7FFF.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x1638, InitCoreRegisters)
{
    const uint32_t hot = arg(c, 0);
    const uint32_t r = 0xBF900000u;
    frame(c, 0x18);
    st16(c, r + 0x7C0, 0xC032);
    st16(c, r + 0x19A, hot == 0 ? 0xC000 : 0xC080);
    st16(c, r + 0x59A, hot == 0 ? 0xC001 : 0xC081);
    static const uint32_t switches[] = {0x188, 0x18A, 0x190, 0x192, 0x18C, 0x18E, 0x194, 0x196,
                                        0x588, 0x58A, 0x590, 0x592, 0x58C, 0x58E, 0x594, 0x596};
    for (int i = 0; i < 16; ++i)
        st16(c, r + switches[i], (i & 1) ? 0xFF : 0xFFFF);
    st16(c, r + 0x198, 0xFF0);
    st16(c, r + 0x598, 0xFFC);
    if (hot == 0)
    {
        static const uint32_t volumes[] = {0x760, 0x762, 0x788, 0x78A, 0x764, 0x766, 0x78C, 0x78E};
        for (uint32_t v : volumes)
            st16(c, r + v, 0);
        st16(c, r + 0x33C, 0xE);
        st16(c, r + 0x73C, 0xF);
    }
    st16(c, r + 0x768, 0);
    st16(c, r + 0x76A, 0);
    st16(c, r + 0x790, 0x7FFF);
    st16(c, r + 0x792, 0x7FFF);
    st16(c, r + 0x76C, 0);
    st16(c, r + 0x76E, 0);
    st16(c, r + 0x794, 0);
    st16(c, r + 0x796, 0);
    c.v0 = 0x7FFF;
}
