// 0x205A10 LoadNamedItem(name): the item of that name in the static item set (GetStatic_735570, FindItemByName);
// when there is none the file is read whole (LoadFileToBuffer(name, &size, 0)) and, when that worked, a new 0x40-byte
// stream item is made (0x2023C0(0x40, 2), SetHandler28To6A3EB8; vtable +0x28 = 0x6A3F00, +0x34 = 1, the buffer at
// +0x2C / +0x38, its size at +0x30 / +0x3C), a memory stream opened on it (NewStreamObject24DAB8(3, 1, item+0x38))
// and the item read from it (0x204E10(item, name, stream)). An item left without a result (+0x20 = 0) is
// destroyed (virtual deleting destructor: vtable +8 delta, +0xC function, (item + delta, 3)). Returns what the last
// call or load leaves (the found item, 0 when the file was not read).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x205A10, LoadNamedItem, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const uint32_t sizeWord = frame.at(0);

    const uint32_t items = call(rdram, ctx, runtime, 0x2056C8u, {}); // GetStatic_735570
    const uint32_t found = call(rdram, ctx, runtime, 0x205870u, {items, name}); // FindItemByName
    if (found != 0)
        return ret(ctx, found);
    g.st32(sizeWord, 0);
    const uint32_t buffer = call(rdram, ctx, runtime, 0x2053E8u, {name, sizeWord, 0u}); // LoadFileToBuffer
    if (buffer == 0)
        return ret(ctx, 0);
    const uint32_t item = call(rdram, ctx, runtime, 0x2023C0u, {0x40u, 2u});
    const uint32_t size = g.ld32(sizeWord);
    call(rdram, ctx, runtime, 0x205728u, {item}); // SetHandler28To6A3EB8
    g.st32(item + 0x34u, 1);
    g.st32(item + 0x38u, buffer);
    g.st32(item + 0x28u, 0x6A3F00u);
    g.st32(item + 0x3Cu, size);
    g.st32(item + 0x2Cu, buffer);
    setReg(ctx, 3, 0x6A3F00u);
    g.st32(item + 0x30u, size);
    const uint32_t stream = call(rdram, ctx, runtime, 0x24DAB8u, {3u, 1u, item + 0x38u}); // NewStreamObject24DAB8
    uint32_t result = call(rdram, ctx, runtime, 0x204E10u, {item, name, stream});
    if (item != 0)
    {
        result = g.ld32(item + 0x20u);
        if (result == 0)
        {
            const uint32_t vtable = g.ld32(item + 0x28u);
            const int16_t delta = static_cast<int16_t>(g.ld16(vtable + 8u));
            const uint32_t fn = g.ld32(vtable + 0xCu);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, fn);
            result = call(rdram, ctx, runtime, fn, {item + static_cast<uint32_t>(static_cast<int32_t>(delta)), 3u});
        }
    }
    ret(ctx, result);
}
