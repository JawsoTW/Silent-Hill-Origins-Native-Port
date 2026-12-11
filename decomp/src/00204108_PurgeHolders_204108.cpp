// 0x204108 PurgeHolders(force): after DestroyHolders, frees every holder in the static holder list (0x702CE0:
// count, head, tail, list vtable; set up on first use with atexit 0x2047D0, flag 0x702CF0) that is not kept (+0x24)
// and, unless forced, has no users (+0x1C): its destructor 0x203758, its buffer (+4), every record of its own list
// (+0xC, unlinked one by one from the head) and the holder itself. Passes repeat until one frees nothing. Then
// walks the list to its end. Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x204108, PurgeHolders, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t force = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const int saves[9][2] = {{21, 0x40}, {30, 0x10}, {20, 0x50}, {23, 0x20}, {16, 0x90},
                             {17, 0x80}, {18, 0x70}, {19, 0x60}, {22, 0x30}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t list = 0x702CE0u, ready = 0x702CF0u;
    const auto setUp = [&]() {
        g.st32(list + 0xCu, 0x696A30u); // the list's vtable
        g.st32(ready, 1u);
        g.st32(list, 0u);
        g.st32(list + 4u, 0u);
        g.st32(list + 8u, 0u);
        call(rdram, ctx, runtime, 0x314EB8u, {0x2047D0u}); // atexit
    };
    call(rdram, ctx, runtime, 0x2043B0u, {force}); // DestroyHolders
    bool freed;
    do
    {
        freed = false;
        if (g.ld32(ready) == 0)
            setUp();
        for (uint32_t link = g.ld32(list + 4u); link != 0;)
        {
            const uint32_t holder = g.ld32(link);
            link = g.ld32(link + 4u);
            if (g.ld32(holder + 0x24u) != 0) // kept
                continue;
            if (force == 0 && static_cast<int32_t>(g.ld32(holder + 0x1Cu)) > 0) // in use
                continue;
            freed = true;
            if (holder == 0)
                continue;
            call(rdram, ctx, runtime, 0x203758u, {holder});
            call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(holder + 4u)}); // OperatorDelete
            const uint32_t records = holder + 0xCu; // count, head, tail, vtable
            g.st32(records + 0xCu, 0x696A48u);
            while (g.ld32(records + 4u) != 0)
            {
                const uint32_t r = g.ld32(records + 4u);
                const uint32_t prev = g.ld32(r + 8u), next = g.ld32(r + 4u);
                if (prev == 0)
                    g.st32(records + 4u, next);
                else
                    g.st32(prev + 4u, next);
                const uint32_t next2 = g.ld32(r + 4u), prev2 = g.ld32(r + 8u);
                if (next2 == 0)
                    g.st32(records + 8u, prev2);
                else
                    g.st32(next2 + 8u, prev2);
                call(rdram, ctx, runtime, 0x2022E0u, {r});
                g.st32(records, g.ld32(records) - 1u);
            }
            call(rdram, ctx, runtime, 0x2022E0u, {holder});
        }
    } while (freed);
    if (g.ld32(ready) == 0)
    {
        setReg(ctx, 5, list);
        setUp();
    }
    for (uint32_t at = g.ld32(list + 4u); at != 0;)
        at = g.ld32(at + 4u);
    ret(ctx, 0u);
}
