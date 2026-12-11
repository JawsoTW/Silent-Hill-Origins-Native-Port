// 0x2F7118 InitSlots7214C8 (): clears the word at 0x686648, creates a semaphore (0x321320, max 0x7F, init 0, attr 0x6B01B8, in a 0x30-byte stack
// frame) and keeps its id at 0x7214C0; 0 when that fails; else sets up both 0x24-byte slots at 0x7214C8 (free, 0x200,
// 0x10, 0x4000) and returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2F7118, InitSlots7214C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t param = frame.at(0);
    g.st32(0x686648u, 0);
    g.st32(param + 4, 0x7F);
    g.st32(param + 0x14, 0x6B01B8u);
    g.st32(param + 8, 0);
    const uint32_t id = jal(rdram, ctx, runtime, 0x321320u, {param});
    g.st32(0x7214C0u, id);
    // PS2RECOMP-QUIRK: bgez on the id tests only its low 32 bits here; the real EE tests the whole 64-bit register
    if (static_cast<int32_t>(id) < 0)
    {
        ret(ctx, 0);
        return;
    }
    for (uint32_t slot = 0x7214C8u; slot < 0x7214C8u + 0x48; slot += 0x24)
    {
        g.st32(slot, 0);
        g.st32(slot + 8, 0x200);
        g.st32(slot + 0xC, 0x10);
        g.st32(slot + 0x10, 0x4000);
    }
    ret(ctx, 1);
}
