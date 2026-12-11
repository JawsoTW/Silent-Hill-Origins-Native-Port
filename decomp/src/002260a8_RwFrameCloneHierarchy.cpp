// 0x2260A8 RwFrameCloneHierarchy(root) (RenderWare): clones the frame tree (0x225F50(root, 0)); the clone's private
// flags lose their two "out of date" bits (byte at +3, bits 0 and 1) and it goes through 0x2264B8
// RwFrameUpdateObjects. Returns the clone (NULL when cloning failed).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2260A8, RwFrameCloneHierarchy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x225F50u);
    const uint64_t clone = reg64(ctx, 2);
    if (clone != 0)
    {
        const uint32_t privateFlags = static_cast<uint32_t>(clone) + 3;
        g.st8(privateFlags, static_cast<uint8_t>(g.ld8(privateFlags) & 0xFC));
        setReg64(ctx, 4, clone);
        call(rdram, ctx, runtime, 0x2264B8u);
    }
    setReg64(ctx, 2, clone);
    retVoid(ctx);
}
