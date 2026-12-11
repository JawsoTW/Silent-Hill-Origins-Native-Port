// 0x18A4E8 SaveTree_18A4E8(obj): v0 = 0x26 when the name obj+8 is empty. Otherwise it finds the save tree's branch
// for the word 0x338AD0 (FindOrCreate_6B4144 (0x1F48D0), FindOrAddByName (0x1F4F58)(root, it, 1); v0 = 0 when there
// is none), then the node for obj's name under it (FindOrAddByName(branch, obj+8, 1)), clears it (DeleteListItems
// (0x1F4B28)), stores the count obj+0x28 as 0x698E40 (Call1F5080Mode2Ref (0x1F4BE0)), and for each entry of the
// list obj+0x28 {count, head, tail; nodes {entry, next, prev}} makes a child keyed 0x10000, 1, 2 ...
// (FindInTreeOrCreate (0x1F4FD0)(node, key, 1)) holding the entry's name (Call1F5080Mode7_1F4C80 (0x1F4C80)(child,
// 0x698E48, entry)), its item count +0x24 (as 0x698E50) and each item of its list +0x24 as a 0x30-byte record
// (32 bytes copied, then +0x24 / +0x28 / the float +0x2C / +0x30; Call1F50E8Mode8 (0x1F4CF8)(child, index, &record,
// 0x30)). v0 = the last call's result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18A4E8, SaveTree_18A4E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xD0);
    const uint32_t record = frame.at(0);
    if (g.ld8(obj + 8) == 0)
        return ret(ctx, 0x26);
    g.st32(record + 0x2C, 0x26);
    g.st32(record + 0x20, 0);
    g.st32(record + 0x24, 0);
    g.st32(record + 0x28, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {record, 0, 0x20});
    const uint32_t root = call(rdram, ctx, runtime, 0x1F48D0u);
    const uint32_t branch = call(rdram, ctx, runtime, 0x1F4F58u, {root, g.ld32(0x338AD0u), 1});
    if (branch == 0)
        return ret(ctx, 0);
    const uint32_t node = call(rdram, ctx, runtime, 0x1F4F58u, {branch, obj + 8, 1});
    call(rdram, ctx, runtime, 0x1F4B28u, {node});
    uint32_t last = call(rdram, ctx, runtime, 0x1F4BE0u, {node, 0x698E40u, g.ld32(obj + 0x28)});
    uint32_t key = 0x10000;
    for (uint32_t link = g.ld32(obj + 0x2C); link != 0; link = g.ld32(link + 4))
    {
        const uint32_t entry = g.ld32(link);
        const uint32_t child = call(rdram, ctx, runtime, 0x1F4FD0u, {node, key, 1});
        call(rdram, ctx, runtime, 0x1F4C80u, {child, 0x698E48u, entry});
        const uint32_t nextKey = key + 1;
        last = call(rdram, ctx, runtime, 0x1F4BE0u, {child, 0x698E50u, g.ld32(entry + 0x24)});
        uint32_t index = 0;
        for (uint32_t item = g.ld32(entry + 0x28); item != 0; item = g.ld32(item + 4))
        {
            const uint32_t data = g.ld32(item);
            const uint64_t w0 = g.ldu64(data), w1 = g.ldu64(data + 8);
            const uint64_t w2 = g.ldu64(data + 0x10), w3 = g.ldu64(data + 0x18);
            g.stu64(record, w0);
            g.stu64(record + 8, w1);
            g.stu64(record + 0x10, w2);
            g.stu64(record + 0x18, w3);
            g.st32(record + 0x20, g.ld32(data + 0x24));
            g.st32(record + 0x24, g.ld32(data + 0x28));
            ctx->f[0] = g.ldf(data + 0x2C);
            g.stf(record + 0x28, ctx->f[0]);
            g.st32(record + 0x2C, g.ld32(data + 0x30));
            setReg(ctx, 8, data);
            setReg64(ctx, 9, w3);
            last = call(rdram, ctx, runtime, 0x1F4CF8u, {child, index, record, 0x30});
            ++index;
        }
        key = nextKey;
    }
    ret(ctx, last);
}
