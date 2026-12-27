// 0x210B88 MedianCut(cinfo, boxes, count, desired): libjpeg jquant2 median_cut. While there are fewer boxes than
// wanted, picks the box with the most colours (while under half way) or the biggest volume, splits it at the
// middle of its longest scaled side (R x16, G x12, B x8) into the next free box, and updates both (update_box
// 0x210678). Boxes are 0x28 bytes: min / max for each colour (+0 .. +0x14), volume (+0x18) and colour count
// (+0x20) as 64-bit values. Returns the box count.
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804

PS2X_DECOMP(0x210B88, MedianCut, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), boxes = arg(ctx, 1);
    int32_t count = static_cast<int32_t>(arg(ctx, 2));
    const int32_t desired = static_cast<int32_t>(arg(ctx, 3));
    const Frame frame(ctx, 0x60);
    const int saves[5][2] = {{17, 0x40}, {19, 0x20}, {18, 0x30}, {20, 0x10}, {16, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    while (count < desired)
    {
        uint32_t biggest = 0;
        int64_t most = 0;
        uint32_t box = boxes;
        if (desired >= count * 2)
        {
            // find_biggest_color_pop: the most colours among boxes with some volume
            for (int32_t n = count; n > 0; --n, box += 0x28u)
            {
                const int64_t colours = static_cast<int64_t>(g.ld64(box + 0x20u));
                // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) blez tests only the low 32 bits of the 64-bit volume
                if (most < colours && br64(g.ld64(box + 0x18u)) > 0)
                {
                    most = colours;
                    biggest = box;
                }
            }
        }
        else
        {
            // find_biggest_volume
            for (int32_t n = count; n > 0; --n, box += 0x28u)
            {
                const int64_t volume = static_cast<int64_t>(g.ld64(box + 0x18u));
                if (most < volume)
                {
                    most = volume;
                    biggest = box;
                }
            }
        }
        if (biggest == 0)
            break;

        const int64_t product = static_cast<int64_t>(count) * 0x28;
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        const uint32_t split = boxes + static_cast<uint32_t>(product);
        for (uint32_t off : {4u, 0xCu, 0x14u, 0u, 8u, 0x10u})
            g.st32(split + off, g.ld32(biggest + off));
        const int32_t c0min = static_cast<int32_t>(g.ld32(biggest + 0u)), c0max = static_cast<int32_t>(g.ld32(biggest + 4u));
        const int32_t c1min = static_cast<int32_t>(g.ld32(biggest + 8u)), c1max = static_cast<int32_t>(g.ld32(biggest + 0xCu));
        const int32_t c2min = static_cast<int32_t>(g.ld32(biggest + 0x10u)), c2max = static_cast<int32_t>(g.ld32(biggest + 0x14u));
        const int32_t side0 = static_cast<int32_t>(static_cast<uint32_t>(c0max - c0min) << 4);
        const int32_t side1 = static_cast<int32_t>(static_cast<uint32_t>(c1max - c1min) * 12u);
        const int32_t side2 = static_cast<int32_t>(static_cast<uint32_t>(c2max - c2min) << 3);
        int32_t longest = side1, which = 1;
        if (side1 < side0)
        {
            longest = side0;
            which = 0;
        }
        if (longest < side2)
            which = 2;
        const uint32_t maxOff = which == 0 ? 4u : which == 1 ? 0xCu : 0x14u;
        const int32_t lo = which == 0 ? c0min : which == 1 ? c1min : c2min;
        const int32_t hi = which == 0 ? c0max : which == 1 ? c1max : c2max;
        const int32_t middle = static_cast<int32_t>(static_cast<uint32_t>(hi) + static_cast<uint32_t>(lo)) / 2;
        g.st32(biggest + maxOff, static_cast<uint32_t>(middle));
        g.st32(split + maxOff - 4u, static_cast<uint32_t>(middle + 1));

        ++count;
        call(rdram, ctx, runtime, 0x210678u, {cinfo, biggest}); // update_box
        call(rdram, ctx, runtime, 0x210678u, {cinfo, split});
    }
    ret(ctx, static_cast<uint32_t>(count));
}
