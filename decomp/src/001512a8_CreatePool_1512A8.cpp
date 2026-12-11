// 0x1512A8 CreatePool_1512A8(): once (the word 0x3384FC holds it): a 0x28A4-byte object (func_2023C0 (0x2023C0)(0x28A4,
// 2)) set up by func_150A60 (0x150A60); its free list at +0x288C {head, count, ?, ?, capacity +0x10, +0x14} gets 32
// 12-byte nodes {?, next +4, prev +8} pushed in front. Returns the count (or the existing object).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1512A8, CreatePool_1512A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    // The game keeps s0-s2 and ra in its 0x40-byte frame and reloads them at the end; done the same way here, so a
    // callee that writes into that frame has the same effect.
    const Frame frame(ctx, 0x40);
    const struct { int reg; uint32_t off; } kSaved[] = {{18, 0x10}, {16, 0x30}, {17, 0x20}};
    for (const auto &saved : kSaved)
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[saved.reg], 16);
        g.st64(frame.at(saved.off), q[0]);
        g.st64(frame.at(saved.off + 8), q[1]);
    }
    g.st64(frame.at(0), reg64(ctx, 31));
    const auto restore = [&] {
        for (const auto &saved : kSaved)
        {
            const uint64_t q[2] = {g.ld64(frame.at(saved.off)), g.ld64(frame.at(saved.off + 8))};
            std::memcpy(&ctx->r[saved.reg], q, 16);
        }
    };
    if (const uint32_t existing = g.ld32(0x3384FCu); existing != 0)
    {
        restore();
        return ret(ctx, existing);
    }
    call(rdram, ctx, runtime, 0x2023C0u, {0x28A4, 2});
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x150A60u);
    const uint32_t pool = reg(ctx, 2), list = pool + 0x288C;
    g.st32(0x3384FCu, pool);
    g.st32(list + 0x14, 32);
    g.st32(list + 0x10, 32);
    uint64_t made = 0;
    uint32_t count;
    do
    {
        call(rdram, ctx, runtime, 0x2023C0u, {0xC, 2});
        const uint32_t node = reg(ctx, 2);
        g.st32(node + 4, 0);
        g.st32(node + 8, 0);
        if (const uint32_t head = g.ld32(list); head != 0)
            g.st32(head + 8, node);
        const uint32_t head = g.ld32(list);
        ++made;
        g.st32(node + 8, 0);
        g.st32(node + 4, head);
        g.st32(list, node);
        count = g.ld32(list + 4) + 1;
        g.st32(list + 4, count);
    } while (made < sext(g.ld32(list + 0x10)));
    restore();
    ret(ctx, count);
}
