// 0x2A4AF0 PackItemsIntoPages (out, pages, list): list (0x88 bytes, copied to the stack first: +0 items of 0x60 bytes, +4 group sizes, +0x1C item
// ids, +0x7C group count) is packed group by group into up to four 0x1000-byte pages (items at +0, ids at +0xF00), at most
// 40 items a page; a group that does not fit starts the next page. out+0x10 = pages used, out[0..] = each page's first
// item number. Items are moved 16 bytes at a time with lq/sq (addresses rounded down to 16)
#include "decomp_d.h"

PS2X_DECOMP(0x2A4AF0, PackItemsIntoPages, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x150);
    const uint32_t out = arg(ctx, 0), pages = arg(ctx, 1), src = arg(ctx, 2);
    const uint32_t list = frame.at(0), counts = frame.at(0x90);
    for (uint32_t o = 0; o < 0x88; o += 8)
        g.stu64(list + o, g.ldu64(src + o));
    for (uint32_t i = 0; i < 4; ++i)
        g.st32(counts + i * 4, 0);
    uint32_t page = 0, group = 0, item = 0;
    if (g.ld32(list + 0x7C) == 0)
    {
        g.st32(out + 0x10, 0);
        ret(ctx, 0);
        return;
    }
    g.st32(frame.at(0xA0), counts);
    g.st32(frame.at(0xB0), counts);
    for (;;)
    {
        const uint32_t next = page + 1;
        uint32_t slot = 0;
        g.st32(frame.at(0xB4), next);
        if (group != g.ld32(list + 0x7C))
        {
            const uint32_t total = counts + page * 4;
            if (g.ld32(total) + g.ld32(g.ld32(list + 4) + group * 4) < 41)
            {
                const uint32_t groups = g.ld32(list + 0x7C);
                for (;;)
                {
                    for (uint32_t k = 0; k != g.ld32(g.ld32(list + 4) + group * 4); ++k, ++item, ++slot)
                    {
                        const uint32_t from = g.ld32(list) + item * 0x60, to = pages + (page << 12) + slot * 0x60;
                        for (uint32_t o = 0; o < 0x60; o += 0x20)
                        {
                            const uint32_t a = (from + o) & ~15u, b = (from + o + 0x10) & ~15u;
                            const uint64_t a0 = g.ldu64(a), a1 = g.ldu64(a + 8), b0 = g.ldu64(b), b1 = g.ldu64(b + 8);
                            const uint32_t c = (to + o) & ~15u, d = (to + o + 0x10) & ~15u;
                            g.stu64(c, a0);
                            g.stu64(c + 8, a1);
                            g.stu64(d, b0);
                            g.stu64(d + 8, b1);
                        }
                        g.st32(pages + 0xF00 + (page << 12) + slot * 4, g.ld32(g.ld32(list + 0x1C) + item * 4));
                    }
                    const uint32_t sizes = g.ld32(list + 4);
                    const uint32_t sum = g.ld32(total) + g.ld32(sizes + group * 4);
                    ++group;
                    g.st32(total, sum);
                    if (group == groups || !(sum + g.ld32(sizes + group * 4) < 41))
                        break;
                }
            }
        }
        page = next;
        if (group == g.ld32(list + 0x7C) || page == 4)
            break;
    }
    g.st32(out + 0x10, page);
    uint32_t first = 0, last = 0;
    for (uint32_t i = 0;;)
    {
        g.st32(out + i * 4, first);
        last = g.ld32(counts + i * 4);
        ++i;
        first += last;
        if (i == g.ld32(out + 0x10))
            break;
    }
    ret(ctx, last);
}
