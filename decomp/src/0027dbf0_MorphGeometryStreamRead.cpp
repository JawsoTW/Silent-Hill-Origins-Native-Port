// 0x27DBF0 MorphGeometryStreamRead(stream, length, geometry): the delta morph plugin's geometry stream reader (the
// data 0x27E608 MorphApplyDeltaTargets blends). Reads the target count (0x249EF8) and makes the geometry's morph
// data for it (0x27E1F0; at the plugin offset gp-0x7810: count +0, 0x40-byte targets +4). Then per target:
//   a name: its length, and that many bytes (0x24D518) into a block from RwEngineInstance +0x108 (hint 0x30122) at
//   +4, or 0 for none;
//   four words: flags +8, lock mode +0xC, the run-length list's byte count +0x14 and the vertex count +0x18; the
//   list's bytes (+0x10, a block of their own);
//   with vertices, one block (+0x1C) for the deltas the flags ask for, read into it in turn: positions (flag 2,
//   12 bytes a vertex, reals, +0x20), normals (0x10, 12, reals, +0x24), prelit colours (8, 4, bytes, +0x28) and
//   texture coordinates (4, 8, reals, +0x2C); else +0x1C = 0;
//   the bounding sphere (4 reals, +0x30), and the target's geometry (+0) = geometry.
// A failed read gives 0; a failed allocation also reports error 0x80000013 with its size (0x24A120 / 0x24A068, the
// record on the stack, code 0x122). Returns the stream.
// a2 / a3 are left as the game leaves them at the delta block's allocation (fake callees in the kit hash them).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27DBF0, MorphGeometryStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xF0); // the game's stack frame: read words +0 / +0x40 / +0x44, error records +0x10 .. +0x34
    constexpr uint32_t kEngine = 0x730FC8u, kReadInt = 0x249EF8u, kReadReal = 0x249EA8u, kReadBytes = 0x24D518u;
    const uint32_t stream = arg(ctx, 0), geometry = arg(ctx, 2);
    const uint32_t gp = reg(ctx, 28);
    auto at = [&](uint32_t offset) { return stackFrame.at(offset); };
    auto alloc = [&](uint32_t size) { return call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {size, 0x30122u}); };
    // a failed allocation: error 0x80000013 with its size, set through the record at `record`; the read gives 0
    auto allocFailed = [&](uint32_t record, uint32_t size) {
        g.st32(at(record), 0x122u);
        g.st32(at(record + 4u), call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size}));
        call(rdram, ctx, runtime, 0x24A068u, {at(record)});
        return ret(ctx, 0);
    };

    if (call(rdram, ctx, runtime, kReadInt, {stream, at(0x40), 4}) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x27E1F0u, {geometry, g.ld32(at(0x40))});
    const uint32_t morph = g.ld32(geometry + g.ld32(gp - 0x7810u));
    if (g.ld32(morph) == 0)
        return ret(ctx, stream);
    g.st32(at(0x48), 0);
    uint32_t index = 0;
    do
    {
        const uint32_t target = g.ld32(morph + 4u) + g.ld32(at(0x48));
        // the name
        if (call(rdram, ctx, runtime, kReadInt, {stream, at(0x44), 4}) == 0)
            return ret(ctx, 0);
        const uint32_t nameLength = g.ld32(at(0x44));
        if (nameLength != 0)
        {
            const uint32_t name = alloc(nameLength);
            g.st32(target + 4u, name);
            if (name == 0)
                return allocFailed(0x10u, g.ld32(at(0x44)));
            if (call(rdram, ctx, runtime, kReadBytes, {stream, name, g.ld32(at(0x44))}) == 0)
                return ret(ctx, 0);
        }
        else
            g.st32(target + 4u, 0);

        // flags, lock mode, the run-length list and the vertex count
        if (call(rdram, ctx, runtime, kReadInt, {stream, at(0), 0x10u}) == 0)
            return ret(ctx, 0);
        g.st32(target + 8u, g.ld32(at(0)));
        g.st32(target + 0xCu, g.ld32(at(4)));
        const uint32_t runBytes = g.ld32(at(8));
        g.st32(target + 0x14u, runBytes);
        g.st32(target + 0x18u, g.ld32(at(0xC)));
        const uint32_t runs = alloc(runBytes);
        g.st32(target + 0x10u, runs);
        if (runs == 0)
            return allocFailed(0x20u, runBytes);
        if (call(rdram, ctx, runtime, kReadBytes, {stream, runs, runBytes}) == 0)
            return ret(ctx, 0);

        // the deltas
        const uint32_t vertices = g.ld32(target + 0x18u);
        if (vertices == 0)
            g.st32(target + 0x1Cu, 0);
        else
        {
            const uint32_t flags = g.ld32(target + 8u);
            uint32_t stride = (flags & 2u) ? 12u : 0u;
            if (flags & 0x10u)
                stride += 12u;
            if (flags & 8u)
                stride += 4u;
            if (flags & 4u)
                stride += 8u;
            const uint32_t size = stride * vertices;
            setReg(ctx, 6, flags & 4u);
            setReg(ctx, 7, flags & 0x10u);
            uint32_t block = alloc(size);
            g.st32(target + 0x1Cu, block);
            if (block == 0)
                return allocFailed(0x30u, size);
            // read `bytes` into the block as reals or bytes and remember where at `field`
            auto part = [&](uint32_t fn, uint32_t bytes, uint32_t field, bool advance) {
                if (call(rdram, ctx, runtime, fn, {stream, block, bytes}) == 0)
                    return false;
                g.st32(target + field, block);
                if (advance)
                    block += bytes;
                return true;
            };
            if ((g.ld32(target + 8u) & 2u) && !part(kReadReal, g.ld32(target + 0x18u) * 12u, 0x20u, true))
                return ret(ctx, 0);
            if ((g.ld32(target + 8u) & 0x10u) && !part(kReadReal, g.ld32(target + 0x18u) * 12u, 0x24u, true))
                return ret(ctx, 0);
            if ((g.ld32(target + 8u) & 8u) && !part(kReadBytes, g.ld32(target + 0x18u) * 4u, 0x28u, true))
                return ret(ctx, 0);
            if ((g.ld32(target + 8u) & 4u) && !part(kReadReal, g.ld32(target + 0x18u) * 8u, 0x2Cu, false))
                return ret(ctx, 0);
        }

        // the bounding sphere
        if (call(rdram, ctx, runtime, kReadReal, {stream, target + 0x30u, 0x10u}) == 0)
            return ret(ctx, 0);
        ++index;
        g.st32(target, geometry);
        g.st32(at(0x48), g.ld32(at(0x48)) + 0x40u);
    } while (index < g.ld32(morph));
    return ret(ctx, stream);
}
