// 0x1B5EC8 SetValueAndNotify_1B5EC8(obj, value): +0x10 = value; when the second child (+0x2CC) is set, the first
// child (+0x2C8, not checked) and then the second (if still set) get their method at vtable +0xF8/+0xFC (this
// adjusted by the halfword at +0xF8) with the value (the second reads it back from +0x10).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B5EC8, SetValueAndNotify_1B5EC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x10u, value);
    if (g.ld32(obj + 0x2CCu) == 0)
    {
        setReg(ctx, 2, 0); // v0 is the word it tested
        return retVoid(ctx);
    }
    auto notify = [&](uint32_t child, uint32_t v) {
        setReg(ctx, 6, child);
        const uint32_t vt = g.ld32(child + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xFCu),
             {child + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u))), v});
    };
    { // the first child: a1 is still the caller's value
        const uint32_t child = g.ld32(obj + 0x2C8u);
        setReg(ctx, 6, child);
        const uint32_t vt = g.ld32(child + 0x258u);
        setReg(ctx, 4, child + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u))));
        call(rdram, ctx, runtime, g.ld32(vt + 0xFCu));
    }
    const uint32_t second = g.ld32(obj + 0x2CCu);
    setReg(ctx, 6, second);
    if (second != 0)
        notify(second, g.ld32(obj + 0x10u));
    retVoid(ctx);
}
