// 0x2027B8 InitSmallAllocator(pool, base, size): sets up a small-block pool over [base, base + size) through a heap
// kept on the stack (InitHeapBlock 0x21BD90, HeapAllocLast 0x21BE38, HeapAllocFirst 0x21BDA8, HeapTotal 0x21BFA8).
// Sizes 0-64 fall in classes (rounded up to 4, past 16 up to 16): +0x14 maps each size to its class record
// (+0x10, 0x1C bytes: two links, the largest size, 0x200 / that size, three zero words), +0x1C counts the classes.
// The rest of the heap goes in 0x208-byte pages: +0x20 page records (+0xC, 8 bytes each), and those whose
// 0x200-byte block came from the heap are linked from +0x18. Returns the pool.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2027B8, InitSmallAllocator, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), base = arg(ctx, 1), size = arg(ctx, 2);
    const Frame frame(ctx, 0x60);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t heap = frame.at(0);
    const auto sizeClass = [](uint32_t n) {
        uint32_t c = (n + 3u) & ~3u;
        if (static_cast<int32_t>(c) >= 0x11)
            c = (c + 0xFu) & ~0xFu;
        return c;
    };
    const auto setLoHi = [&](int64_t product) {
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
    };
    // div: PS2RECOMP-QUIRK: by 0 gives lo = dividend < 0 ? 1 : -1 and hi = dividend, and the game's break 7 goes to
    // handleBreak and the game keeps going; on the PS2 the break traps first.
    const auto divide = [&](int32_t a, int32_t b) {
        int32_t q, r;
        if (b == 0)
            q = a < 0 ? 1 : -1, r = a;
        else if (b == -1 && a == INT32_MIN)
            q = a, r = 0;
        else
            q = a / b, r = a % b;
        ctx->lo = sext(static_cast<uint32_t>(q));
        ctx->hi = sext(static_cast<uint32_t>(r));
        if (b == 0)
            runtime->handleBreak(rdram, ctx);
        return q;
    };

    call(rdram, ctx, runtime, 0x21BD90u, {heap, base, size});
    g.st32(pool + 8u, size);
    g.st32(pool + 0u, base);
    g.st32(pool + 4u, base + size);
    call(rdram, ctx, runtime, 0x21BE38u, {heap, 0x104u});
    g.st32(pool + 0x14u, static_cast<uint32_t>(reg64(ctx, 2)));

    // count the classes
    g.st32(pool + 0x1Cu, 0);
    uint32_t prev = 0, cls = 0;
    for (uint32_t n = 0; n <= 64; ++n)
    {
        cls = sizeClass(n);
        if (cls != prev)
            g.st32(pool + 0x1Cu, g.ld32(pool + 0x1Cu) + 1u);
        prev = cls;
    }
    const int64_t bytes = static_cast<int64_t>(static_cast<int32_t>(g.ld32(pool + 0x1Cu))) * 0x1C;
    setLoHi(bytes);
    setReg64(ctx, 6, ~uint64_t{3}); // a2 = -4
    setReg(ctx, 7, cls);            // a3: the last class
    call(rdram, ctx, runtime, 0x21BE38u, {heap, static_cast<uint32_t>(bytes)});
    g.st32(pool + 0x10u, static_cast<uint32_t>(reg64(ctx, 2)));

    // map each size to its class record (the record before the first for size 0); the record keeps the largest size
    g.st32(pool + 0x1Cu, 0);
    prev = 0;
    uint32_t slot = 0;
    for (uint32_t n = 0; n <= 64; ++n)
    {
        cls = sizeClass(n);
        if (cls != prev)
            g.st32(pool + 0x1Cu, g.ld32(pool + 0x1Cu) + 1u);
        const int64_t off = static_cast<int64_t>(static_cast<int32_t>(g.ld32(pool + 0x1Cu))) * 0x1C;
        setLoHi(off);
        g.st32(g.ld32(pool + 0x14u) + n * 4u, g.ld32(pool + 0x10u) + static_cast<uint32_t>(off) - 0x1Cu);
        slot = n * 4u + g.ld32(pool + 0x14u);
        g.st32(g.ld32(slot) + 8u, n);
        prev = cls;
    }
    setReg64(ctx, 8, 0x1C);
    setReg64(ctx, 9, ~uint64_t{15});
    setReg64(ctx, 10, ~uint64_t{3});
    setReg(ctx, 4, slot);
    setReg(ctx, 5, slot);
    setReg(ctx, 6, cls);
    setReg(ctx, 7, cls);

    // the class records
    if (static_cast<int32_t>(g.ld32(pool + 0x1Cu)) > 0)
    {
        uint32_t off = 0, k = 0;
        int32_t q = 0;
        do
        {
            ++k;
            const uint32_t rec = g.ld32(pool + 0x10u) + off;
            g.st32(rec, 0);
            g.st32(g.ld32(pool + 0x10u) + off + 4u, 0);
            const uint32_t r = g.ld32(pool + 0x10u) + off;
            q = divide(0x200, static_cast<int32_t>(g.ld32(r + 8u)));
            g.st32(r + 0xCu, static_cast<uint32_t>(q));
            g.st32(g.ld32(pool + 0x10u) + off + 0x10u, 0);
            g.st32(g.ld32(pool + 0x10u) + off + 0x14u, 0);
            g.st32(g.ld32(pool + 0x10u) + off + 0x18u, 0);
            off += 0x1Cu;
        } while (static_cast<int32_t>(k) < static_cast<int32_t>(g.ld32(pool + 0x1Cu)));
        setReg(ctx, 4, static_cast<uint32_t>(q));
        setReg(ctx, 5, off);
        setReg(ctx, 6, 0x200);
        setReg(ctx, 7, 0);
    }

    // the pages
    call(rdram, ctx, runtime, 0x21BFA8u, {heap});
    const int32_t pages = divide(static_cast<int32_t>(static_cast<uint32_t>(reg64(ctx, 2)) - 0xFu), 0x208);
    g.st32(pool + 0x20u, static_cast<uint32_t>(pages));
    call(rdram, ctx, runtime, 0x21BE38u, {heap, static_cast<uint32_t>(pages) << 3});
    uint32_t page = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(pool + 0xCu, page);
    g.st32(pool + 0x18u, 0);
    if (static_cast<int32_t>(g.ld32(pool + 0x20u)) > 0)
    {
        int32_t k = 0;
        do
        {
            g.st32(page, 0);
            g.st32(page + 4u, 0);
            call(rdram, ctx, runtime, 0x21BDA8u, {heap, 0x200u});
            if (reg64(ctx, 2) != 0)
            {
                g.st32(page, g.ld32(pool + 0x18u));
                g.st32(pool + 0x18u, page);
            }
            ++k;
            page += 8u;
        } while (k < static_cast<int32_t>(g.ld32(pool + 0x20u)));
    }
    ret(ctx, pool);
}
