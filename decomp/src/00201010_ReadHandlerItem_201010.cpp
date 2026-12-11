// 0x201010 ReadHandlerItem(name, key, kind, extra, stream, length): loads one item of a stream. Unless 0x19F0B8
// answers something that 0x19F090(kind) does not clear, or FindByKey16 already knows the 16-byte key, the
// handler for (kind, stream) (0x200368) creates the item through its method +0x24 (this adjusted by +0x20; name,
// kind, extra, stream, length, a word it may fill); the item then gets copies of the name (+0x10) and the kind
// (+0x14), the key (+0x28, rehashed into bucket +0xC) and the filled word (+0x1C). A kind of 0x6A39B0's text goes
// to CopyClumpData 0x165588. An item skipped or found has its data (length bytes) read and dropped. The item found or made
// is added to the stream's target (0x204BE8) and its count +0x20 goes up. Returns the item.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x201010, ReadHandlerItem, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), key = arg(ctx, 1), kind = arg(ctx, 2), extra = arg(ctx, 3);
    const uint32_t stream = arg(ctx, 4), length = arg(ctx, 5);
    const Frame frame(ctx, 0xB0);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t strFns = 0x73108Cu; // +8 strcpy, +0x24 strcmp, +0x30 strlen
    const auto strFn = [&](uint32_t off) { return g.ld32(strFns + off); };

    // a fresh copy of text (or 0) at item + off
    const auto copyText = [&](uint32_t item, uint32_t off, uint32_t text) {
        if (text == 0)
        {
            g.st32(item + off, 0);
            return;
        }
        call(rdram, ctx, runtime, strFn(0x30), {text});
        if (reg64(ctx, 2) == 0)
        {
            g.st32(item + off, 0);
            return;
        }
        call(rdram, ctx, runtime, strFn(0x30), {text});
        call(rdram, ctx, runtime, 0x2023C0u, {static_cast<uint32_t>(reg64(ctx, 2)) + 1u, 2u});
        const uint32_t copy = static_cast<uint32_t>(reg64(ctx, 2));
        g.st32(item + off, copy);
        call(rdram, ctx, runtime, strFn(0x8), {copy, text});
    };

    call(rdram, ctx, runtime, 0x19F0B8u);
    uint32_t skip = static_cast<uint32_t>(reg64(ctx, 2));
    setReg(ctx, 4, key);
    if (skip != 0)
    {
        call(rdram, ctx, runtime, 0x19F090u, {kind});
        if (reg64(ctx, 2) != 0)
            skip = 0;
    }
    call(rdram, ctx, runtime, 0x2018F0u, {key, 0u, 0u, 0u});
    uint32_t item = static_cast<uint32_t>(reg64(ctx, 2));

    bool readData = true;
    if (skip == 0 && item == 0)
    {
        const uint32_t filled = frame.at(0);
        g.st32(filled, 0);
        call(rdram, ctx, runtime, 0x200368u, {kind, stream});
        const uint32_t handler = static_cast<uint32_t>(reg64(ctx, 2));
        const uint32_t vt = g.ld32(handler + 0x14u);
        setReg(ctx, 11, vt);
        setReg(ctx, 10, filled);
        call(rdram, ctx, runtime, g.ld32(vt + 0x24u),
             {handler + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x20u)))), name,
              kind, extra, stream, length});
        item = static_cast<uint32_t>(reg64(ctx, 2));

        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(item + 0x10u)});
        copyText(item, 0x10u, name);
        call(rdram, ctx, runtime, 0x201798u, {item}); // UnlinkFromBucket
        const uint64_t k0 = g.ldu64(key), k1 = g.ldu64(key + 8u);
        g.stu64(item + 0x28u, k0);
        g.stu64(item + 0x30u, k1);
        const uint32_t w1 = g.ld32(item + 0x2Cu), w2 = g.ld32(item + 0x30u), w3 = g.ld32(item + 0x34u);
        g.st32(item + 0xCu, (g.ld32(item + 0x28u) + w1 + w2 + w3) & 0x3Fu);
        setReg(ctx, 5, w3);
        setReg(ctx, 6, w1);
        setReg(ctx, 7, w2);
        call(rdram, ctx, runtime, 0x201770u, {item}); // LinkIntoBucket
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(item + 0x14u)});
        copyText(item, 0x14u, kind);
        g.st32(item + 0x1Cu, g.ld32(filled));
        call(rdram, ctx, runtime, strFn(0x24), {kind, 0x6A39B0u});
        if (reg64(ctx, 2) == 0)
            call(rdram, ctx, runtime, 0x165588u, {g.ld32(0x338668u), item}); // CopyClumpData
        readData = false;
    }
    if (readData && length != 0)
    {
        call(rdram, ctx, runtime, 0x202490u, {length, 2u});
        const uint32_t buf = static_cast<uint32_t>(reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x24D518u, {stream, buf, length}); // RwStreamRead
        call(rdram, ctx, runtime, 0x2022E0u, {buf});
    }
    if (item != 0)
    {
        call(rdram, ctx, runtime, 0x204BE8u, {stream, item}); // AddHandlerToTarget
        g.st32(item + 0x20u, g.ld32(item + 0x20u) + 1u);
    }
    ret(ctx, item);
}
