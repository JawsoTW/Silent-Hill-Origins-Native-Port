// 0x28ACE8 DictionaryStreamSize(object, dictionary): the stream size of the object: 0x2896C8(object) + 0x10, plus
// what the callback 0x28BCD0(entry, object, &sum) adds for each 0x110-byte entry of +0xB0 (count +0xB4).
// Without a dictionary it first gathers the object's arrays: 0x28B6D8(object, 0x28BAE0, &count) counts them, a
// count * 4 list is allocated (*(0x7310D0), flags 0x30190; on failure the error {0x190, 0x24A120(0x80000013,
// count * 4)} goes to 0x24A068 and 0 is returned), 0x28B6D8(object, 0x28BB50, &list) fills it, and the size adds
// 0xC + 4 + each array's 0x28D708; the callbacks then get &list, and afterwards each array is released (0x28D0D0)
// and the list freed (*(0x730FC8 + 0x10C)) when it has any.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28ACE8, DictionaryStreamSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xC0); // {sum, arg} at +0, the list {data, count} at +0x10, the error at +0x20, count +0x30
    constexpr uint32_t kRw = 0x730FC8u, kFlags = 0x30190u, kEntryCallback = 0x28BCD0u;
    const uint32_t object = arg(ctx, 0), dictionary = arg(ctx, 1);
    const uint32_t sum = stackFrame.at(0), list = stackFrame.at(0x10), error = stackFrame.at(0x20);
    const uint32_t countAt = stackFrame.at(0x30);

    // the callback over every 0x110-byte entry of +0xB0, adding to the sum at sp + 0
    auto sumEntries = [&](uint32_t callbackArg) {
        g.st32(sum + 4u, callbackArg);
        g.st32(sum, 0);
        const uint32_t data = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(object + 0xB0u)});
        const uint32_t span = g.ld32(object + 0xB4u) * 0x110u;
        setReg(ctx, 5, span); // the game's mult leaves it in a1
        for (uint32_t entry = data; entry != data + span; entry += 0x110u)
            call(rdram, ctx, runtime, kEntryCallback, {entry, object, sum});
        return g.ld32(sum);
    };

    uint32_t size = call(rdram, ctx, runtime, 0x2896C8u, {object}) + 0x10u;
    if (dictionary != 0)
    {
        size += sumEntries(dictionary);
        return ret(ctx, size);
    }

    g.st32(countAt, 0);
    call(rdram, ctx, runtime, 0x28B6D8u, {object, 0x28BAE0u, countAt});
    if (const uint32_t count = g.ld32(countAt); count != 0)
    {
        const uint32_t arrays = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {count << 2, kFlags});
        g.st32(list, arrays);
        if (arrays == 0)
        {
            g.st32(error, 0x190u);
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, g.ld32(countAt) << 2}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
    }
    else
        g.st32(list, 0);
    g.st32(list + 4u, 0);
    call(rdram, ctx, runtime, 0x28B6D8u, {object, 0x28BB50u, list});

    const uint32_t header = size + 0xCu;
    uint32_t arraysSize = 4;
    for (uint32_t i = 0; i < g.ld32(list + 4u); ++i)
        arraysSize += call(rdram, ctx, runtime, 0x28D708u, {g.ld32(g.ld32(list) + i * 4u)});
    size = header + arraysSize;
    size += sumEntries(list);
    if (g.ld32(list + 4u) != 0)
    {
        for (uint32_t i = 0; i < g.ld32(list + 4u); ++i)
            call(rdram, ctx, runtime, 0x28D0D0u, {g.ld32(g.ld32(list) + i * 4u)});
        call(rdram, ctx, runtime, g.ld32(kRw + 0x10Cu), {g.ld32(list)});
    }
    return ret(ctx, size);
}
