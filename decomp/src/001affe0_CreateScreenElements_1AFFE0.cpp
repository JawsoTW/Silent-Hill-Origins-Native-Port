// 0x1AFFE0 CreateScreenElements_1AFFE0(owner, tag, extra): reads the tags after tag (ParseTagStep_1972E8, until it
// says the end) and makes one element for each that names a kind in the table of names at 0x69C068: "button",
// "textbox", "image", ... "flauros" (Alloc_2023C0(size, 2), then the kind's constructor(element, tag, owner, extra)).
// Returns 0 when one of the tags is another "screen" (the table's first name), else 1; tag 0 returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AFFE0, CreateScreenElements_1AFFE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), tag = arg(ctx, 1), extra = arg(ctx, 2);
    const Frame frame(ctx, 0x60);
    struct Kind { uint32_t size, construct; };
    static const Kind kKinds[26] = { // in the order of names 1..26
        {0x2D0u, 0x1B5448u}, {0x270u, 0x1C44C8u}, {0x290u, 0x1B93D0u}, {0x460u, 0x1BECE8u}, {0x3A0u, 0x1BA040u},
        {0x300u, 0x1B7160u}, {0x290u, 0x1B9B78u}, {0x2E0u, 0x1C19F0u}, {0x410u, 0x1C48B0u}, {0x2E0u, 0x1C5008u},
        {0x300u, 0x1C3EA8u}, {0x340u, 0x1B8330u}, {0x380u, 0x1B5080u}, {0x880u, 0x1C2830u}, {0x2B0u, 0x1B6068u},
        {0x3F0u, 0x1C5250u}, {0x290u, 0x1CACE8u}, {0x2A0u, 0x1CD870u}, {0x300u, 0x1CDD00u}, {0x3E0u, 0x1CB168u},
        {0x2A0u, 0x1C8058u}, {0x300u, 0x1C6CB0u}, {0x2C0u, 0x1CC850u}, {0x2A0u, 0x1CF220u}, {0x2C0u, 0x1C78D0u},
        {0x430u, 0x1C8720u}};
    const uint32_t names = 0x69C068u;
    auto isNamed = [&](uint32_t i) { return call(rdram, ctx, runtime, 0x1979A8u, {tag, g.ld32(names + 4 * i)}) != 0; };
    uint32_t ok = 1;
    if (tag != 0)
    {
        while (call(rdram, ctx, runtime, 0x1972E8u, {tag}) == 0)
        {
            if (isNamed(0))
                ok = 0;
            for (uint32_t i = 1; i <= 26; ++i)
            {
                if (!isNamed(i))
                    continue;
                const Kind &kind = kKinds[i - 1];
                const uint32_t element = call(rdram, ctx, runtime, 0x2023C0u, {kind.size, 2});
                call(rdram, ctx, runtime, kind.construct, {element, tag, owner, extra});
            }
        }
    }
    ret(ctx, ok);
}
