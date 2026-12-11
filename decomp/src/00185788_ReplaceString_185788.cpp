// 0x185788 ReplaceString(str, pos, n1, src, n2): std::string::replace on the game's string ({text}, with the rep
// {length, capacity, refs, flag} 0x10 bytes before the text). Replaces n = min(length - pos, n1) characters at pos
// with n2 from src and clears the flag. When the rep is shared, too small or more than twice as big as needed
// (capacity a power of two from 16 for the new length + 1), a new rep is made the way CloneStringRep (0x185580)
// makes one (Malloc with the out-of-memory retry, or the free lists at 0x338290 refilled through 0x1095F0), the
// three parts are copied in (MemCopy 0x1D7F70) and the old rep released (Free 0x315218 or back to its free list
// when no one else holds it). Else the tail moves in place (memmove 0x3123F8) and src is copied in. Returns str.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x185788, ReplaceString, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t str = arg(ctx, 0), pos = arg(ctx, 1), n1 = arg(ctx, 2), src = arg(ctx, 3), n2 = arg(ctx, 4);
    const Frame frame(ctx, 0xC0);
    const uint32_t count = frame.at(0);
    const int saves[10][2] = {{17, 0xA0}, {19, 0x80}, {20, 0x70}, {30, 0x30}, {16, 0xB0},
                              {18, 0x90}, {21, 0x60}, {22, 0x50}, {23, 0x40}, {31, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, str);
    };
    const auto callAt = [&](uint32_t fn) { return call(rdram, ctx, runtime, fn, {}); };
    const auto args = [&](std::initializer_list<uint32_t> v) {
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    constexpr uint32_t kMalloc = 0x3151C8u, kOomHandler = 0x33828Cu, kFreeLists = 0x338290u, kMemCopy = 0x1D7F70u;

    g.st32(frame.at(4), src);
    const uint32_t text = g.ld32(str);
    const uint32_t length = g.ld32(text - 0x10u);
    g.st32(text - 4u, 0u);
    const uint32_t n = length - pos < n1 ? length - pos : n1;
    const uint32_t newLength = length - n + n2;
    const uint32_t rep = g.ld32(str) - 0x10u;
    setReg(ctx, 7, 0u);
    setReg(ctx, 5, newLength + 1u);
    bool fresh = true;
    if (g.ld32(rep + 8u) < 2u) // not shared: keep it unless too small or too big
    {
        const uint32_t capacity = g.ld32(rep + 4u);
        if (!(capacity < newLength + 1u))
            fresh = ((newLength + 1u > 15u ? newLength + 1u : 16u) << 1) < capacity;
    }
    if (fresh)
        setReg(ctx, 7, 1u);
    else
    {
        // in place: the tail moves, then src goes in
        const uint32_t data = g.ld32(str);
        const uint32_t tail = length - (pos + n);
        if (tail != 0)
        {
            args({data + pos + n2, data + pos + n, tail});
            callAt(0x3123F8u); // memmove
        }
        if (n2 != 0)
        {
            args({g.ld32(str) + pos, src, n2});
            callAt(kMemCopy);
        }
        g.st32(g.ld32(str) - 0x10u, newLength);
        return finish();
    }

    uint32_t capacity = 16;
    while (capacity < newLength + 1u)
        capacity <<= 1;
    const uint32_t bytes = capacity + 0x10u;
    uint32_t block;
    if (bytes > 0x80u)
    {
        setReg(ctx, 4, bytes);
        block = callAt(kMalloc);
        while (block == 0)
        {
            uint32_t handler = g.ld32(kOomHandler);
            setReg(ctx, 4, 0x681878u);
            if (handler == 0)
            {
                setReg(ctx, 5, 0x6985A0u);
                const uint32_t out = callAt(0x299248u); // OstreamPutCString
                setReg(ctx, 4, out);
                callAt(0x299850u); // OstreamEndl
                setReg(ctx, 4, 1u);
                handler = callAt(0x1F6980u); // Run1F6858Then1F63A0 (exit)
            }
            call(rdram, ctx, runtime, handler, {});
            setReg(ctx, 4, bytes);
            block = callAt(kMalloc);
        }
    }
    else
    {
        const uint32_t size = (capacity + 0x17u) & ~7u;
        const uint32_t list = kFreeLists + ((size >> 3) - 1u) * 4u;
        setReg(ctx, 5, list);
        block = g.ld32(list);
        if (block != 0)
            g.st32(list, g.ld32(block));
        else
        {
            g.st32(count, 20u);
            setReg(ctx, 4, size);
            setReg(ctx, 5, count);
            const uint32_t chunk = callAt(0x1095F0u);
            const uint32_t got = g.ld32(count);
            if (got != 1u)
            {
                uint32_t at = chunk + size;
                g.st32(list, at);
                for (uint32_t k = 1; k != got - 1u; ++k, at += size)
                    g.st32(at, at + size);
                g.st32(at, 0u);
            }
            block = chunk;
        }
    }

    g.st32(block + 4u, capacity);
    g.st32(block + 8u, 1u);
    const uint32_t fresher = block + 0x10u;
    g.st32(block + 0xCu, 0u);
    if (pos != 0)
    {
        args({fresher, g.ld32(str), pos});
        callAt(kMemCopy);
    }
    const uint32_t tail = length - (pos + n);
    if (tail != 0)
    {
        args({fresher + pos + n2, g.ld32(str) + pos + n, tail});
        callAt(kMemCopy);
    }
    if (n2 != 0)
    {
        args({fresher + pos, src, n2});
        callAt(kMemCopy);
    }
    // the old rep: one holder less, freed when none is left
    const uint32_t old = g.ld32(str) - 0x10u;
    const uint32_t refs = g.ld32(old + 8u) - 1u;
    g.st32(old + 8u, refs);
    if (refs == 0)
    {
        const uint32_t oldCapacity = g.ld32(old + 4u);
        if (oldCapacity + 0x10u > 0x80u)
        {
            setReg(ctx, 4, old);
            callAt(0x315218u); // Free
        }
        else
        {
            const uint32_t list = kFreeLists + (((oldCapacity + 0x17u) >> 3) - 1u) * 4u;
            g.st32(old, g.ld32(list));
            g.st32(list, old);
        }
    }
    g.st32(str, fresher);
    g.st32(fresher - 0x10u, newLength);
    finish();
}
