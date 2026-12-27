// 0x2A4DB8 FeedRowsToVu0Programs(a, keys2, counts, blocks, indices, keys, slot t2, lane t3, scale f12): feeds
// rows from the scratchpad to the VU0 programs, for the two entries of slot t2. Each 12-byte argument (blocks: 20
// bytes, four block starts then the block count) is copied to the stack first. For entry i (0, 1): idx =
// indices->+0[slot * 2 + i] (-1: skipped), key = keys->+0[slot * 2 + i]; the block is the last one whose start is
// <= key (searched down from the count); the six floats at lane t3 of row key - start (rows 0x60 apart in the
// block, blocks 0x1000 apart from 0x70000000) times the scale go to vf2 / vf3 (x y z, w left from the stack). Then
// keys2->+0[idx] picks the block and row again: n = counts->+0[idx] rows from there, each with its word from the
// list at block +0xF00 + row * 4 (put in vi1-vi4 in turn), go through the programs in a pipeline: 0x0 and 0x10
// start it, 0x48 / 0x80 / 0xB8 / 0xF0 take one row each (the row loads after the call, in vf4 / vf11 / vf18 / vf25
// on), then a tail by n (1: 0x128 + 0x138, 2: 0x198 + 0x1D0, 3 or more: the last row and the next two or three
// programs by n & 3).
// 
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE, and the vnop waits for it (see
// RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2x_work_12409.h" // port 12409
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2A4DB8, FeedRowsToVu0Programs, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), keys2 = arg(ctx, 1), counts = arg(ctx, 2), blocks = arg(ctx, 3);
    const uint32_t indices = arg(ctx, 4), keys = arg(ctx, 5), slot = arg(ctx, 6), lane = arg(ctx, 7);
    const float scale = ctx->f[12];
    const Frame frame(ctx, 0x1B0);
    auto at = [&](uint32_t o) { return frame.at(o); };
    // the copies: a +0x00, keys2 +0x10, counts +0x20, blocks +0x30 (20 bytes), indices +0x50, keys +0x60
    auto copy12 = [&](uint32_t to, uint32_t from) {
        g.st64(at(to), g.ldu64(from));
        g.st32(at(to + 8), g.ld32(from + 8));
    };
    copy12(0x00, a);
    copy12(0x10, keys2);
    copy12(0x20, counts);
    g.st64(at(0x30), g.ldu64(blocks));
    g.st64(at(0x38), g.ldu64(blocks + 8));
    g.st32(at(0x40), g.ld32(blocks + 0x10));
    copy12(0x50, indices);
    copy12(0x60, keys);
    const uint32_t SCRATCH = ps2x_work_12409::collisionWorkBlock(); // port 12409: where PackAndPlace packed (was the scratchpad 0x70000000)
    auto start = [&](uint32_t block) { return g.ld32(at(0x30) + 4 * block); }; // block -1 reads the word before
    // the last block whose start is <= *key (the key read again at each step), or -1
    auto findBlock = [&](auto key) {
        uint32_t block = g.ld32(at(0x40)) - 1;
        while (block != 0xFFFFFFFFu && static_cast<int32_t>(key()) < static_cast<int32_t>(start(block)))
            --block;
        return block;
    };
    auto quad = [&](uint32_t p) {
        p &= ~0xFu;
        return _mm_castsi128_ps(_mm_setr_epi32(static_cast<int>(g.ld32(p)), static_cast<int>(g.ld32(p + 4)),
                                               static_cast<int>(g.ld32(p + 8)), static_cast<int>(g.ld32(p + 12))));
    };
    auto runVU0 = [&](uint32_t program) {
        ctx->vu0_tpc = program;
        runtime->executeVU0Microprogram(rdram, ctx, program);
    };
    auto loadRow = [&](uint32_t row, int vf) {
        for (int k = 0; k < 6; ++k)
            ctx->vu0_vf[vf + k] = quad(row + 0x10 * k);
    };
    for (uint32_t i = 0; i != 2; ++i)
    {
        const uint32_t idx = g.ld32(g.ld32(at(0x50)) + slot * 8 + i * 4);
        if (idx == 0xFFFFFFFFu)
            continue;
        const uint32_t key = g.ld32(g.ld32(at(0x60)) + slot * 8 + i * 4);
        const uint32_t block = findBlock([&] { return key; });
        const uint32_t row = SCRATCH + (block << 12) + (key - start(block)) * 0x60 + lane * 4;
        static const uint32_t kOut[6] = {0x80, 0x84, 0x88, 0x90, 0x94, 0x98};
        for (int k = 0; k < 6; ++k)
        {
            ctx->f[k & 1 ? 0 : 1] = FPU_MUL_S(g.ldf(row + 0x10 * k), scale); // (denormal products come out 0)
            g.stf(at(kOut[k]), ctx->f[k & 1 ? 0 : 1]);
        }
        const uint32_t keyAt = g.ld32(at(0x10)) + idx * 4;
        const uint32_t block2 = findBlock([&] { return g.ld32(keyAt); });
        const uint32_t row2 = g.ld32(keyAt) - start(block2);
        const uint32_t n = g.ld32(g.ld32(at(0x20)) + idx * 4);
        const uint32_t base = SCRATCH + (block2 << 12);
        g.st32(at(0xA4), n);
        g.st32(at(0xA8), n);
        g.st32(at(0x74), n);
        g.st32(at(0xA0), base + row2 * 4 + 0xF00); // the row words
        g.st32(at(0x70), base + row2 * 0x60);      // the rows
        // (the game copies these again before it uses them)
        g.st64(at(0xB0), g.ld64(at(0x00)));
        g.st32(at(0xB8), g.ld32(at(0x08)));
        for (uint32_t o = 0; o < 0x20; o += 8)
            g.st64(at(0xC0 + o), g.ld64(at(0x80 + o)));
        g.st64(at(0xE0), g.ld64(at(0xA0)));
        g.st32(at(0xE8), g.ld32(at(0xA8)));
        g.st64(at(0x120), g.ld64(at(0x70)));
        uint32_t word = g.ld32(at(0xE0)), rows = g.ld32(at(0x120));
        const uint32_t end = word + n * 4;
        ctx->vu0_vf[2] = quad(at(0xC0));
        ctx->vu0_vf[3] = quad(at(0xD0));
        // one pipeline step: start a program, then load the next row and its word for the one after
        auto step = [&](uint32_t program, int vf, int vi) {
            runVU0(program);
            const uint32_t w = g.ld32(word);
            word += 4;
            loadRow(rows, vf);
            ctx->vi[vi] = static_cast<uint16_t>(w);
            rows += 0x60;
        };
        if (word != end)
        {
            ctx->vi[1] = static_cast<uint16_t>(g.ld32(word));
            word += 4;
            if (word != end)
            {
                step(0x0, 4, 2);
                if (word != end)
                    step(0x10, 11, 3);
            }
        }
        static const struct { uint32_t program; int vf, vi; } kCycle[4] = {{0x48, 18, 4}, {0x80, 25, 1}, {0xB8, 4, 2}, {0xF0, 11, 3}};
        for (int c = 0; word != end; c = (c + 1) & 3)
            step(kCycle[c].program, kCycle[c].vf, kCycle[c].vi);
        // the tail: the last row and the programs still to run
        auto tail = [&](uint32_t first, int vf, std::initializer_list<uint32_t> then) {
            runVU0(first);
            loadRow(rows, vf);
            for (const uint32_t p : then)
                runVU0(p);
        };
        const int32_t count = static_cast<int32_t>(n);
        if (count == 1)
            tail(0x128, 4, {0x138});
        else if (count == 2)
            tail(0x198, 11, {0x1D0});
        else if (count >= 3)
            switch (count & 3)
            {
            case 0: tail(0x80, 25, {0xB8, 0xF0}); break;
            case 1: tail(0xB8, 4, {0xF0, 0x48}); break;
            case 2: tail(0xF0, 11, {0x48, 0x80}); break;
            default: tail(0x48, 18, {0x80, 0xB8}); break;
            }
    }
    retVoid(ctx);
}
