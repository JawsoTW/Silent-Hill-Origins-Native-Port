// 0x25FD80 EnsureInstanceMatrices(atomic, inst): inst +0xC = the skin object (+0x54 of atomic's geometry, atomic
// +0x18). Makes sure the word array for it has as many entries as the skin's halfword +4 (0x264E90 ResizeWordArray
// when missing or different): in the geometry's plugin data (offset at 0x6B41B0) when the geometry's count (+0x18)
// is 1, else in atomic's plugin data (offset at gp-0x6EB8). inst +0x10 = the array pointer, also returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25FD80, EnsureInstanceMatrices, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint32_t atomic = arg(ctx, 0), inst = arg(ctx, 1);
    const uint32_t geometry = g.ld32(atomic + 0x18);
    g.st32(inst + 0xC, g.ld32(geometry + 0x54));
    const uint32_t gpOffset = g.ld32(reg(ctx, 28) - 0x6EB8u);
    const bool single = g.ld32(geometry + 0x18) == 1;
    const uint32_t offset = single ? g.ld32(0x6B41B0u) : gpOffset;
    const uint32_t owner = single ? geometry : atomic;
    const uint32_t skin = g.ld32(geometry + 0x54);
    const uint32_t holder = owner + offset;
    const uint32_t array = g.ld32(holder);
    setReg(ctx, 4, skin);
    setReg(ctx, 5, holder);
    setReg(ctx, single ? 7 : 6, offset);
    if (single)
        setReg(ctx, 6, geometry);
    bool resize = array == 0;
    if (!resize)
    {
        const uint32_t count = g.ld32(array), wanted = g.ld16(skin + 4);
        setReg(ctx, 3, count);
        setReg(ctx, 2, wanted);
        resize = count != wanted;
    }
    uint32_t result = holder;
    if (resize)
        result = call(rdram, ctx, runtime, 0x264E90u, {owner + offset, g.ld16(skin + 4)});
    const uint32_t value = g.ld32(result);
    g.st32(inst + 0x10, value);
    ret(ctx, value);
}
