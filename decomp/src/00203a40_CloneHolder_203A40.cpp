// 0x203A40 CloneHolder(src, filter, arg, kind, callback, data): a new tracked holder (NewTrackedEntry 0x2049D0)
// copying src's name (+4) and taking kind (+0) and src (+0x20). The filter is kept only if the global check at
// 0x7310BC passes it. Each item linked from src +0x10 that its own test (vtable +0x10 / +0x14) does not skip is
// cloned (vtable +0x20 / +0x24, with the filter and the kind); a clone gets the item's 16 bytes at +0x20 of what
// vtable +0x18 / +0x1C answers, a 12-byte record (vtable 0x6A3C48) linked at the end of the holder's list (+0xC),
// the holder (+4), then arg through its own vtable (+0x30: +0x18 / +0x1C), the callback, and +0x10 / +0x14. The
// holder's count chain is bumped (0x204970). Returns the holder.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x203A40, CloneHolder, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), arg2 = arg(ctx, 2), kind = arg(ctx, 3);
    const uint32_t callback = arg(ctx, 4), data = arg(ctx, 5);
    uint32_t filter = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const int saves[9][2] = {{17, 0x80}, {18, 0x70}, {21, 0x40}, {22, 0x30}, {23, 0x20},
                             {30, 0x10}, {16, 0x90}, {19, 0x60}, {20, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    // a virtual call: the object's vtable at vtOff, this adjusted by the slot's halfword, the function after it
    const auto vcall = [&](uint32_t obj, uint32_t vtOff, uint32_t slot, std::initializer_list<uint32_t> rest) {
        const uint32_t vt = g.ld32(obj + vtOff);
        const uint32_t adj = obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + slot))));
        setReg(ctx, 4, adj);
        int n = 5;
        for (uint32_t a : rest)
            setReg(ctx, n++, a);
        return call(rdram, ctx, runtime, g.ld32(vt + slot + 4u), {});
    };

    const uint32_t h = call(rdram, ctx, runtime, 0x2049D0u, {0u}); // NewTrackedEntry
    const uint32_t name = g.ld32(src + 4u);
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(h + 4u)}); // OperatorDelete
    g.st32(h + 4u, 0u);
    if (name != 0)
        g.st32(h + 4u, call(rdram, ctx, runtime, 0x206D58u, {name, 0u})); // DuplicateString
    g.st32(h, kind);
    g.st32(h + 0x20u, src);
    uint32_t link = g.ld32(src + 0x10u);
    if (filter != 0 && call(rdram, ctx, runtime, g.ld32(0x7310BCu), {filter}) == 0)
        filter = 0;
    const uint32_t records = h + 0xCu; // count, head, tail
    for (; link != 0; link = g.ld32(link + 4u))
    {
        const uint32_t item = g.ld32(link);
        if (vcall(item, 0, 0x10u, {item}) != 0) // skipped
            continue;
        const uint32_t clone = vcall(g.ld32(link), 0, 0x20u, {filter, g.ld32(h), g.ld32(link)});
        if (clone == 0)
            continue;
        const uint32_t from = vcall(g.ld32(link), 0, 0x18u, {g.ld32(link)});
        const uint64_t w0 = g.ldu64(from + 0x20u), w1 = g.ldu64(from + 0x28u);
        g.stu64(clone + 0x20u, w0);
        g.stu64(clone + 0x28u, w1);
        setReg64(ctx, 6, w1); // the second copy word is still in a2
        const uint32_t rec = call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2u});
        g.st32(rec + 4u, clone);
        g.st32(rec + 8u, 0u);
        g.st32(rec, 0x6A3C48u); // the record's vtable
        g.st32(clone + 4u, h);
        const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xCu});
        g.st32(node, rec);
        const uint32_t tail = g.ld32(records + 8u);
        g.st32(node + 4u, 0u);
        g.st32(node + 8u, tail);
        if (g.ld32(records + 8u) != 0)
            g.st32(g.ld32(records + 8u) + 4u, node);
        if (g.ld32(records + 4u) == 0)
            g.st32(records + 4u, node);
        g.st32(records + 8u, node);
        g.st32(h + 0xCu, g.ld32(h + 0xCu) + 1u);
        if (arg2 != 0)
            vcall(clone, 0x30u, 0x18u, {arg2});
        if (callback != 0)
            call(rdram, ctx, runtime, callback, {clone, data});
        vcall(clone, 0x30u, 0x10u, {arg2});
    }
    call(rdram, ctx, runtime, 0x204970u, {h}); // IncCountChain20
    ret(ctx, h);
}
