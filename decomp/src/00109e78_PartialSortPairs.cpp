// 0x109E78 PartialSortPairs(first, middle, last): std::partial_sort on 8-byte pairs keyed by their first
// word (unsigned): makes a heap of first .. middle (MakeHeapPairs (0x109B60)), swaps every later pair with a smaller
// key into the top and sifts it down (the adjust-heap and push-heap steps written out here), then sorts the heap
// (SortHeapPairs (0x109CE8)(first, middle)); returns what that returned
#include "ps2x_decomp.h"

PS2X_DECOMP(0x109E78, PartialSortPairs, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t firstWhole = reg64(ctx, 4), middleWhole = reg64(ctx, 5);
    const uint32_t first = arg(ctx, 0), middle = arg(ctx, 1), last = arg(ctx, 2);
    const Frame frame(ctx, 0x70);
    const uint32_t tmp = frame.at(0), value = frame.at(0x20);
    auto key = [&](int32_t i) { return g.ld32(first + static_cast<uint32_t>(i) * 8); };
    auto at = [&](int32_t i) { return first + static_cast<uint32_t>(i) * 8; };
    setReg64(ctx, 6, 0);
    setReg64(ctx, 7, 0);
    call(rdram, ctx, runtime, 0x109B60u);
    const int32_t len = static_cast<int32_t>(middle - first) >> 3;
    if (static_cast<uint64_t>(sext(middle)) < static_cast<uint64_t>(sext(last)))
    {
        // registers the game leaves set for the last call
        setReg(ctx, 8, first);
        setReg(ctx, 10, middle - first);
    }
    uint32_t i = middle;
    for (; i < last; i += 8)
    {
        setReg(ctx, 9, i + 8);
        if (!(g.ld32(i) < g.ld32(first)))
            continue;
        g.stu64(tmp, g.ldu64(i));
        g.stu64(i, g.ldu64(first));
        g.stu64(frame.at(0x10), g.ldu64(tmp));
        // sift the hole at the top down to a leaf
        int32_t hole = 0, child = 2;
        while (child < len)
        {
            child -= key(child) < key(child - 1) ? 1 : 0;
            g.stu64(at(hole), g.ldu64(at(child)));
            hole = child;
            child = 2 * (hole + 1);
        }
        if (child == len)
        {
            g.stu64(at(hole), g.ldu64(at(child - 1)));
            hole = child - 1;
        }
        // then push the saved pair back up
        g.stu64(value, g.ldu64(frame.at(0x10)));
        int32_t parent = (hole - 1) / 2;
        while (hole > 0 && key(parent) < g.ld32(value))
        {
            g.stu64(at(hole), g.ldu64(at(parent)));
            hole = parent;
            parent = (hole - 1) / 2;
        }
        g.stu64(at(hole), g.ldu64(value));
    }
    setReg64(ctx, 4, firstWhole);
    setReg64(ctx, 5, middleWhole);
    call(rdram, ctx, runtime, 0x109CE8u);
    retVoid(ctx);
}
