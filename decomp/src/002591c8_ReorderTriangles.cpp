// 0x2591C8 ReorderTriangles(mesh): rewrites the mesh's triangle list (+0 indices, 16 bits, +4 the count) in passes so
// that within a pass no two triangles share a vertex. A bitmap of (the indices or'ed together + 0x1F) / 8 bytes and a
// copy of the list come from the allocator at 0x7310D0 (hint 0x10502); without them nothing changes (the bitmap is
// still freed). Each pass clears the bitmap, then takes in order every copied triangle not yet taken (taken ones are
// 0xFFFF, 0xFFFF, 0xFFFF) none of whose vertices is marked: its vertices are marked, it is written out and marked
// taken. Passes repeat until every triangle is out (count / 3 of them). Both blocks are freed with 0x7310D4.
// Returns mesh. 0x90-byte frame: ra +0, s7..s0 +0x10..+0x80. Reached only through a pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2591C8, ReorderTriangles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t meshReg = reg64(ctx, 4);
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    uint64_t saved[16]; // s0-s7
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[8] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u, 0x10u}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp, reg64(ctx, 31));
    const uint32_t mesh = static_cast<uint32_t>(meshReg), heap = 0x730FC8u;
    const uint32_t count = g.ld32(mesh + 4u), triangles = count / 3u;
    uint32_t out = g.ld32(mesh);
    uint32_t all = 0, seen = 0;
    for (; seen < count; ++seen)
        all |= g.ld16(out + seen * 2u);
    const uint32_t bitmapBytes = all + 0x1Fu;
    const auto release = [&](uint32_t block) {
        setReg(ctx, 4, block);
        call(rdram, ctx, runtime, g.ld32(heap + 0x10Cu));
    };
    setReg(ctx, 4, bitmapBytes >> 3);
    setReg(ctx, 5, 0x10502u);
    setReg(ctx, 6, count);
    setReg(ctx, 7, seen);
    call(rdram, ctx, runtime, g.ld32(heap + 0x108u));
    const uint32_t bitmap = reg(ctx, 2);
    if (bitmap != 0)
    {
        const uint32_t listBytes = g.ld32(mesh + 4u) << 1;
        setReg(ctx, 4, listBytes);
        setReg(ctx, 5, 0x10502u);
        call(rdram, ctx, runtime, g.ld32(heap + 0x108u));
        const uint32_t copy = reg(ctx, 2);
        if (copy == 0)
            setReg(ctx, 6, listBytes);
        else
        {
            setReg(ctx, 4, copy);
            setReg(ctx, 5, out);
            setReg(ctx, 6, listBytes);
            call(rdram, ctx, runtime, 0x1D7F70u);
            if (triangles != 0)
            {
                // the temporaries the last pass leaves (seen again at the release call)
                uint64_t a2 = 0, a3 = reg64(ctx, 7), t0 = reg64(ctx, 8), t1 = reg64(ctx, 9), t2 = reg64(ctx, 10);
                uint32_t written = 0;
                do
                {
                    for (uint32_t i = 0; i < (bitmapBytes >> 3); ++i)
                        g.st8(bitmap + i, 0);
                    for (uint32_t t = 0; t < triangles; ++t)
                    {
                        const uint32_t tri = copy + t * 6u;
                        const uint32_t i0 = g.ld16(tri), i1 = g.ld16(tri + 2u), i2 = g.ld16(tri + 4u);
                        a2 = i2;
                        if ((i0 & i1 & i2) == 0xFFFFu)
                            continue;
                        const uint32_t word0 = bitmap + (i0 >> 5) * 4u, bit0 = 1u << (i0 & 0x1Fu);
                        const uint32_t old0 = g.ld32(word0);
                        t2 = 1;
                        t0 = sext(bit0);
                        t1 = sext(word0);
                        a3 = sext(old0);
                        if ((old0 & bit0) != 0)
                            continue;
                        if ((g.ld32(bitmap + (i1 >> 5) * 4u) & (1u << (i1 & 0x1Fu))) != 0)
                            continue;
                        if ((g.ld32(bitmap + (i2 >> 5) * 4u) & (1u << (i2 & 0x1Fu))) != 0)
                            continue;
                        g.st32(word0, old0 | bit0);
                        ++written;
                        for (uint32_t k = 1; k < 3u; ++k)
                        {
                            const uint32_t v = g.ld16(tri + k * 2u), word = bitmap + (v >> 5) * 4u;
                            g.st32(word, g.ld32(word) | (1u << (v & 0x1Fu)));
                        }
                        for (uint32_t k = 0; k < 3u; ++k)
                        {
                            g.st16(out, g.ld16(tri + k * 2u));
                            out += 2u;
                        }
                        g.st16(tri + 4u, 0xFFFF);
                        g.st16(tri + 2u, 0xFFFF);
                        g.st16(tri, 0xFFFF);
                    }
                } while (written < triangles);
                setReg(ctx, 5, copy + triangles * 6u);
                setReg64(ctx, 6, a2);
                setReg64(ctx, 7, a3);
                setReg64(ctx, 8, t0);
                setReg64(ctx, 9, t1);
                setReg64(ctx, 10, t2);
                setReg(ctx, 11, triangles);
            }
            release(copy);
        }
        release(bitmap);
    }
    setReg64(ctx, 2, meshReg);
    for (int i = 0; i < 8; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
