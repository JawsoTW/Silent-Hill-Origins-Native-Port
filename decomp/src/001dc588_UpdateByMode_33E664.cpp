// 0x1DC588 UpdateByMode_33E664(obj): st = obj + (word at 0x33E664); by the mode st+8 (a jump table at 0x6A1BE0):
// 0 -> the hook at 0x730FE8 with (0x14, 1 when st+0xC is set, else the word at 0x33E640); then, when
// 0x1DB638(obj) is not 0, 0x1DFA30(obj+0x18, offset); then the handler for st+0x10 from the 7-entry table at 0x33E648
// (0 when out of range) with (obj, st, table). 1 -> 0x1EE978(obj). 2 -> 0x1EEDF0(st+0x18). 3 -> 0x15C300(st+0x18).
// 4 -> st+0x18's method at +0xC of its class (this-offset the s16 at +8) with (that, word at 0x730FC8, obj, it).
// Other modes return 0x6A0000. (The offset is read again each time, as in the game.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DC588, UpdateByMode_33E664, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kOffset = 0x33E664u, kModeTable = 0x6A1BE0u, kHandlers = 0x33E648u;
    const uint32_t obj = arg(ctx, 0);
    auto st = [&]() { return obj + g.ld32(kOffset); };
    const uint32_t mode = g.ld32(st() + 8u);
    if (mode >= 5)
    {
        ret(ctx, 0x6A0000u);
        return;
    }
    setReg(ctx, 4, g.ld32(kModeTable + mode * 4u));
    switch (mode)
    {
    case 0:
    {
        const uint32_t hook = g.ld32(0x730FE8u);
        setReg(ctx, 2, hook);
        if (g.ld32(st() + 0xCu) != 0)
            call(rdram, ctx, runtime, hook, {0x14u, 1u});
        else
        {
            setReg(ctx, 6, 0x340000u);
            call(rdram, ctx, runtime, hook, {0x14u, g.ld32(0x33E640u)});
        }
        call(rdram, ctx, runtime, 0x1DB638u, {obj});
        const uint64_t found = reg64(ctx, 2);
        setReg(ctx, 5, g.ld32(kOffset));
        if (found != 0)
            call(rdram, ctx, runtime, 0x1DFA30u, {g.ld32(obj + 0x18u), g.ld32(kOffset)});
        const uint32_t s = st();
        const uint32_t m = g.ld32(s + 0x10u);
        const uint32_t handler = g.ld32(kHandlers + (m < 7 ? m : 0u) * 4u);
        setReg(ctx, 3, handler);
        call(rdram, ctx, runtime, handler, {obj, s, kHandlers});
        break;
    }
    case 1:
        call(rdram, ctx, runtime, 0x1EE978u, {obj});
        break;
    case 2:
    case 3:
    {
        const uint32_t s = st();
        setReg(ctx, 2, s);
        call(rdram, ctx, runtime, mode == 2 ? 0x1EEDF0u : 0x15C300u, {g.ld32(s + 0x18u)});
        break;
    }
    default:
    {
        const uint32_t hookArg = g.ld32(0x730FC8u);
        const uint32_t o = g.ld32(st() + 0x18u);
        const uint32_t cls = g.ld32(o);
        const uint32_t fn = g.ld32(cls + 0xCu);
        setReg(ctx, 2, cls);
        setReg(ctx, 3, fn);
        setReg(ctx, 5, hookArg);
        setReg(ctx, 6, obj);
        setReg(ctx, 7, o);
        setReg(ctx, 4, o + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(cls + 8u)))));
        call(rdram, ctx, runtime, fn);
        break;
    }
    }
    retVoid(ctx);
}
