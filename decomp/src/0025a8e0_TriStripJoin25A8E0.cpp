// 0x25A8E0 TriStripJoin25A8E0(list, keepWinding) (RenderWare tristrip builder): joins the strips of *list (each
// {+0 u16 indices, +4 count, +0xC next}) into one new strip from the free list (module offset at 0x6B41A8, the alloc
// hook 0x7310E0, hint 0x30502) with an index array of 4 * (sum of counts + 6 per strip) bytes (malloc). The first strip
// is copied; then, again and again, the first remaining strip that starts with the last index is taken (on an odd count
// with keepWinding that index is first doubled), else the first that starts with the index before it (that index goes
// in; on an even count with keepWinding, the start is put in twice, else the count only counts it once), else the head
// strip with a degenerate join (the last index repeated, then its start; once more with an odd count and keepWinding).
// The taken strip is appended whole, its indices are freed (free hook 0x7310D4) and it goes back to the free list
// (0x7310E4) after being unlinked. *list becomes the new strip (next 0). Returns 1, or 0 for an empty list.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x25A8E0, TriStripJoin25A8E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    static const uint32_t kAt[8] = {0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20, 0x10}; // s0-s7
    for (int i = 0; i < 8; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v)
    {
        for (int i = 0; i < 8; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        ret(ctx, v);
    };

    const uint32_t list = reg(ctx, 4);
    const bool keepWinding = reg64(ctx, 5) != 0;
    if (g.ld32(list) == 0)
        return finish(0);
    using namespace rw_engine;
    auto module = [&]() { return g.ld32(0x6B41A8u) + kGlobals; };
    setReg(ctx, 3, kGlobals);
    const uint32_t out = call(rdram, ctx, runtime, g.ld32(kFreeListAlloc), {g.ld32(module() + 4u), 0x30502u});
    g.st32(out + 4u, 0);
    g.st32(out + 8u, 0);
    for (uint32_t s = g.ld32(list); s != 0; s = g.ld32(s + 0xCu))
        g.st32(out + 8u, g.ld32(out + 8u) + 6u + g.ld32(s + 4u));
    g.st32(out, call(rdram, ctx, runtime, g.ld32(kMalloc), {g.ld32(out + 8u) << 2, 0x30502u}));

    // out's index i, read and written as the game does (base and count are re-read every time)
    auto count = [&]() { return g.ld32(out + 4u); };
    auto at = [&](int32_t i) { return g.ld32(out) + (count() << 1) + static_cast<uint32_t>(i * 2); };
    auto append = [&](uint32_t strip) // the whole strip onto the end; a1 / a2 end as the copy loop leaves them
    {
        uint32_t i = 0;
        if (g.ld32(strip + 4u) != 0)
            do
            {
                const uint16_t index = g.ld16(g.ld32(strip) + (i << 1));
                ++i;
                g.st16(g.ld32(out) + (count() << 1), index);
                g.st32(out + 4u, count() + 1u);
                setReg(ctx, 5, index);
            } while (i < g.ld32(strip + 4u));
        setReg(ctx, 6, i);
    };

    uint32_t head = g.ld32(list);
    append(head);
    call(rdram, ctx, runtime, g.ld32(kFree), {g.ld32(head)});
    g.st32(head, 0);
    {
        const uint32_t old = head;
        head = g.ld32(old + 0xCu);
        setReg(ctx, 5, old);
        call(rdram, ctx, runtime, g.ld32(kFreeListFree), {g.ld32(module() + 4u)});
    }
    while (head != 0)
    {
        uint32_t s = head;
        bool found = false;
        // a strip that starts with the last index
        for (; s != 0; s = g.ld32(s + 0xCu))
        {
            const uint32_t n = count();
            setReg(ctx, 5, n & 1u);
            if (g.ld16(at(-1)) == g.ld16(g.ld32(s)))
            {
                if ((n & 1u) != 0 && keepWinding)
                {
                    g.st16(at(0), g.ld16(g.ld32(s)));
                    g.st32(out + 4u, count() + 1u);
                }
                found = true;
                break;
            }
        }
        if (!found) // a strip that starts with the index before the last
            for (s = head; s != 0; s = g.ld32(s + 0xCu))
            {
                const uint32_t n = count();
                setReg(ctx, 5, n & 1u);
                const uint16_t first = g.ld16(g.ld32(s));
                if (g.ld16(at(-2)) == first)
                {
                    g.st16(at(0), first);
                    if ((n & 1u) == 0 && keepWinding)
                    {
                        setReg(ctx, 5, g.ld32(out));
                        g.st16(at(1), g.ld16(g.ld32(s)));
                        g.st32(out + 4u, count() + 2u);
                    }
                    else
                        g.st32(out + 4u, count() + 1u);
                    found = true;
                    break;
                }
            }
        if (!found) // the head strip, joined with degenerate triangles
        {
            s = head;
            const bool three = (count() & 1u) != 0 && keepWinding;
            g.st16(at(0), g.ld16(at(-1)));
            g.st16(at(1), g.ld16(g.ld32(head)));
            if (three)
                g.st16(at(2), g.ld16(g.ld32(head)));
            setReg(ctx, 5, g.ld32(out));
            g.st32(out + 4u, count() + (three ? 3u : 2u));
        }
        append(s);
        call(rdram, ctx, runtime, g.ld32(kFree), {g.ld32(s)});
        g.st32(s, 0);
        if (s == head)
        {
            head = g.ld32(head + 0xCu);
            setReg(ctx, 5, s);
            call(rdram, ctx, runtime, g.ld32(kFreeListFree), {g.ld32(module() + 4u)});
        }
        else
        {
            const uint32_t next = g.ld32(s + 0xCu);
            uint32_t prev = head;
            if (g.ld32(prev + 0xCu) != s)
                do
                    prev = g.ld32(prev + 0xCu);
                while (g.ld32(prev + 0xCu) != s);
            g.st32(prev + 0xCu, next);
            setReg(ctx, 5, s);
            call(rdram, ctx, runtime, g.ld32(kFreeListFree), {g.ld32(module() + 4u)});
        }
    }
    g.st32(list, out);
    g.st32(out + 0xCu, 0);
    finish(1);
}
