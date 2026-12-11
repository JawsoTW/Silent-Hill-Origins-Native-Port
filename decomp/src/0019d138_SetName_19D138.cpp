// 0x19D138 SetName_19D138(name): frees the name copy 0x339080 (OperatorDelete 0x2022E0) and, for a name that is not
// empty and does not start with '\', keeps a copy of it (DuplicateString 0x206D58) with the extension 0x69A4E0
// (compared from each '.', strcasecmp 0x317258) cut off; a copy left empty is freed again. Then 0x339084 = 1 when
// both 0x33907C and the copy are set and differ (strcasecmp), else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D138, SetName_19D138, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    constexpr uint32_t kOther = 0x33907Cu, kCopy = 0x339080u, kChanged = 0x339084u, kExtension = 0x69A4E0u;
    uint32_t v0 = call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(kCopy)});
    g.st32(kCopy, 0);
    if (name != 0)
    {
        v0 = call(rdram, ctx, runtime, 0x312AE0u, {name});
        if (v0 != 0)
        {
            v0 = 0x5C;
            const int8_t first = static_cast<int8_t>(g.ld8(name));
            if (first != 0 && first != '\\')
            {
                uint32_t at = call(rdram, ctx, runtime, 0x206D58u, {name, 0});
                g.st32(kCopy, at);
                for (;;)
                {
                    const int8_t c = static_cast<int8_t>(g.ld8(at));
                    if (c == 0)
                    {
                        v0 = 0x2E;
                        break;
                    }
                    if (c == '.' && call(rdram, ctx, runtime, 0x317258u, {at, kExtension}) == 0)
                    {
                        g.st8(at, 0);
                        const uint32_t copy = g.ld32(kCopy);
                        v0 = static_cast<uint32_t>(static_cast<int8_t>(g.ld8(copy)));
                        if (v0 == 0)
                        {
                            v0 = call(rdram, ctx, runtime, 0x2022E0u, {copy});
                            g.st32(kCopy, 0);
                        }
                        break;
                    }
                    ++at;
                }
            }
        }
    }
    setReg(ctx, 2, v0);
    const uint32_t other = g.ld32(kOther);
    g.st32(kChanged, 0);
    setReg(ctx, 4, other);
    if (other == 0)
        return retVoid(ctx);
    const uint32_t copy = g.ld32(kCopy);
    setReg(ctx, 5, copy);
    if (copy == 0)
        return retVoid(ctx);
    if (call(rdram, ctx, runtime, 0x317258u) != 0)
        g.st32(kChanged, 1);
    ret(ctx, 1u);
}
