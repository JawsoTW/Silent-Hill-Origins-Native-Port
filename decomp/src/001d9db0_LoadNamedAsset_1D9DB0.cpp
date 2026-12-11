// 0x1D9DB0 LoadNamedAsset_1D9DB0(name): finds the file for name (FindFile_1F3040(name, path, 0x6A1AB0, 0)) and
// opens it (OpenFile_205110(path, 0, 0)); without a file it returns 0. Otherwise it reads the chunk header
// (ReadChunkHeaderInfo) and has the loader at [0x339E10] read the asset (its method +0x28/+0x2C with the header,
// name and file), closes the file (RegisterAndRefresh) and gives the asset copies of name (+0x10) and of the
// loader's current name (method +0x18/+0x1C; +0x14), each through strlen/malloc/strcpy of the string table at
// 0x73108C (+0x30, Alloc 0x2023C0 with 2, +8) and 0 for no or empty string, after freeing the old ones. It also
// clears the asset's 16-byte key (SetKey16_201770), stores the chunk's version (+0x1C) and the loader (+0x38).
// Returns the asset.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D9DB0, LoadNamedAsset_1D9DB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x1A0);
    static const struct { int reg; uint32_t at; } saves[] = {{19, 0x160}, {18, 0x170}, {20, 0x150}, {16, 0x190}, {17, 0x180}, {21, 0x140}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x130u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    const uint64_t name = reg64(ctx, 4);
    const uint32_t strings = 0x73108Cu;

    // *slot = a copy of text (strlen / Alloc / strcpy), or 0 for none or an empty one
    const auto copyString = [&](uint32_t slot, uint64_t text) {
        setReg(ctx, 2, 0x730000u);
        if (text == 0)
        {
            g.st32(slot, 0u);
            return;
        }
        setReg64(ctx, 4, text);
        if (callAt(g.ld32(strings + 0x30u)) == 0) // strlen(text)
        {
            g.st32(slot, 0u);
            return;
        }
        setReg64(ctx, 4, text);
        const uint32_t length = static_cast<uint32_t>(callAt(g.ld32(strings + 0x30u))); // strlen(text)
        setReg(ctx, 4, length + 1u);
        setReg(ctx, 5, 2u);
        const uint32_t copy = static_cast<uint32_t>(callAt(0x2023C0u)); // Alloc(length + 1, 2)
        g.st32(slot, copy);
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg64(ctx, 5, text);
        callAt(g.ld32(strings + 8u)); // strcpy(copy, text)
    };

    setReg(ctx, 6, 0x6A1AB0u);
    setReg(ctx, 5, sp);
    setReg64(ctx, 19, name);
    setReg(ctx, 7, 0u);
    setReg(ctx, 20, 0u);
    callAt(0x1F3040u); // FindFile_1F3040(name, path, 0x6A1AB0, 0)
    setReg(ctx, 4, sp);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0u);
    const uint64_t file = callAt(0x205110u); // OpenFile_205110(path, 0, 0)
    setReg64(ctx, 18, file);
    const uint32_t header = sp + 0x110u;
    setReg(ctx, 17, header);
    uint64_t asset = 0;
    if (file != 0)
    {
        setReg64(ctx, 4, file);
        setReg(ctx, 5, header);
        setReg(ctx, 16, 0x340000u);
        callAt(0x249F48u); // ReadChunkHeaderInfo(file, header)
        setReg(ctx, 21, 0x340000u);
        const uint32_t loader = g.ld32(0x339E10u);
        setReg(ctx, 9, loader);
        setReg(ctx, 5, header);
        setReg(ctx, 8, g.ld32(sp + 0x114u));
        setReg64(ctx, 6, name);
        const uint32_t vt = g.ld32(loader + 0x10u);
        setReg(ctx, 3, vt);
        setReg64(ctx, 7, file);
        setReg(ctx, 4, loader + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x28u)))));
        asset = callAt(g.ld32(vt + 0x2Cu)); // loader->read(header, name, file)
        setReg64(ctx, 20, asset);
        const uint32_t at = static_cast<uint32_t>(asset);
        setReg64(ctx, 4, file);
        callAt(0x205F98u); // RegisterAndRefresh(file)
        setReg(ctx, 4, g.ld32(at + 0x10u));
        callAt(0x2022E0u); // OperatorDelete(asset+0x10)
        if (name != 0)
            setReg(ctx, 16, strings);
        copyString(at + 0x10u, name);

        setReg64(ctx, 4, asset);
        setReg(ctx, 5, sp + 0x100u);
        g.st32(sp + 0x100u, 0u);
        g.st32(sp + 0x104u, 0u);
        g.st32(sp + 0x108u, 0u);
        g.st32(sp + 0x10Cu, 0u);
        callAt(0x2016F0u); // SetKey16_201770(asset, {0, 0, 0, 0})
        const uint32_t loader2 = g.ld32(0x339E10u);
        setReg(ctx, 5, loader2);
        const uint32_t vt2 = g.ld32(loader2 + 0x10u);
        setReg(ctx, 3, vt2);
        setReg(ctx, 4, loader2 + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt2 + 0x18u)))));
        const uint64_t current = callAt(g.ld32(vt2 + 0x1Cu)); // loader->name()
        setReg(ctx, 4, g.ld32(at + 0x14u));
        setReg64(ctx, 16, current);
        callAt(0x2022E0u); // OperatorDelete(asset+0x14)
        if (current != 0)
            setReg(ctx, 17, strings);
        copyString(at + 0x14u, current);
        const uint32_t version = g.ld32(sp + 0x114u);
        setReg(ctx, 2, version);
        g.st32(at + 0x1Cu, version);
        const uint32_t loader3 = g.ld32(0x339E10u);
        setReg(ctx, 3, loader3);
        g.st32(at + 0x38u, loader3);
    }
    setReg64(ctx, 2, asset);
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x130u)), 8);
    retVoid(ctx);
}
