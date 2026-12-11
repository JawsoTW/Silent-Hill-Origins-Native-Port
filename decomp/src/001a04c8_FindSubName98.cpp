// 0x1A04C8 FindSubName98(obj, prefix, nth, i): in 0x98-byte entry i (-1 = the current one, obj+0x80C; table =
// obj+0x804 {count, ?, entries}) the sub-entries (count +0x6C, 0xDC bytes each at +0x84) whose name, up to its first
// '.' (strchr) or whole (strlen), matches *prefix (strncmp; no prefix or an empty pointer matches all): returns the
// nth one's name, or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A04C8, FindSubName98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTable = 0x804, kCurrent = 0x80C, kEntrySize = 0x98, kSubCount = 0x6C, kSubs = 0x84, kSubSize = 0xDC;
    const uint32_t obj = arg(ctx, 0);
    const uint64_t prefix = reg64(ctx, 5), nth = reg64(ctx, 6);
    uint64_t i64 = reg64(ctx, 7);
    if (i64 == ~0ull)
    {
        i64 = sext(g.ld32(obj + kCurrent));
    }
    const uint32_t off = static_cast<uint32_t>(i64) * kEntrySize;
    setReg(ctx, 7, off);
    uint32_t table = g.ld32(obj + kTable);
    if (static_cast<int32_t>(g.ld32(g.ld32(table + 8u) + off + kSubCount)) <= 0)
        return ret(ctx, 0);
    uint64_t matches = 0;
    for (int32_t k = 0;;)
    {
        const uint32_t sub = g.ld32(g.ld32(table + 8u) + off + kSubs) + static_cast<uint32_t>(k) * kSubSize;
        setReg(ctx, 4, sub);
        setReg(ctx, 5, 0x2E);
        call(rdram, ctx, runtime, 0x3126DCu);
        uint32_t len;
        if (reg64(ctx, 2) != 0)
            len = reg(ctx, 2) - sub;
        else
        {
            setReg(ctx, 2, 0u - sub);
            setReg(ctx, 4, sub);
            call(rdram, ctx, runtime, 0x312AE0u);
            len = reg(ctx, 2);
        }
        setReg(ctx, 2, len);
        bool match = true;
        if (prefix != 0)
        {
            const uint32_t p = g.ld32(static_cast<uint32_t>(prefix));
            setReg(ctx, 5, p);
            setReg(ctx, 6, len);
            if (p != 0)
            {
                setReg(ctx, 4, sub);
                call(rdram, ctx, runtime, 0x312DE0u);
                match = reg64(ctx, 2) == 0;
            }
        }
        if (match)
        {
            if (matches == nth)
                return ret(ctx, sub);
            ++matches;
        }
        table = g.ld32(obj + kTable);
        ++k;
        if (!(k < static_cast<int32_t>(g.ld32(g.ld32(table + 8u) + off + kSubCount))))
            return ret(ctx, 0);
    }
}
