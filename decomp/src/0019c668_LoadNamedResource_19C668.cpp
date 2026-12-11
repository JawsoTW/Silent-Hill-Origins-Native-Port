// 0x19C668 LoadNamedResource(name): opens the file name (OpenFile_205110, size into a stack word) and has the
// handler of type 0x69A348 (FindHandler_702CC0) read it through its vtable (+0x20 this adjust, +0x24 the reader:
// this, 0x69A4B0, 0x69A348, 0x69A4B0, file, size, &size), then registers the file (RegisterAndRefresh). For the
// resource read: 0x19DA00 on its +0x18, then its +0x10 and +0x14 become fresh copies of name and of 0x69A348
// (strlen / strcpy from the table at 0x73108C, 0x2023C0 (len + 1, 2) for the memory; 0 for an empty or missing
// string), its +0x1C the size and +0x20 counts up, and it is released (Release_5C0168, 1). Answers 1, or 0 when
// the file or the resource is missing.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19C668, LoadNamedResource, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t name = reg64(ctx, 4);
    const Frame frame(ctx, 0x70);
    const uint32_t sizeAt = frame.at(0);
    const int saves[6][2] = {{18, 0x40}, {17, 0x50}, {20, 0x20}, {16, 0x60}, {19, 0x30}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    constexpr uint32_t kType = 0x69A348u, kReaderTag = 0x69A4B0u, kStrings = 0x73108Cu, kDelete = 0x2022E0u;
    const auto callWith = [&](uint32_t fn, uint64_t a0) {
        setReg64(ctx, 4, a0);
        call(rdram, ctx, runtime, fn, {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };

    setReg(ctx, 6, 0u);
    setReg(ctx, 5, sizeAt);
    g.st32(sizeAt, 0u);
    const uint32_t file = callWith(0x205110u, name); // OpenFile_205110
    if (file == 0)
        return finish(0u);
    setReg(ctx, 5, 0u);
    const uint32_t handler = callWith(0x200368u, kType); // FindHandler_702CC0
    const uint32_t vtable = g.ld32(handler + 0x14u);
    setReg(ctx, 5, kReaderTag);
    setReg64(ctx, 9, sext(g.ld32(sizeAt)));
    const uint32_t self = handler + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0x20u))));
    setReg(ctx, 8, file);
    const uint32_t reader = g.ld32(vtable + 0x24u);
    setReg(ctx, 10, sizeAt);
    setReg(ctx, 6, kType);
    setReg(ctx, 7, kReaderTag);
    const uint32_t res = callWith(reader, sext(self));
    callWith(0x205F98u, sext(file)); // RegisterAndRefresh
    if (res == 0)
        return finish(0u);

    callWith(0x19DA00u, sext(g.ld32(res + 0x18u))); // CallWith19D988_19DA00
    // a fresh copy of a string into res+at, or 0
    const auto copyString = [&](uint32_t at, uint64_t text) {
        callWith(kDelete, sext(g.ld32(res + at)));
        if (text == 0)
        {
            g.st32(res + at, 0u);
            return;
        }
        if (callWith(g.ld32(kStrings + 0x30u), text) == 0) // strlen
        {
            g.st32(res + at, 0u);
            return;
        }
        const uint32_t length = callWith(g.ld32(kStrings + 0x30u), text);
        setReg(ctx, 5, 2u);
        const uint32_t copy = callWith(0x2023C0u, sext(length + 1u));
        g.st32(res + at, copy);
        setReg64(ctx, 5, text);
        callWith(g.ld32(kStrings + 8u), reg64(ctx, 2)); // strcpy
    };
    copyString(0x10u, name);
    copyString(0x14u, kType);
    const uint32_t count = g.ld32(res + 0x20u);
    g.st32(res + 0x1Cu, g.ld32(sizeAt));
    setReg(ctx, 5, 1u);
    g.st32(res + 0x20u, count + 1u);
    callWith(0x201820u, sext(res)); // Release_5C0168
    finish(1u);
}
