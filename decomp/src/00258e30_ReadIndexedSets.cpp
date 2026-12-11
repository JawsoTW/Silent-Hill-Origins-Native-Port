// 0x258E30 ReadIndexedSets(stream, ctxA, ctxB): reads a 12-byte header {id, count (u16 used), n} with 0x249EF8(stream,
// buf, size); allocates 0x2586E8(count*16 + 16, + n*2 when 0x258C50(ctxA)) and fills {id, count, the engine's
// counter (u16 at 0x730FC8 + word 0x6B41A8, then bumped), n, 0} plus count 12-byte entries after it: each read as an
// 8-byte chunk {words, key}: {u16 data pointer, words, 0x2581A0(ctxB, key)}; when 0x258C50(ctxA), the chunk's
// words follow in pieces of up to 256 and their low halves are stored as u16s. Returns the block, or 0 when a read
// fails (the block is then left as it is) or the allocation fails.
// 0x4D0-byte frame: header at +0, chunk at +0x10, word buffer at +0x20, the arguments at +0x420/+0x424/+0x428, ra at
// +0x430, fp at +0x440, s7..s0 at +0x450..+0x4C0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x258E30, ReadIndexedSets, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    Frame f(ctx, 0x4D0);
    const uint32_t sp = f.at(0);
    const uint32_t stream = arg(ctx, 0), ctxA = arg(ctx, 1), ctxB = arg(ctx, 2);
    g.st32(sp + 0x424u, ctxA);
    g.st32(sp + 0x428u, ctxB);
    g.st32(sp + 0x420u, stream);
    uint64_t s[18]; // s0-s7, then fp
    std::memcpy(s, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(s + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x4C0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x4C8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x440u), s[16]);
    g.st64(f.at(0x448u), s[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x430u), ra);
    uint64_t v1 = 0;
    bool v1Set = false; // v1 as the original leaves it (else what the last callee left)
    const auto finish = [&](uint64_t v0) {
        std::memcpy(&ctx->r[16], s, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], s + 16, 2 * sizeof(uint64_t));
        if (v1Set)
            setReg64(ctx, 3, v1);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, v0);
        retVoid(ctx);
    };
    const auto read = [&](uint32_t buf, uint32_t size) {
        call(rdram, ctx, runtime, 0x249EF8u, {g.ld32(sp + 0x420u), buf, size});
        v1Set = false;
        return reg64(ctx, 2) != 0;
    };
    if (!read(sp, 0xCu))
    {
        finish(0);
        return;
    }
    uint32_t size = (g.ld32(sp + 4u) << 4) + 0x10u;
    call(rdram, ctx, runtime, 0x258C50u, {g.ld32(sp + 0x424u)});
    v1Set = false;
    if (reg64(ctx, 2) != 0)
        size += g.ld32(sp + 8u) << 1;
    setReg(ctx, 16, size);
    call(rdram, ctx, runtime, 0x2586E8u, {size});
    v1Set = false;
    const uint64_t block64 = reg64(ctx, 2);
    const uint32_t block = static_cast<uint32_t>(block64);
    if (block64 == 0)
    {
        finish(0);
        return;
    }
    const uint32_t count = g.ld32(sp + 4u);
    g.st32(block, g.ld32(sp));
    uint32_t entry = block + 0x10u;
    uint32_t data = entry + count * 0xCu;
    g.st16(block + 4u, g.ld16(sp + 4u));
    const auto counter = [&]() { return g.ld32(0x6B41A8u) + 0x730FC8u; };
    g.st16(block + 6u, g.ld16(counter()));
    g.st32(block + 0xCu, 0);
    g.st32(block + 8u, g.ld32(sp + 8u));
    {
        const uint32_t at = counter();
        g.st16(at, static_cast<uint16_t>(g.ld16(at) + 1u));
        v1 = sx(at);
        v1Set = true;
    }
    setReg64(ctx, 23, block64);
    for (uint32_t left = g.ld16(block + 4u); left != 0; --left)
    {
        setReg(ctx, 22, left - 1u);
        setReg(ctx, 21, entry);
        setReg(ctx, 20, data);
        if (!read(sp + 0x10u, 8u))
        {
            finish(0);
            return;
        }
        g.st32(entry + 4u, g.ld32(sp + 0x10u));
        call(rdram, ctx, runtime, 0x2581A0u, {g.ld32(sp + 0x428u), g.ld32(sp + 0x14u)});
        const uint32_t key = reg(ctx, 2);
        g.st32(entry, data);
        g.st32(entry + 8u, key);
        call(rdram, ctx, runtime, 0x258C50u, {g.ld32(sp + 0x424u)});
        v1Set = false;
        if (reg64(ctx, 2) != 0)
        {
            uint32_t words = g.ld32(entry + 4u);
            setReg(ctx, 30, 0x100u);
            while (words != 0)
            {
                const uint32_t piece = words < 0x101u ? words : 0x100u;
                setReg(ctx, 19, piece);
                words -= piece;
                setReg(ctx, 18, words);
                if (!read(sp + 0x20u, piece << 2))
                {
                    finish(0);
                    return;
                }
                for (uint32_t k = 0; k < piece; ++k)
                {
                    g.st16(data, g.ld16(sp + 0x20u + k * 4u));
                    data += 2u;
                }
                v1 = 0; // the copy loop's last count
                v1Set = true;
            }
        }
        entry += 0xCu;
    }
    finish(block64);
}
