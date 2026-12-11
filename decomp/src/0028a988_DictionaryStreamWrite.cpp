// 0x28A988 DictionaryStreamWrite(object, stream, dictionary): writes the object's base part (0x2896E8, a0-a2 as
// given), its entry count +0xB4 (4 bytes, 0x24D6A8), then the callback 0x28BCA8(entry, object, &{stream, arg}) for
// each 0x110-byte entry of +0xB0. With a dictionary, arg is the dictionary. Without one the object's arrays are
// gathered first as in 0x28ACE8 (0x28B6D8 with 0x28BAE0 counts, a count * 4 list from *(0x7310D0), 0x28B6D8 with
// 0x28BB50 fills it; on an allocation failure the error {0x190, 0x24A120(0x80000013, count * 4)} goes to 0x24A068
// and 0 is returned), the list count is written (0x249E08) and each array (0x28D930); arg is then &list, and
// afterwards each array is released (0x28D0D0) and the list freed (*(0x730FC8 + 0x10C)) when it has any.
// Returns the object, or 0 when a write fails (the list is not freed then, as in the game).
// (The game unrolls the array loop by four; the count is compared unsigned.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28A988, DictionaryStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // {stream, arg} at +0, the list at +0x10, the error at +0x20, counts +0x30/34/38
    constexpr uint32_t kRw = 0x730FC8u, kFlags = 0x30190u, kEntryCallback = 0x28BCA8u;
    const uint32_t object = arg(ctx, 0), stream = arg(ctx, 1), dictionary = arg(ctx, 2);
    const uint32_t context = stackFrame.at(0), list = stackFrame.at(0x10), error = stackFrame.at(0x20);
    const uint32_t entryCount = stackFrame.at(0x30), arrayCount = stackFrame.at(0x34);
    const uint32_t listCount = stackFrame.at(0x38);

    // the callback over every 0x110-byte entry of +0xB0
    auto writeEntries = [&](uint32_t callbackArg) {
        g.st32(context + 4u, callbackArg);
        const uint32_t data = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(object + 0xB0u)});
        const uint32_t span = g.ld32(object + 0xB4u) * 0x110u;
        setReg(ctx, 5, span); // the game's mult leaves it in a1
        for (uint32_t entry = data; entry != data + span; entry += 0x110u)
            call(rdram, ctx, runtime, kEntryCallback, {entry, object, context});
    };

    if (call(rdram, ctx, runtime, 0x2896E8u) == 0)
        return ret(ctx, 0);
    g.st32(entryCount, g.ld32(object + 0xB4u));
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, entryCount, 4}) == 0)
        return ret(ctx, 0);
    g.st32(context, stream);
    if (dictionary != 0)
    {
        writeEntries(dictionary);
        return ret(ctx, object);
    }

    g.st32(arrayCount, 0);
    call(rdram, ctx, runtime, 0x28B6D8u, {object, 0x28BAE0u, arrayCount});
    if (const uint32_t count = g.ld32(arrayCount); count != 0)
    {
        const uint32_t arrays = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {count << 2, kFlags});
        g.st32(list, arrays);
        if (arrays == 0)
        {
            g.st32(error, 0x190u);
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, g.ld32(arrayCount) << 2}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
    }
    else
        g.st32(list, 0);
    g.st32(list + 4u, 0);
    call(rdram, ctx, runtime, 0x28B6D8u, {object, 0x28BB50u, list});

    const uint32_t arrays = g.ld32(list + 4u);
    g.st32(listCount, arrays);
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, listCount, 4}) == 0)
        return ret(ctx, 0);
    for (uint32_t i = 0; i < arrays; ++i)
    {
        if (call(rdram, ctx, runtime, 0x28D930u, {g.ld32(g.ld32(list) + i * 4u), stream}) == 0)
            return ret(ctx, 0);
    }

    writeEntries(list);
    if (g.ld32(list + 4u) != 0)
    {
        for (uint32_t i = 0; i < g.ld32(list + 4u); ++i)
            call(rdram, ctx, runtime, 0x28D0D0u, {g.ld32(g.ld32(list) + i * 4u)});
        call(rdram, ctx, runtime, g.ld32(kRw + 0x10Cu), {g.ld32(list)});
    }
    return ret(ctx, object);
}
