// 0x203758 DestroyHolder(holder): a holder's destructor. From the tail of its record list (+0xC: count, head, tail;
// records {object, next, prev}), each record's object is looked up from the head, that record unlinked and freed,
// and the object (if any) destroyed through its vtable (slot +8 / +0xC, deleting). Then the holder's own link is
// taken out of the static holder list (0x702CE0, set up on first use with atexit 0x2047D0, flag 0x702CF0) and
// freed. Returns what the game leaves in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x203758, DestroyHolder, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t holder = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const int saves[8][2] = {{21, 0x40}, {20, 0x50}, {22, 0x30}, {23, 0x20}, {16, 0x90}, {18, 0x70}, {19, 0x60}, {17, 0x80}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    // takes a link {value, next, prev} out of a list {count, head, tail}
    const auto unlink = [&](uint32_t list, uint32_t a) {
        const uint32_t prev = g.ld32(a + 8u), next = g.ld32(a + 4u);
        if (prev == 0)
            g.st32(list + 4u, next);
        else
            g.st32(prev + 4u, next);
        const uint32_t next2 = g.ld32(a + 4u), prev2 = g.ld32(a + 8u);
        if (next2 == 0)
            g.st32(list + 8u, prev2);
        else
            g.st32(next2 + 8u, prev2);
    };

    const uint32_t records = holder + 0xCu, objAt = frame.at(0);
    for (uint32_t r = g.ld32(records + 8u); r != 0;)
    {
        g.st32(objAt, g.ld32(r));
        r = g.ld32(r + 8u); // prev
        uint32_t link = g.ld32(records + 4u);
        while (link != 0 && g.ld32(link) != g.ld32(objAt))
            link = g.ld32(link + 4u);
        setReg(ctx, 6, g.ld32(objAt));
        if (link != 0)
        {
            unlink(records, link);
            call(rdram, ctx, runtime, 0x2022E0u, {link}); // OperatorDelete
            g.st32(records, g.ld32(records) - 1u);
        }
        const uint32_t obj = g.ld32(objAt);
        setReg(ctx, 5, 3u);
        setReg(ctx, 6, obj);
        if (obj != 0)
        {
            const uint32_t vt = g.ld32(obj);
            const uint32_t adj = obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 8u))));
            call(rdram, ctx, runtime, g.ld32(vt + 0xCu), {adj, 3u, obj}); // virtual deleting destructor
        }
    }

    g.st32(frame.at(4), holder);
    const uint32_t list = 0x702CE0u;
    uint32_t v0 = g.ld32(0x702CF0u);
    if (v0 == 0)
    {
        g.st32(0x702CF0u, 1u);
        g.st32(list + 8u, 0u);
        g.st32(list + 0xCu, 0x696A30u); // the list's vtable
        g.st32(list, 0u);
        g.st32(list + 4u, 0u);
        setReg(ctx, 5, list);
        v0 = call(rdram, ctx, runtime, 0x314EB8u, {0x2047D0u}); // atexit
    }
    // the first link (from the head) holding the holder; v0 keeps the last value compared
    uint32_t a = g.ld32(list + 4u);
    if (a == 0)
        return ret(ctx, v0);
    for (;;)
    {
        v0 = g.ld32(a);
        if (v0 == g.ld32(frame.at(4)))
            break;
        a = g.ld32(a + 4u);
        if (a == 0)
            return ret(ctx, v0);
    }
    unlink(list, a);
    call(rdram, ctx, runtime, 0x2022E0u, {a});
    const uint32_t count = g.ld32(list) - 1u;
    g.st32(list, count);
    ret(ctx, count);
}
