// 0x174148 FindChildFrames_174148(obj, frame, row): for the numbers 1 to 4, looks through frame's children for that
// number (RwFrameForAllChildren (0x2266F0)(frame, 0x1743A8, &{found = 0, number})) and stores what was found in
// obj->+0x78 + row * 0x18 + 4 * (number - 1)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x174148, FindChildFrames_174148, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t frameWhole = reg64(ctx, 5);
    uint32_t slot = arg(ctx, 2) * 0x18u + (arg(ctx, 0) + 0x78);
    const Frame frame(ctx, 0x60);
    for (uint32_t number = 1; number <= 4; ++number)
    {
        g.st32(frame.at(0), 0);
        g.st32(frame.at(4), number);
        setReg64(ctx, 4, frameWhole);
        setReg(ctx, 5, 0x1743A8u);
        setReg(ctx, 6, frame.at(0));
        call(rdram, ctx, runtime, 0x2266F0u);
        g.st32(slot, g.ld32(frame.at(0)));
        slot += 4;
    }
    ret(ctx, 0);
}
