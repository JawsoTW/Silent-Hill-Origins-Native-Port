// 0x2EEC58 ReadSharedEntry(stream, out): reads a 0x20-byte entry header from stream (0x24D518(stream, header,
// 0x20); 0 when that fails). When the group 0x686290 has a current member (GetField14 0x2EE880) and that holds an
// entry with this header (FindInList2EEB08), *out = it and it gains a reference (IncrementChild40 0x2EF6E0).
// Otherwise *out = a new entry (CreateStreamEntry 0x2EF588(header, 1, 2, &count, 0) with f12 = 1, the count a
// zeroed word of the frame; 0 when it cannot be made) with two transform keys (SetTransformKey 0x2F0158(entry,
// first, 0, transform) at time 0 and (entry, first + key size, first) at time 1, first = entry +0x10, key size =
// its class (+0) +8) from an identity matrix (flags +0xC |= 0x20003) on the stack. Returns stream, or 0 when *out
// ends up 0. The game keeps a second copy of the "new entry" code (frame +0x60 matrix, +0xA4 count) for when the
// group has no current member.
// 0x130-byte frame: the header +0, the matrices +0x20 / +0x60, the counts +0xA0 / +0xA4, ra +0xB0, s5..s0
// +0xC0..+0x110, f20 +0x120.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EEC58, ReadSharedEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = reg(ctx, 4), out = reg(ctx, 5); // s5, s4
    Frame f(ctx, 0x130);
    const uint32_t sp = f.at(0);
    uint64_t saved[12]; // s0-s5
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const int slotOf[6] = {0x110, 0x100, 0xF0, 0xE0, 0xD0, 0xC0}; // s0..s5
    for (int i = 0; i < 6; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0xB0u, ra);
    const float f20 = ctx->f[20];
    g.stf(sp + 0x120u, f20);
    const auto finish = [&](uint32_t result) {
        ctx->f[20] = g.ldf(sp + 0x120u);
        std::memcpy(&ctx->r[16], saved, sizeof saved);
        setReg64(ctx, 31, ra);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg(ctx, 2); };
    const uint32_t header = sp;

    setReg(ctx, 4, stream);
    setReg(ctx, 5, header);
    setReg(ctx, 6, 0x20);
    if (fn(0x24D518u) == 0)
        return finish(0);
    setReg(ctx, 4, 0x686290u);
    const uint32_t current = fn(0x2EE880u);
    uint32_t matrix = sp + 0x60u, counter = sp + 0xA4u; // (the second copy)
    if (current != 0)
    {
        setReg(ctx, 4, current);
        setReg(ctx, 5, header);
        const uint32_t found = fn(0x2EEB08u);
        g.st32(out, found);
        if (found != 0)
        {
            setReg(ctx, 4, found);
            call(rdram, ctx, runtime, 0x2EF6E0u);
            return finish(g.ld32(out) != 0 ? stream : 0u);
        }
        matrix = sp + 0x20u;
        counter = sp + 0xA0u;
    }
    // a new entry
    ctx->f[12] = 1.0f; // 1
    g.st32(counter, 0);
    setReg(ctx, 4, header);
    setReg(ctx, 5, 1);
    setReg(ctx, 6, 2);
    setReg(ctx, 7, counter);
    setReg(ctx, 8, 0);
    const uint32_t entry = fn(0x2EF588u); // s2
    if (entry != 0)
    {
        const uint32_t first = g.ld32(entry + 0x10u);                 // s1
        const uint32_t second = first + g.ld32(g.ld32(entry) + 8u);   // s0
        ctx->f[20] = 1.0f;
        const uint32_t flags = g.ld32(matrix + 0xCu) | 0x20003u;
        g.stf(matrix + 0x28u, ctx->f[20]);
        g.stf(matrix + 0x14u, ctx->f[20]);
        g.st32(matrix + 0xCu, flags);
        g.stf(matrix, ctx->f[20]);
        for (const uint32_t zero : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u, 0x30u})
            g.st32(matrix + zero, 0);
        setReg(ctx, 4, entry);
        ctx->f[12] = 0.0f;
        setReg(ctx, 5, first);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, matrix);
        call(rdram, ctx, runtime, 0x2F0158u);
        setReg(ctx, 5, second);
        setReg(ctx, 6, first);
        ctx->f[12] = ctx->f[20];
        setReg(ctx, 7, matrix);
        setReg(ctx, 4, entry);
        call(rdram, ctx, runtime, 0x2F0158u);
    }
    g.st32(out, entry);
    finish(g.ld32(out) != 0 ? stream : 0u);
}
