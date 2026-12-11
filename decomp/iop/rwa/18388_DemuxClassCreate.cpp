// rwa 0x18388 Class *DemuxClassCreate(void): makes the demultiplexer class (one multi-channel input stream handed
// out channel by channel) under the root class (fn_3E98 with 12 and the statics 0x28690 / 0x28678 / 0x28670, hint
// 0x3080E), sets it up (DemuxClassSetup) and gives it its ports (fn_4ACC: 3 outputs at 0x1EFC8, 2 inputs at
// 0x1F010; on failure the class is dropped with fn_426C and 0 returned). Returns the class, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ClassCreate = 0x3E98, ClassSetPorts = 0x4ACC, ClassDrop = 0x426C, DemuxClassSetup = 0x18434;
static constexpr uint32_t g_demuxA = 0x28690, g_demuxB = 0x28678, g_demuxC = 0x28670;
static constexpr uint32_t s_demuxOutputs = 0x1EFC8, s_demuxInputs = 0x1F010;

IOP_DECOMP(rwa, 0x18388, DemuxClassCreate)
{
    frame(c, 0x20);
    const uint32_t cls = call(c, mod(c, ClassCreate), ld32(c, mod(c, g_rootClass)), 0xC, mod(c, g_demuxA),
                              mod(c, g_demuxB), mod(c, g_demuxC), 0x3080E);
    if (cls == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, DemuxClassSetup), cls);
    if (call(c, mod(c, ClassSetPorts), cls, mod(c, s_demuxOutputs), 3, mod(c, s_demuxInputs), 2) == 0)
    {
        call(c, mod(c, ClassDrop), cls);
        ret(c, 0);
        return;
    }
    ret(c, cls);
}
