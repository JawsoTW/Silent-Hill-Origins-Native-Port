// 0x204AD8 AttachObject(owner, object, chunks, header16): gives the object a holder (0x203F88(owner, 1), kept at
// object+4), copies the 16-byte header to object+0x20, and adds to the holder's list (+0xC {count, first, last};
// 0x202160(0xC) link at the end) a new 0xC-byte record {vtable 0x6A3C48, object, DuplicateChunks(chunks) or 0}.
// Then the object's own +0x30 vtable's +0x14 callback(object + delta (+0x10), chunks). Returns the holder.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x204AD8, AttachObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), object = arg(ctx, 1), chunks = arg(ctx, 2), header = arg(ctx, 3);
    const Frame frame(ctx, 0x60);

    const uint32_t holder = call(rdram, ctx, runtime, 0x203F88u, {owner, 1u});
    g.stu64(object + 0x20u, g.ldu64(header));
    g.stu64(object + 0x28u, g.ldu64(header + 8u));
    const uint32_t record = call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2u});
    g.st32(record + 4u, object);
    g.st32(record + 8u, 0);
    g.st32(record + 0u, 0x6A3C48u);
    g.st32(object + 4u, holder);
    if (chunks != 0)
        g.st32(record + 8u, call(rdram, ctx, runtime, 0x1FC3C8u, {chunks})); // DuplicateChunks
    const uint32_t list = holder + 0xCu;
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    g.st32(link + 0u, record);
    g.st32(link + 4u, 0);
    g.st32(link + 8u, g.ld32(list + 8u));
    if (g.ld32(list + 8u) != 0)
        g.st32(g.ld32(list + 8u) + 4u, link);
    if (g.ld32(list + 4u) == 0)
        g.st32(list + 4u, link);
    g.st32(list + 8u, link);
    g.st32(holder + 0xCu, g.ld32(holder + 0xCu) + 1u);
    const uint32_t vtable = g.ld32(object + 0x30u);
    const int16_t delta = static_cast<int16_t>(g.ld16(vtable + 0x10u));
    const uint32_t fn = g.ld32(vtable + 0x14u);
    setReg(ctx, 2, fn);
    setReg(ctx, 3, vtable);
    call(rdram, ctx, runtime, fn, {object + static_cast<uint32_t>(static_cast<int32_t>(delta)), chunks});
    ret(ctx, holder);
}
