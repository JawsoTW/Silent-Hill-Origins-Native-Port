// rwa 0x16C98 Object *EeLinkResume(Object *o): resumes o (ObjectResume(o, 1)), then looks at the block the EE
// writes at l + 0x80 (read uncached, l = o + 0x30): when its counter (+0xE98) moved since last time, copies the
// 0xEC0 bytes to l + 0xF40 and lets fn_1B260 apply them; when that changed the graph (non-zero) the link state is
// 2 and o is suspended and resumed again to pick it up, else 1. Then fn_1B190 writes the answer block (l + 0x1E40)
// and, with interrupts held off, it is sent to the EE: in state 2 the whole 0x1000 bytes from l + 0xF40 to
// l[0x5C] - 0xF00, otherwise 0x100 bytes from l + 0x1E40 to l[0x5C] (sceSifSetDma). Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ObjectSuspend = 0x6428, ObjectResume = 0x64E8, LinkApply = 0x1B260, LinkAnswer = 0x1B190;

IOP_DECOMP(rwa, 0x16C98, EeLinkResume)
{
    const uint32_t o = arg(c, 0);
    const uint32_t fr = frame(c, 0x48);
    const uint32_t l = o + 0x30;
    call(c, mod(c, ObjectResume), o, 1);
    const uint32_t ee = (l + 0x80) | 0xA0000000u;
    if (ld32(c, ee + 0xE98) == ld32(c, l + 0x1F08))
    {
        ret(c, o);
        return;
    }
    call(c, mod(c, stub::memcpy), l + 0xF40, ee, 0xEC0);
    if (call(c, mod(c, LinkApply), l, l + 0x1E00, l + 0x11C0) != 0)
    {
        st32(c, l + 0x1F04, 2);
        call(c, mod(c, ObjectSuspend), o, 1);
        call(c, mod(c, ObjectResume), o, 1);
    }
    else
        st32(c, l + 0x1F04, 1);
    call(c, mod(c, LinkAnswer), l, l + 0x1E00, l + 0x1E40);
    st32(c, l + 0x1F08, ld32(c, ee + 0xE98));
    const uint32_t state = fr + 0x44;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    if (ld32(c, l + 0x1F04) == 2)
    {
        const uint32_t dma = fr + 0x34;
        st32(c, dma + 0, l + 0xF40);
        st32(c, dma + 8, 0x1000);
        st32(c, dma + 4, ld32(c, l + 0x5C) - 0xF00);
        st32(c, dma + 0xC, 0);
        call(c, mod(c, stub::sceSifSetDma), dma, 1);
    }
    else
    {
        const uint32_t dma = fr + 0x24;
        st32(c, dma + 0, l + 0x1E40);
        st32(c, dma + 4, ld32(c, l + 0x5C));
        st32(c, dma + 8, 0x100);
        st32(c, dma + 0xC, 0);
        call(c, mod(c, stub::sceSifSetDma), dma, 1);
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    ret(c, o);
}
