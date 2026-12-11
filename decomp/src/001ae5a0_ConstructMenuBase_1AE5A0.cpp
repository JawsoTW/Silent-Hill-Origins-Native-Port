// 0x1AE5A0 ConstructMenuBase(object, reader, block, parent): base constructor of the menu objects. Sets the vtable
// +0x258 = 0x69BAD8, +0x20 = 1, clears +0..+0x4C (the list +0x30 gets the vtable 0x69BBE8 at +0x3C), +0x50..+0x24F
// and +0x254, sets +0x250..+0x253 to 0xFF and keeps a given block in +0x44. With a reader it then reads, by quoted key:
// the name (ReadQuotedText 0x197CB0 into a cleared buffer; copied with DuplicateString into +0x48 and hashed, IdHash
// with -1, into +0x4C), the flag +0x18 (copied to +0x10), the floats +0..+0xC, the flag +0x2C, the colour number
// (default 0xFFFFFFFF, stored as four bytes at +0x250..+0x253 highest first), the 16 texts named by the key table at
// 0x3390F8 (each copied to +0x54 + 12i and hashed into +0x58 + 12i), two more texts that replace the entries numbered
// by Global339230 / Global339234 (the old copy deleted), and the flag +0x24. The object is added to the block
// (AddUnique_1B2548) and to a parent (AddChild_1AF1A0, then a float key read into a local), and the flag +0x254 is
// read. Returns the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AE5A0, ConstructMenuBase, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0), reader = arg(ctx, 1), block = arg(ctx, 2), parent = arg(ctx, 3);
    const Frame frame(ctx, 0x1B0);
    const int saves[10][2] = {{16, 0x1A0}, {17, 0x190}, {18, 0x180}, {19, 0x170}, {20, 0x160},
                              {21, 0x150}, {22, 0x140}, {23, 0x130}, {30, 0x120}, {31, 0x110}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, object);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto with3 = [&](uint32_t fn, uint32_t a0, uint32_t a1, uint32_t a2) {
        setReg(ctx, 4, a0);
        setReg(ctx, 5, a1);
        setReg(ctx, 6, a2);
        return callAt(fn);
    };
    constexpr uint32_t kMemset = 0x3124F4u, kFloat = 0x197BA0u, kFlag = 0x197A90u, kText = 0x197CB0u;
    constexpr uint32_t kCopy = 0x206D58u, kHash = 0x197100u;
    const auto readText = [&](uint32_t key, uint32_t buffer) {
        setReg(ctx, 7, 0x80u);
        return with3(kText, reader, key, buffer);
    };
    setReg(ctx, 16, object);
    setReg(ctx, 17, block);
    setReg(ctx, 18, reader);

    g.st32(object + 0x20u, 1u);
    g.st32(object + 0x258u, 0x69BAD8u);
    for (uint32_t off = 0; off < 0x50u; off += 4)
        if (off != 0x20u)
            g.st32(object + off, 0u);
    g.st32(object + 0x3Cu, 0x69BBE8u);
    g.st32(frame.at(0x108u), parent);
    g.st32(object + 0x254u, 0u);
    setReg(ctx, 8, 0x69BBE8u);
    setReg(ctx, 3, 1u);
    setReg(ctx, 2, object + 0x30u);
    with3(kMemset, object + 0x50u, 0u, 0xC0u);
    with3(kMemset, object + 0x110u, 0u, 0x40u);
    with3(kMemset, object + 0x150u, 0u, 0x100u);
    with3(kMemset, object + 0x250u, 0xFFu, 4u);
    if (block != 0)
        g.st32(object + 0x44u, block);
    const uint32_t name = frame.at(0u);
    setReg(ctx, 4, name);
    if (reader == 0)
        return finish();

    with3(kMemset, name, 0u, 0x80u);
    readText(0x69B9E8u, name);
    setReg(ctx, 3, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(name)))));
    setReg(ctx, 5, 0x6A0000u);
    if (g.ld8(name) != 0)
    {
        setReg(ctx, 4, name);
        setReg(ctx, 5, 0u);
        const uint32_t copy = callAt(kCopy); // DuplicateString
        g.st32(object + 0x48u, copy);
        if (copy != 0)
        {
            setReg(ctx, 4, copy);
            setReg(ctx, 5, 0xFFFFFFFFu);
            g.st32(object + 0x4Cu, callAt(kHash)); // IdHash
        }
    }
    with3(kFlag, reader, 0x69B9F0u, object + 0x18u);
    setReg(ctx, 23, object + 0x24u);
    setReg(ctx, 3, g.ld32(object + 0x18u));
    g.st32(object + 0x10u, g.ld32(object + 0x18u));
    with3(kFloat, reader, 0x69BA00u, object);
    setReg(ctx, 30, object + 0x254u);
    with3(kFloat, reader, 0x69BA08u, object + 4u);
    setReg(ctx, 17, object + 0x58u);
    with3(kFloat, reader, 0x69BA10u, object + 8u);
    setReg(ctx, 21, 0xFu);
    with3(kFloat, reader, 0x69BA18u, object + 0xCu);
    with3(kFlag, reader, 0x69BA20u, object + 0x2Cu);
    const uint32_t colour = frame.at(0x100u);
    setReg(ctx, 2, 0xFFFFFFFFu);
    g.st32(colour, 0xFFFFFFFFu);
    with3(0x197DC8u, reader, 0x69BA28u, colour); // ReadQuotedNumber
    const uint32_t value = g.ld32(colour);
    const uint32_t text = frame.at(0x80u);
    setReg(ctx, 20, text);
    setReg(ctx, 7, g.ld8(colour));
    setReg(ctx, 3, value >> 24);
    setReg(ctx, 2, value >> 16);
    g.st8(object + 0x252u, static_cast<uint8_t>(value >> 8));
    g.st8(object + 0x250u, static_cast<uint8_t>(value >> 24));
    g.st8(object + 0x251u, static_cast<uint8_t>(value >> 16));
    g.st8(object + 0x253u, g.ld8(colour));
    setReg(ctx, 22, text);
    with3(kMemset, text, 0u, 0x80u);
    setReg(ctx, 19, 0x3390F8u);
    for (uint32_t i = 0; i < 16u; ++i)
    {
        with3(kMemset, text, 0u, 0x80u);
        readText(g.ld32(0x3390F8u + 4u * i), text);
        const int8_t first = static_cast<int8_t>(g.ld8(text));
        setReg(ctx, 3, static_cast<uint32_t>(static_cast<int32_t>(first)));
        setReg(ctx, 4, text);
        if (first != 0)
        {
            setReg(ctx, 5, 0u);
            const uint32_t copy = callAt(kCopy); // DuplicateString
            setReg(ctx, 5, 0xFFFFFFFFu);
            setReg(ctx, 4, copy);
            g.st32(object + 0x54u + 12u * i, copy);
            g.st32(object + 0x58u + 12u * i, callAt(kHash)); // IdHash
        }
        setReg(ctx, 17, object + 0x58u + 12u * (i + 1u));
        setReg(ctx, 21, 14u - i);
        setReg(ctx, 19, 0x3390F8u + 4u * (i + 1u));
    }
    // two texts that replace the entries numbered by the two globals
    const auto replace = [&](uint32_t key, uint32_t global) {
        const uint32_t got = readText(key, text);
        setReg(ctx, 5, 0x6A0000u);
        if (got == 0)
            return;
        const uint32_t index = callAt(global);
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(index)) * 12;
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        setReg(ctx, 3, 12u);
        const uint32_t entry = object + static_cast<uint32_t>(product) + 0x50u;
        setReg(ctx, 2, static_cast<uint32_t>(product) + 0x50u);
        setReg(ctx, 17, entry);
        const uint32_t old = g.ld32(entry + 4u);
        setReg(ctx, 4, old);
        if (old != 0)
            callAt(0x2022E0u); // OperatorDelete
        setReg(ctx, 4, text);
        setReg(ctx, 5, 0u);
        g.st32(entry + 4u, callAt(kCopy)); // DuplicateString
        setReg(ctx, 4, text);
        setReg(ctx, 5, 0xFFFFFFFFu);
        g.st32(entry + 8u, callAt(kHash)); // IdHash
    };
    replace(0x69BA30u, 0x1B3888u); // Global339230
    replace(0x69BA40u, 0x1B3898u); // Global339234
    with3(kFlag, reader, 0x69BA50u, object + 0x24u);
    setReg(ctx, 4, g.ld32(object + 0x44u));
    setReg(ctx, 5, object);
    callAt(0x1B2548u); // AddUnique_1B2548
    const uint32_t owner = g.ld32(frame.at(0x108u));
    setReg(ctx, 2, owner);
    setReg(ctx, 5, object);
    if (owner != 0)
    {
        setReg(ctx, 4, owner);
        callAt(0x1AF1A0u); // AddChild_1AF1A0
        g.st32(frame.at(0x104u), 0u);
        with3(kFloat, reader, 0x69BA70u, frame.at(0x104u));
    }
    with3(kFlag, reader, 0x69BA80u, object + 0x254u);
    finish();
}
