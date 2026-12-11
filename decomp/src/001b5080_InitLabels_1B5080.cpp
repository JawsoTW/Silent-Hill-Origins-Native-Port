// 0x1B5080 InitLabels_1B5080(obj, src): base setup (0x1B8330(obj, src)), clears +0x378 / +0x37C, sets the vtable
// 0x69C4F8, reads the text 0x69C4E8 of src (0x197CB0(src, key, buf, 0x80)) and when it is not empty keeps its
// number (0x197100(buf, -1)) at +0x378, then reads the 14 keys of the table 0x339248 into the words from +0x340
// (0x206D58(buf, 0) for each non-empty one; the buffer is not cleared between keys, as the game does). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B5080, InitLabels_1B5080, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 1);
    Frame f(ctx, 0xE0);
    const uint32_t buf = f.at(0);
    call(rdram, ctx, runtime, 0x1B8330u, {});
    g.st32(obj + 0x378u, 0);
    g.st32(obj + 0x37Cu, 0);
    g.st32(obj + 0x258u, 0x69C4F8u);
    call(rdram, ctx, runtime, 0x3124F4u, {buf, 0, 0x80u});
    call(rdram, ctx, runtime, 0x3124F4u, {buf, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {src, 0x69C4E8u, buf, 0x80u});
    setReg(ctx, 4, buf);
    if (g.ld8(buf) != 0)
        g.st32(obj + 0x378u, call(rdram, ctx, runtime, 0x197100u, {buf, 0xFFFFFFFFu}));
    call(rdram, ctx, runtime, 0x3124F4u, {buf, 0, 0x80u});
    for (uint32_t k = 0; k < 14; ++k)
    {
        call(rdram, ctx, runtime, 0x197CB0u, {src, g.ld32(0x339248u + k * 4u), buf, 0x80u});
        setReg(ctx, 4, buf);
        if (g.ld8(buf) != 0)
            g.st32(obj + 0x340u + k * 4u, call(rdram, ctx, runtime, 0x206D58u, {buf, 0}));
    }
    ret(ctx, obj);
}
